// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright 2018 NXP
 */
#include <common.h>
#include <asm/mach-imx/iomux-v3.h>
#include <asm-generic/gpio.h>
#include <asm/arch/imx8mm_pins.h>
#include <asm/arch/clock.h>
#include <asm/arch/sys_proto.h>
#include <asm/mach-imx/gpio.h>
#include <asm/mach-imx/rdc-sema.h>
#include <asm/arch-imx8m/imx8mm_rdc.h>
#include <asm/gpio.h>
#include <i2c.h>
#include <asm/io.h>
#include <usb.h>
#include <dm.h>
#include <fuse.h>
#include <env.h>
#include <cpu_func.h>

DECLARE_GLOBAL_DATA_PTR;

#define UART_PAD_CTRL	(PAD_CTL_DSE6 | PAD_CTL_FSEL1)
#define WDOG_PAD_CTRL	(PAD_CTL_DSE6 | PAD_CTL_ODE)

#define LEFT_HANDLE_GPIO  IMX_GPIO_NR(4, 10)
#define RIGHT_HANDLE_GPIO IMX_GPIO_NR(4, 11)
#define SOM_TEST_0_GPIO   IMX_GPIO_NR(1, 22)
#define SOM_TEST_1_GPIO   IMX_GPIO_NR(1, 27)
#define SD2_CD_GPIO       IMX_GPIO_NR(2, 12)

static iomux_v3_cfg_t const uart_pads[] = {
	IMX8MM_PAD_SAI3_TXFS_UART2_RX | MUX_PAD_CTRL(UART_PAD_CTRL),
	IMX8MM_PAD_UART2_TXD_UART2_TX | MUX_PAD_CTRL(UART_PAD_CTRL),
};

static iomux_v3_cfg_t const wdog_pads[] = {
	IMX8MM_PAD_GPIO1_IO02_WDOG1_WDOG_B  | MUX_PAD_CTRL(WDOG_PAD_CTRL),
};

int board_early_init_f(void)
{
	struct wdog_regs *wdog = (struct wdog_regs *)WDOG1_BASE_ADDR;

	imx_iomux_v3_setup_multiple_pads(wdog_pads, ARRAY_SIZE(wdog_pads));

	set_wdog_reset(wdog);

	imx_iomux_v3_setup_multiple_pads(uart_pads, ARRAY_SIZE(uart_pads));

	init_uart_clk(1);

	imx8m_usb_power(0, true);
	imx8m_usb_power(1, true);

	return 0;
}

#define FSL_SIP_GPC			0xC2000000
#define FSL_SIP_CONFIG_GPC_PM_DOMAIN	0x3
#define DISPMIX				9
#define MIPI				10

int board_init(void)
{
	/* Broken, leaving in case something likes this is needed to bring up the splash screen
	call_imx_sip(FSL_SIP_GPC, FSL_SIP_CONFIG_GPC_PM_DOMAIN, DISPMIX, true, 0);
	call_imx_sip(FSL_SIP_GPC, FSL_SIP_CONFIG_GPC_PM_DOMAIN, MIPI, true, 0);
	*/
	return 0;
}

int board_late_init(void)
{
	ofnode node;
	u32 boot_config;
	struct gpio_desc board_id_descs[16];
	int status;
	int count;
	int board_ids;
	uint32_t *ocram_board_ids = (uint32_t *)(0x0093fff8);

#ifdef CONFIG_ENV_IS_IN_MMC
	board_late_mmc_env_init();
#endif

#ifdef CONFIG_ENV_VARS_UBOOT_RUNTIME_CONFIG
	env_set("board_name", "BLADE-1");
	env_set("board_rev", "UNKNOWN");
#endif

	/* Find the root node */
	node = ofnode_path("/");
	if (ofnode_valid(node)) {

		/* Try to get the gpio descriptors for the board id */
		count = gpio_request_list_by_name_nodev(node, "board-id-gpios", board_id_descs, ARRAY_SIZE(board_id_descs), GPIOD_IS_IN | GPIOD_PULL_UP);
		if (count > 0) {

			/* Read the board id */
			board_ids = dm_gpio_get_values_as_int(board_id_descs, count);
			if (board_ids >= 0) {

				/* Extract the ids and add to the environment */
				log_debug("got board ids: 0x%04x\n", board_ids & 0xffff);
				env_set_ulong("mlb_id", board_ids & 0x000f);
				env_set_ulong("pwr_id", (board_ids >> 4) & 0x0003);
				env_set_ulong("display_id", (board_ids >> 6) & 0x0003);
				env_set_ulong("z_axis_id", (board_ids >> 8) & 0x0003);
				env_set_ulong("expansion_id", (board_ids >> 10) & 0x0003);

				/* Stash at the end of OCRAM for the MCU and others */
				ocram_board_ids[0] = board_ids;
				ocram_board_ids[1] = board_ids ^ 0x13700731;

				/* Flush the cache */
				flush_dcache_all();

			} else
				log_err("failed to read the board ids: %d\n", board_ids);

			/* Clean up */
			gpio_free_list_nodev(board_id_descs, count);

		} else
			log_err("did not find the board-id_gpios node: %d\n", count);

	} else
		log_err("failed to get root node\n");

	/* Build up a handle button env value */
	gpio_request(LEFT_HANDLE_GPIO, "board_late_init");
	gpio_request(RIGHT_HANDLE_GPIO, "board_late_init");
	gpio_direction_input(LEFT_HANDLE_GPIO);
	gpio_direction_input(RIGHT_HANDLE_GPIO);
	env_set_ulong("handle_buttons", (gpio_get_value(RIGHT_HANDLE_GPIO) << 1) | gpio_get_value(LEFT_HANDLE_GPIO));
	gpio_free(LEFT_HANDLE_GPIO);
	gpio_free(RIGHT_HANDLE_GPIO);

	/* Build up the som test env value */
	gpio_request(SOM_TEST_0_GPIO, "board_late_init");
	gpio_request(SOM_TEST_1_GPIO, "board_late_init");
	gpio_direction_input(SOM_TEST_0_GPIO);
	gpio_direction_input(SOM_TEST_1_GPIO);
	env_set_ulong("som_test", (gpio_get_value(SOM_TEST_1_GPIO) << 1) | gpio_get_value(SOM_TEST_0_GPIO));
	gpio_free(SOM_TEST_0_GPIO);
	gpio_free(SOM_TEST_1_GPIO);

	/* Build up card inserted state */
	gpio_request(SD2_CD_GPIO, "board_late_init");
	gpio_direction_input(SD2_CD_GPIO);
	env_set_ulong("card_inserted", gpio_get_value(SD2_CD_GPIO) == 0);
	gpio_free(SD2_CD_GPIO);

	/* Get the boot config fuse state */
	status = fuse_read(1, 3, &boot_config);
	if (status == 0)
		env_set_hex("boot_config", boot_config);
	else
		log_err("failed to read boot config fuses");

	return 0;
}

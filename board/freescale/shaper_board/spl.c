// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright 2019 NXP
 */

#include <common.h>
#include <cpu_func.h>
#include <hang.h>
#include <spl.h>
#include <asm/io.h>
#include <asm/mach-imx/iomux-v3.h>
#include <asm/arch/clock.h>
#include <asm/arch/imx8mm_pins.h>
#include <asm/arch/sys_proto.h>
#include <asm/mach-imx/boot_mode.h>
#include <asm/arch/ddr.h>

#include <asm/mach-imx/rdc-sema.h>
#include <asm/arch-imx8m/imx8mm_rdc.h>

#include <linux/delay.h>

#include <init.h>
#include <power/pmic.h>
#include <power/pca9450.h>
#include <asm/mach-imx/gpio.h>
#include <asm/mach-imx/mxc_i2c.h>
#include <fsl_esdhc_imx.h>
#include <mmc.h>
#include <i2c.h>
#include <fuse.h>
#include <config.h>

DECLARE_GLOBAL_DATA_PTR;

extern void ddr_init_k4a8g165wc_bctd(void);
extern void ddr_init_as4c512m16d4_75bcn(void);
extern void ddr_init_d5116an9cxgrk_u(void);

int spl_board_boot_device(enum boot_device boot_dev_spl)
{
	switch (boot_dev_spl) {
	case SD2_BOOT:
	case MMC2_BOOT:
		return BOOT_DEVICE_MMC1;
	case SD3_BOOT:
	case MMC3_BOOT:
		return BOOT_DEVICE_MMC2;
	case QSPI_BOOT:
		return BOOT_DEVICE_NOR;
	case NAND_BOOT:
		return BOOT_DEVICE_NAND;
	case USB_BOOT:
		return BOOT_DEVICE_BOARD;
	default:
		return BOOT_DEVICE_NONE;
	}
}

/*
 * See https://shaper.atlassian.net/wiki/spaces/MFG/pages/2124447745/Davis+Boot+Fuses+Burned+by+Blade+1+Programmer+Paramit#Step-2%3A-Set-SoM-Compatibility-Number-Fuse
 * for more information about Fuses and SoM compatability
*/

#ifdef CONFIG_TARGET_SHAPER_BOARD
void spl_dram_init(void)
{
	/* Get the boot config fuse state */
	u32 som_config;
	int status = fuse_read(14, 0, &som_config);
	if (status != 0) {
		log_err("Failed to identify SOM variant using fuse state. Defaulting to Samsung K4A8G165WC-BCTD memory configuration.\n");
		ddr_init_k4a8g165wc_bctd();
	}

	if ((som_config & 0x0000ffff) == 1) {
		log_info("Selecting Alliance AS4C512m16D4_75BCN DDR timings\n");
		ddr_init_as4c512m16d4_75bcn();
	} else if ((som_config & 0x0000ffff) == 2) {
		log_info("Selecting Kingston D5116AN9CXGRK-U DDR timings\n");
		ddr_init_d5116an9cxgrk_u();
	} else {
		log_info("Selecting Samsung K4A8G165WC-BCTD DDR timings\n");
		ddr_init_k4a8g165wc_bctd();
	}
	
}
#endif

#ifdef CONFIG_TARGET_SHAPER_BOARD_K4A8G165WC_BCTD
void spl_dram_init(void)
{
	log_info("Using Samsung K4A8G165WC-BCTD DDR timings\n");
	ddr_init_k4a8g165wc_bctd();
}
#endif

#ifdef CONFIG_TARGET_SHAPER_BOARD_AS4C512M16D4_75BCN
void spl_dram_init(void)
{
	log_info("Using Alliance AS4C512m16D4_75BCN DDR timings\n");
	ddr_init_as4c512m16d4_75bcn();
}
#endif

#ifdef CONFIG_TARGET_SHAPER_BOARD_D5116AN9CXGRK_U
void spl_dram_init(void)
{
	log_info("Using Kingston D5116AN9CXGRK-U DDR timings\n");
	ddr_init_d5116an9cxgrk_u();
}
#endif

#define I2C_PAD_CTRL (PAD_CTL_DSE6 | PAD_CTL_HYS)
#define PC MUX_PAD_CTRL(I2C_PAD_CTRL)

struct i2c_pads_info i2c_pad_info1 = {
	.scl = {
		.i2c_mode = IMX8MM_PAD_I2C1_SCL_I2C1_SCL | PC,
		.gpio_mode = IMX8MM_PAD_I2C1_SCL_GPIO5_IO14 | PC,
		.gp = IMX_GPIO_NR(5, 14),
	},
	.sda = {
		.i2c_mode = IMX8MM_PAD_I2C1_SDA_I2C1_SDA | PC,
		.gpio_mode = IMX8MM_PAD_I2C1_SDA_GPIO5_IO15 | PC,
		.gp = IMX_GPIO_NR(5, 15),
	},
};

#define USDHC2_CD_GPIO	IMX_GPIO_NR(2, 18)
#define USDHC2_PWR_GPIO IMX_GPIO_NR(2, 19)

#define USDHC_PAD_CTRL	(PAD_CTL_DSE6 | PAD_CTL_HYS | PAD_CTL_FSEL2)
#define USDHC_GPIO_PAD_CTRL (PAD_CTL_HYS | PAD_CTL_DSE1)

#define GPIO_PAD_CTRL (PAD_CTL_FSEL2 | PAD_CTL_DSE4)
#define GPIO_1_24_PAD_CTRL (PAD_CTL_FSEL3 | PAD_CTL_DSE4 | PAD_CTL_ODE | PAD_CTL_HYS)
#define GPIO_4_1_PAD_CTRL (PAD_CTL_FSEL3 | PAD_CTL_DSE4 | PAD_CTL_ODE | PAD_CTL_HYS)

static iomux_v3_cfg_t const usdhc3_pads[] = {
	IMX8MM_PAD_NAND_WE_B_USDHC3_CLK | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_NAND_WP_B_USDHC3_CMD | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_NAND_DATA04_USDHC3_DATA0 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_NAND_DATA05_USDHC3_DATA1 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_NAND_DATA06_USDHC3_DATA2 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_NAND_DATA07_USDHC3_DATA3 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_NAND_RE_B_USDHC3_DATA4 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_NAND_CE2_B_USDHC3_DATA5 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_NAND_CE3_B_USDHC3_DATA6 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_NAND_CLE_USDHC3_DATA7 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
};

static iomux_v3_cfg_t const usdhc2_pads[] = {
	IMX8MM_PAD_SD2_CLK_USDHC2_CLK | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_SD2_CMD_USDHC2_CMD | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_SD2_DATA0_USDHC2_DATA0 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_SD2_DATA1_USDHC2_DATA1 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_SD2_DATA2_USDHC2_DATA2 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_SD2_DATA3_USDHC2_DATA3 | MUX_PAD_CTRL(USDHC_PAD_CTRL),
	IMX8MM_PAD_SD2_RESET_B_USDHC2_RESET_B | MUX_PAD_CTRL(USDHC_PAD_CTRL),
};

static iomux_v3_cfg_t const usdhc2_cd_pad =
	IMX8MM_PAD_SD2_DATA3_GPIO2_IO18 | MUX_PAD_CTRL(USDHC_GPIO_PAD_CTRL);
/*********************************************************************************************/
static iomux_v3_cfg_t const shaper_gpios_pad[] = {
	IMX8MM_PAD_GPIO1_IO11_GPIO1_IO11 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_NAND_DATA02_GPIO3_IO8 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_SPDIF_RX_GPIO5_IO4 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_NAND_DQS_GPIO3_IO14 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_ENET_RX_CTL_GPIO1_IO24 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_GPIO1_IO08_GPIO1_IO8 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_ECSPI2_SS0_GPIO5_IO13 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_SAI1_RXD6_GPIO4_IO8 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_SAI1_RXD7_GPIO4_IO9 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_ENET_TXC_GPIO1_IO23 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_ENET_RD3_GPIO1_IO29 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_ENET_MDC_GPIO1_IO16 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_SAI3_RXC_GPIO4_IO29 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_SAI3_RXFS_GPIO4_IO28 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_SAI1_RXFS_GPIO4_IO0 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_SAI1_RXC_GPIO4_IO1  | MUX_PAD_CTRL(GPIO_4_1_PAD_CTRL),
	IMX8MM_PAD_ENET_TD1_GPIO1_IO20 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_ENET_TD0_GPIO1_IO21 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_GPIO1_IO01_GPIO1_IO1 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_GPIO1_IO12_GPIO1_IO12 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_ENET_MDIO_GPIO1_IO17 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_ENET_TD3_GPIO1_IO18 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
	IMX8MM_PAD_ENET_TD2_GPIO1_IO19 | MUX_PAD_CTRL(GPIO_PAD_CTRL),
};

#define GPIO1_IO11_PIN IMX_GPIO_NR(1, 11)
#define GPIO3_IO8_PIN IMX_GPIO_NR(3, 8)
#define GPIO5_IO4_PIN IMX_GPIO_NR(5, 4)
#define GPIO3_IO14_PIN IMX_GPIO_NR(3, 14)
#define GPIO1_IO24_PIN IMX_GPIO_NR(1, 24)
#define GPIO1_IO8_PIN IMX_GPIO_NR(1, 8)
#define GPIO5_IO13_PIN IMX_GPIO_NR(5, 13)
#define GPIO4_IO8_PIN IMX_GPIO_NR(4, 8)
#define GPIO4_IO9_PIN IMX_GPIO_NR(4, 9)
#define GPIO1_IO23_PIN IMX_GPIO_NR(1, 23)
#define GPIO1_IO29_PIN IMX_GPIO_NR(1, 29)
#define GPIO1_IO16_PIN IMX_GPIO_NR(1, 16)
#define GPIO4_IO29_PIN IMX_GPIO_NR(4, 29)
#define GPIO4_IO28_PIN IMX_GPIO_NR(4, 28)
#define GPIO4_IO0_PIN IMX_GPIO_NR(4, 0)
#define GPIO4_IO1_PIN IMX_GPIO_NR(4, 1)
#define GPIO1_IO20_PIN IMX_GPIO_NR(1, 20)
#define GPIO1_IO21_PIN IMX_GPIO_NR(1, 21)
#define GPIO1_IO1_PIN IMX_GPIO_NR(1, 1)
#define GPIO1_IO12_PIN IMX_GPIO_NR(1, 12)
#define GPIO1_IO19_PIN IMX_GPIO_NR(1, 19)
#define GPIO5_IO29_PIN IMX_GPIO_NR(5, 29)

/*********************************************************************************************/

static iomux_v3_cfg_t const usdhc2_dat3_pad =
	IMX8MM_PAD_SD2_DATA3_USDHC2_DATA3 |
	MUX_PAD_CTRL(USDHC_PAD_CTRL);

static struct fsl_esdhc_cfg usdhc_cfg[2] = {
	{USDHC2_BASE_ADDR, 0, 4},
	{USDHC3_BASE_ADDR, 0, 8},
};

static void setup_iomux_clko2(void)
{
        imx_iomux_v3_setup_pad(IMX8MM_PAD_GPIO1_IO15_CCM_CLKO2 | MUX_PAD_CTRL(PAD_CTL_FSEL1 | PAD_CTL_DSE1));
}

int enable_ccm_clko2(void)
{
        u32 target;

        target = CLK_ROOT_ON | OSC_24M_CLK |
                 CLK_ROOT_PRE_DIV(CLK_ROOT_PRE_DIV1) |
                 CLK_ROOT_POST_DIV(CLK_ROOT_POST_DIV1);

        clock_set_target_val(IPP_DO_CLKO2, target);

        return 0;
}

int board_mmc_init(struct bd_info *bis)
{
	int i, ret;
	/*
	 * According to the board_mmc_init() the following map is done:
	 * (U-Boot device node)    (Physical Port)
	 * mmc0                    USDHC2
	 * mmc1                    USDHC3
	 */
	for (i = 0; i < CONFIG_SYS_FSL_USDHC_NUM; i++) {
		switch (i) {
		case 0:
			init_clk_usdhc(1);
			usdhc_cfg[0].sdhc_clk = mxc_get_clock(MXC_ESDHC2_CLK);
			imx_iomux_v3_setup_multiple_pads(usdhc2_pads, ARRAY_SIZE(usdhc2_pads));
			gpio_request(USDHC2_PWR_GPIO, "usdhc2_reset");
			gpio_direction_output(USDHC2_PWR_GPIO, 0);
			udelay(500);
			gpio_direction_output(USDHC2_PWR_GPIO, 1);
			break;
		case 1:
			init_clk_usdhc(2);
			usdhc_cfg[1].sdhc_clk = mxc_get_clock(MXC_ESDHC3_CLK);
			imx_iomux_v3_setup_multiple_pads(usdhc3_pads, ARRAY_SIZE(usdhc3_pads));
			break;
		default:
			printf("Warning: you configured more USDHC controllers (%d) than supported by the board\n", i + 1);
			return -EINVAL;
		}

		ret = fsl_esdhc_initialize(bis, &usdhc_cfg[i]);
		if (ret)
			return ret;
	}

	return 0;
}

int board_mmc_getcd(struct mmc *mmc)
{
	struct fsl_esdhc_cfg *cfg = (struct fsl_esdhc_cfg *)mmc->priv;
	int ret = 0;

	switch (cfg->esdhc_base) {
	case USDHC3_BASE_ADDR:
		ret = 1;
		break;
	case USDHC2_BASE_ADDR:
		imx_iomux_v3_setup_pad(usdhc2_cd_pad);
		gpio_request(USDHC2_CD_GPIO, "usdhc2 cd");
		gpio_direction_input(USDHC2_CD_GPIO);

		/*
		 * Since it is the DAT3 pin, this pin is pulled to
		 * low voltage if no card
		 */
		ret = gpio_get_value(USDHC2_CD_GPIO);

		imx_iomux_v3_setup_pad(usdhc2_dat3_pad);
		return ret;
	}

	return 1;
}

#ifdef CONFIG_POWER
#define I2C_PMIC	0
int power_init_board(void)
{
	struct pmic *p;
	int ret;

	ret = power_pca9450_init(I2C_PMIC);
	if (ret)
		printf("power init failed");
	p = pmic_get("PCA9450");
	pmic_probe(p);

	/* BUCK 4/5 are defaulted to 3.3V/1.8V at reset. No need
	 * to configure them */

	/* LDO1/LDO2/LDO3/LDO4/LDO5 are defaulted to 1.8V/0.85V/1.8V/0.9/3.3V
	 * respectively at reset. No need to configure them */

	/* Preset default values for BUCK 1/2/3 :
			- PRESET_EN enabled => BUCK voltage controled by preset values
			- BUCK3 to 0.95V => DDRC up to 1.5GHz, GPU up to 1GHz, VPU up to 0.75GHz
			- BUCK1 to 0.85V => SoC VDD
			- BUCK2 to 1.00V => CPU frequency (1.8GHz) */
	pmic_reg_write(p, PCA9450_BUCK123_DVS, 0xEF);

	/* set VDD_DRAM_1V2 to expected typical value of 1.2V (BUCK6) */
	pmic_reg_write(p, PCA9450_BUCK6OUT, 0x18);

	/* set VDD_SVNS_0V8 to always ON and have an expected typical
	 * value of 0.85V (LDO2) */
	pmic_reg_write(p, PCA9450_LDO2CTRL, 0xC1);

	/* set VDD_PHY_0V9 to be ON if PMIC_ON_REQ is high and have an
	 * expected typical value of 0.90V (LDO4) */
	pmic_reg_write(p, PCA9450_LDO4CTRL, 0x41);

	/* enable a cold reset on assert-low of PMIC_RST_B and WDOG_B_CFG.
	 * resets all except LDO1/2 (SNVS).
	 * PMIC_RST_B debounce time to 50ms. */
	pmic_reg_write(p, PCA9450_RESET_CTRL, 0xA1);

	/* Set LOW_VSYS 400mv and VSYS_UVLO to 3.3V.
	 * Our VSYS is 5.0V, so this will ensure that the 3.3V/1.8V system
	 * rails and SoC are shutdown cleanly when the 5V SMPS shuts down
	 * (Dropping below 3.7V).
	 * Without this change, the 3.3V rail can deregulate down to 3.0V
	 * before shutting down everything. */
	pmic_reg_write(p, PCA9450_CONFIG1, 0xF0);

	return 0;
}
#endif

static int fusb303_init(void)
{
	const unsigned char bus = 0;
	const unsigned char chip = 0x21;
	unsigned char buf;
	int status;

	I2C_SET_BUS(bus);

	buf = 0;
	status = i2c_read(chip, 0x01, 1, &buf, 1);
	if (status < 0) {
		printf("%s: Can read DEVICE_ID: %d\n", __func__, status);
		return status;
	}
	printf("FUSB303 Device Id: 0x%02x\n", buf);

	buf = 0x6c;
	status = i2c_write(chip, 0x03, 1, &buf, 1);
	if (status < 0) {
		printf("%s: Can not set PORTROLE: %d\n", __func__, status);
		return status;
	}

	buf = 0x4d;
	status = i2c_write(chip, 0x04, 1, &buf, 1);
	if (status < 0) {
		printf("%s: Can not set CONTROL: %d\n", __func__, status);
		return status;
	}

	buf = 0xbb;
	status = i2c_write(chip, 0x05, 1, &buf, 1);
	if (status < 0) {
		printf("%s: Can not set CONTROL1: %d\n", __func__, status);
		return status;
	}

	return 0;
}

void enable_debug_buffer(void)
{
	/* This ensures that partial UART isn't sent through the USB-C Debug signal buffer to the crowbar debugger before the FUSB303 has detected it */
	gpio_request(GPIO1_IO29_PIN, "gpio1io29");
	gpio_direction_output(GPIO1_IO29_PIN, 0);
}

void spl_board_init(void)
{
#ifndef CONFIG_SPL_USB_SDP_SUPPORT
	/* Serial download mode */
	if (is_usb_boot()) {
		puts("Back to ROM, SDP\n");
		restore_boot_params();
	}
#endif
	puts("Normal Boot\n");
}

#ifdef CONFIG_SPL_LOAD_FIT
int board_fit_config_name_match(const char *name)
{
	/* Just empty function now - can't decide what to choose */
	debug("%s: %s\n", __func__, name);

	return 0;
}
#endif
/*********************************************************************************************/

#define IOMUXC_PAD_CTL_ADDR(x) (0x30330000UL + ((x & MUX_PAD_CTRL_OFS_MASK) >> MUX_PAD_CTRL_OFS_SHIFT))

void shaper_board_init(void)
{
	imx_iomux_v3_setup_multiple_pads(shaper_gpios_pad, ARRAY_SIZE(shaper_gpios_pad));

	gpio_request(GPIO1_IO11_PIN, "gpio1io11");
	gpio_direction_output(GPIO1_IO11_PIN, 0);

	gpio_request(GPIO3_IO8_PIN, "gpio3io8");
	gpio_direction_output(GPIO3_IO8_PIN, 0);

	/* This is the Camera LED Pin and matching PWM Port, initially force the LEDS on */
	gpio_request(GPIO5_IO4_PIN, "gpio5io4");
	gpio_direction_output(GPIO5_IO4_PIN, 1);

	gpio_request(GPIO3_IO14_PIN, "gpio3io14");
	gpio_direction_output(GPIO3_IO14_PIN, 0);

	gpio_request(GPIO1_IO24_PIN, "gpio1io24");
	gpio_direction_output(GPIO1_IO24_PIN, 1);

	gpio_request(GPIO1_IO8_PIN, "gpio1io8");
	gpio_direction_output(GPIO1_IO8_PIN, 0);

	gpio_request(GPIO5_IO13_PIN, "gpio5io13");
	gpio_direction_output(GPIO5_IO13_PIN, 1);

	gpio_request(GPIO4_IO8_PIN, "gpio4io8");
	gpio_direction_output(GPIO4_IO8_PIN, 0);

	gpio_request(GPIO4_IO9_PIN, "gpio4io9");
	gpio_direction_output(GPIO4_IO9_PIN, 0);

	gpio_request(GPIO1_IO23_PIN, "gpio1io23");
	gpio_direction_output(GPIO1_IO23_PIN, 1);

	gpio_request(GPIO1_IO16_PIN, "gpio1io16");
	gpio_direction_output(GPIO1_IO16_PIN, 1);

	gpio_request(GPIO4_IO29_PIN, "gpio4io29");
	gpio_direction_output(GPIO4_IO29_PIN, 1);

	gpio_request(GPIO4_IO0_PIN, "gpio4io0");
	gpio_direction_output(GPIO4_IO0_PIN, 0);

	gpio_request(GPIO1_IO20_PIN, "gpio1io20");
	gpio_direction_output(GPIO1_IO20_PIN, 1);

	gpio_request(GPIO1_IO21_PIN, "gpio1io21");
	gpio_direction_output(GPIO1_IO21_PIN, 1);

	gpio_request(GPIO1_IO1_PIN, "gpio1io1");
	gpio_direction_output(GPIO1_IO1_PIN, 0);

	gpio_request(GPIO1_IO12_PIN, "gpio1io12");
	gpio_direction_output(GPIO1_IO12_PIN, 1);

	/* Drive POWER.AC_FAULT_RESET_N low for 2 microseconds */
	gpio_request(GPIO4_IO28_PIN, "gpio4io28");
	gpio_direction_output(GPIO4_IO28_PIN, 0);
	udelay(10);
	gpio_set_value(GPIO4_IO28_PIN, 1);

	/* Enable the FUSB303, I2C initialization of the FUSB303 should not occur until 100ms after
	 * assertion of this pin. DDR init takes up that time */
	gpio_request(GPIO4_IO1_PIN, "gpio4io1");
	gpio_direction_output(GPIO4_IO1_PIN, 0);

	/* Disabling the Debug buffer, so that we can enable it only once the FUSB303 has finished its initialization routine */
	gpio_request(GPIO1_IO29_PIN, "gpio1io29");
	gpio_direction_output(GPIO1_IO29_PIN, 1);

	/* Enable USB2, via USB2 PWR Enable,GPIO1_IO19, active HIGH */
	gpio_request(GPIO1_IO19_PIN, "gpio1io19");
	gpio_direction_output(GPIO1_IO19_PIN, 1);

	/* Force the UART4 TX high */
	gpio_request(GPIO5_IO29_PIN, "gpio5io29");
	gpio_direction_output(GPIO5_IO29_PIN, 1);

	/* Disable all internal pad pull resistors. The pads 0x30330254 - IOMUXC_SW_PAT_CTL_PAD_TEST_MODE
	 * to 0x3033028C - IOMUXC_SW_PAT_CTL_PAD_RTC_RESET_B are excluded */
	for (uintptr_t pad_ctl = IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_GPIO1_IO00_GPIO1_IO0); pad_ctl <= IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_UART4_TXD_UART4_TX); pad_ctl += 4)
		switch (pad_ctl) {

			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_CLK_USDHC1_CLK):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_CMD_USDHC1_CMD):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_DATA0_USDHC1_DATA0):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_DATA1_USDHC1_DATA1):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_DATA2_USDHC1_DATA2):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_DATA3_USDHC1_DATA3):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_DATA4_USDHC1_DATA4):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_DATA5_USDHC1_DATA5):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_DATA6_USDHC1_DATA6):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_DATA7_USDHC1_DATA7):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_RESET_B_USDHC1_RESET_B):
			case IOMUXC_PAD_CTL_ADDR(IMX8MM_PAD_SD1_STROBE_USDHC1_STROBE):

				/* Skip */
				break;

			default:
				/* Clear pull enable */
				*((uint32_t *)pad_ctl) &= ~PAD_CTL_PE;
				break;
		}

	setup_iomux_clko2();
	enable_ccm_clko2();
}

static rdc_ma_cfg_t rdc_masters[] = {
		RDC_MASTER_CFG(0, RDC_MA_QUAD_A53),
		RDC_MASTER_CFG(1, RDC_MA_M4),
};

void board_init_f(ulong dummy)
{
	int ret;

	/* Clear the BSS. */
	memset(__bss_start, 0, __bss_end - __bss_start);

	arch_cpu_init();

	board_early_init_f();

	timer_init();

	preloader_console_init();

	ret = spl_init();
	if (ret) {
		debug("spl_init() failed: %d\n", ret);
		hang();
	}

	enable_tzc380();

	debug("initializing RDC\n");
	clock_enable(CCGR_RDC, 1);
	clock_enable(CCGR_SEMA1, 1);
	clock_enable(CCGR_SEMA2, 1);
	imx_rdc_setup_masters(rdc_masters, ARRAY_SIZE(rdc_masters));

	/* Adjust pmic voltage to 1.0V for 800M */
	setup_i2c(0, CONFIG_SYS_I2C_SPEED, 0x7f, &i2c_pad_info1);

	power_init_board();

	shaper_board_init();

	/* DDR initialization */
	spl_dram_init();

	/* See for initialization details: https://shaper.atlassian.net/browse/DAVIS-312?focusedCommentId=42224 */
	fusb303_init();

	mdelay(250);

	enable_debug_buffer();

	/* Initialize Shaper board specific items */
	board_init_r(NULL, 0);
}

// int do_reset(struct cmd_tbl *cmdtp, int flag, int argc, char * const argv[])
// {
// 	puts ("resetting ...\n");

// 	reset_cpu(WDOG1_BASE_ADDR);

// 	return 0;
// }

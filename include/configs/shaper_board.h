/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright 2019 NXP
 */

#ifndef __SHAPER_BOARD_H
#define __SHAPER_BOARD_H

#include <linux/sizes.h>
#include <asm/arch/imx-regs.h>
#include "imx_env.h"

#define CONFIG_SPL_MAX_SIZE                         (148 * 1024)
#define CONFIG_SYS_MONITOR_LEN                      SZ_512K
#define CONFIG_SYS_MMCSD_RAW_MODE_U_BOOT_USE_SECTOR
#define CONFIG_SYS_MMCSD_RAW_MODE_U_BOOT_SECTOR     (0x300 + CONFIG_SECONDARY_BOOT_SECTOR_OFFSET)
#define CONFIG_SYS_MMCSD_FS_BOOT_PARTITION          1
#define CONFIG_SYS_UBOOT_BASE                       (QSPI0_AMBA_BASE + CONFIG_SYS_MMCSD_RAW_MODE_U_BOOT_SECTOR * 512)
#define CONFIG_SYS_BOOTM_LEN (32 * SZ_1M)

#ifdef CONFIG_SPL_BUILD

#define CONFIG_SPL_STACK            0x920000
#define CONFIG_SPL_BSS_START_ADDR   0x910000
#define CONFIG_SPL_BSS_MAX_SIZE     SZ_8K	/* 8 KB */
#define CONFIG_SYS_SPL_MALLOC_START 0x42200000
#define CONFIG_SYS_SPL_MALLOC_SIZE  SZ_512K	/* 512 KB */

/* malloc f used before GD_FLG_FULL_MALLOC_INIT set */
#define CONFIG_MALLOC_F_ADDR        0x912000
/* For RAW image gives a error info not panic */
#define CONFIG_SPL_ABORT_ON_RAW_IMAGE

#define CONFIG_POWER
#define CONFIG_POWER_I2C
#define CONFIG_POWER_PCA9450
#define CONFIG_SYS_I2C

#endif

#define CONFIG_SERIAL_TAG
#define CONFIG_REMAKE_ELF

#define CONFIG_EXTRA_ENV_SETTINGS \
	"active_partition=1\0" \
	"bootdelay=-2\0" \
	"silent=1\0" \
	"console=null\0" \
	"fitaddr=0x60000000\0" \
	"fdtaddr=0x43000000\0" \
	"loadaddr=0x40480000\0" \
	"initrd_addr=0x43800000\0" \
	"m4addr=0x4f1e0000\0" \
	"m4bootaddr=0x007e0000\0" \
	"mmcautodetect=yes\0" \
	"splashimage=0x50000000\0" \
	"primary_boot_fit=0x000017f0\0" \
	"bootcmd=readsignedfit mmc ${mmcdev}:0 ${fitaddr} ${primary_boot_fit}; hab_auth_fitimage ${fitaddr}; source ${fitaddr}:boot-script\0"

/* Link Definitions */
#define CONFIG_LOADADDR      0x40480000
#define CONFIG_SYS_LOAD_ADDR CONFIG_LOADADDR

#define CONFIG_SYS_INIT_RAM_ADDR  0x40000000
#define CONFIG_SYS_INIT_RAM_SIZE  0x200000
#define CONFIG_SYS_INIT_SP_OFFSET (CONFIG_SYS_INIT_RAM_SIZE - GENERATED_GBL_DATA_SIZE)
#define CONFIG_SYS_INIT_SP_ADDR   (CONFIG_SYS_INIT_RAM_ADDR + CONFIG_SYS_INIT_SP_OFFSET)

#define CONFIG_ENV_OVERWRITE

/* Size of malloc() pool */
#define CONFIG_SYS_MALLOC_LEN SZ_32M

#define CONFIG_SYS_SDRAM_BASE 0x40000000
#define PHYS_SDRAM            0x40000000
#define PHYS_SDRAM_SIZE       0x80000000 /* 2GB DDR */

#define CONFIG_MXC_UART_BASE UART2_BASE_ADDR

/* Monitor Command Prompt */
#define CONFIG_SYS_PROMPT_HUSH_PS2	"> "
#define CONFIG_SYS_CBSIZE           2048
#define CONFIG_SYS_MAXARGS          64
#define CONFIG_SYS_BARGSIZE         CONFIG_SYS_CBSIZE
#define CONFIG_SYS_PBSIZE           (CONFIG_SYS_CBSIZE + sizeof(CONFIG_SYS_PROMPT) + 16)

#define CONFIG_IMX_BOOTAUX

/* USDHC */
#define CONFIG_SYS_FSL_USDHC_NUM  2
#define CONFIG_SYS_FSL_ESDHC_ADDR 0
#define CONFIG_SYS_MMC_IMG_LOAD_PART 1

#define CONFIG_SYS_I2C_SPEED 100000

/* USB configs */
#ifndef CONFIG_SPL_BUILD
#define CONFIG_USBD_HS
#endif

#define CONFIG_MXC_USB_PORTSC           (PORT_PTS_UTMI | PORT_PTS_PTW)
#define CONFIG_USB_MAX_CONTROLLER_COUNT 2

#ifdef CONFIG_DM_VIDEO
#define CONFIG_VIDEO_MXS
#define CONFIG_VIDEO_LOGO
#define CONFIG_SPLASH_SCREEN
#define CONFIG_SPLASH_SCREEN_ALIGN
#define CONFIG_CMD_BMP
#define CONFIG_BMP_16BPP
#define CONFIG_BMP_24BPP
#define CONFIG_BMP_32BPP
#define CONFIG_VIDEO_BMP_RLE8
#define CONFIG_VIDEO_BMP_LOGO
#endif

#endif

/*
 * Copyright 2019 NXP
 *
 * SPDX-License-Identifier:	GPL-2.0+
 *
 * Generated code from MX8M_DDR_tool
 * Align with uboot-imx_v2017.03_4.9.51_imx8m_ga
 */

#include <common.h>
#include <errno.h>
#include <asm/io.h>
#include <asm/arch/clock.h>
#include "ddr.h"

#ifdef CONFIG_ENABLE_DDR_TRAINING_DEBUG
#define ddr_printf(args...) printf(args)
#else
#define ddr_printf(args...)
#endif

#ifndef SRC_DDRC_RCR_ADDR
#define SRC_DDRC_RCR_ADDR SRC_IPS_BASE_ADDR +0x1000
#endif
#ifndef DDR_CSD1_BASE_ADDR
#define DDR_CSD1_BASE_ADDR 0x40000000
#endif
#define SILICON_TRAIN

void ddr_cfg_phy_as4c512m16d4_75bcn(void);
extern volatile unsigned int tmp, tmp_t, i;
void ddr_init_as4c512m16d4_75bcn(void)
{
	/** Initialize DDR clock and DDRC registers **/
	reg32_write(0x303301d8,0x4);
	reg32_write(0x30330440,0xe);
	reg32_write(0x303304fc,0x2);
	reg32_write(0x30330240,0x0);
	reg32_write(0x303304a8,0xe);
	reg32_write(0x30391000,0x8f00003f);
	reg32_write(0x30391000,0x8f00000f);
	reg32_write(0x3038a088,0x7070000);
	reg32_write(0x3038a084,0x4030000);
	reg32_write(0x303a00ec,0xffff);
	tmp=reg32_read(0x303a00f8);
	tmp |= 0x20;
	reg32_write(0x303a00f8,tmp);
	reg32_write(0x30391004,0x8f000000);
	reg32_write(0x30360054,0xc8022);
	reg32_write(0x30360058,0x0);
	tmp=reg32_read(0x30360050);
	tmp |= 0x200;
	reg32_write(0x30360050,tmp);
	tmp=reg32_read(0x30360050);
	tmp &= ~0x10;
	reg32_write(0x30360050,tmp);
	do{
		tmp=reg32_read(0x30360050);
		if(tmp&0x80000000) break;
	}while(1);
	reg32_write(0x30391000,0x8f000006);
	reg32_write(0x3d400304,0x1);
	reg32_write(0x3d400030,0x1);
	reg32_write(0x3d400000,0x81040010);
	reg32_write(0x3d400030,0xaa);
	reg32_write(0x3d400034,0x221306);
	reg32_write(0x3d400050,0x210070);
	reg32_write(0x3d400054,0x10008);
	reg32_write(0x3d400060,0x0);
	reg32_write(0x3d400064,0x9200d2);
	reg32_write(0x3d4000c0,0x0);
	reg32_write(0x3d4000c4,0x1000);
	reg32_write(0x3d4000d0,0xc0030126);
	reg32_write(0x3d4000d4,0x770000);
	reg32_write(0x3d4000dc,0x8400105);
	reg32_write(0x3d4000e0,0x180200);
	reg32_write(0x3d4000e4,0x110000);
	reg32_write(0x3d4000e8,0x2000600);
	reg32_write(0x3d4000ec,0x814);
	reg32_write(0x3d4000f0,0x20);
	reg32_write(0x3d4000f4,0xec7);
	reg32_write(0x3d400100,0x11122914);
	reg32_write(0x3d400104,0x4051d);
	reg32_write(0x3d400108,0x609060d);
	reg32_write(0x3d40010c,0x400c);
	reg32_write(0x3d400110,0x903040a);
	reg32_write(0x3d400114,0x6060403);
	reg32_write(0x3d40011c,0x606);
	reg32_write(0x3d400120,0x5050d08);
	reg32_write(0x3d400124,0x2040a);
	reg32_write(0x3d40012c,0x1409010e);
	reg32_write(0x3d400130,0x8);
	reg32_write(0x3d40013c,0x0);
	reg32_write(0x3d400180,0x1000040);
	reg32_write(0x3d400184,0x493e);
	reg32_write(0x3d400190,0x38d8207);
	reg32_write(0x3d400194,0x2020303);
	reg32_write(0x3d400198,0x7f04011);
	reg32_write(0x3d40019c,0xb0);
	reg32_write(0x3d4001a0,0xe0400018);
	reg32_write(0x3d4001a4,0x48005a);
	reg32_write(0x3d4001a8,0x80000000);
	reg32_write(0x3d4001b0,0x1);
	reg32_write(0x3d4001b4,0xd07);
	reg32_write(0x3d4001b8,0x4);
	reg32_write(0x3d4001c0,0x1);
	reg32_write(0x3d4001c4,0x0);
	reg32_write(0x3d400200,0x3f1f);
	reg32_write(0x3d400204,0x3f0909);
	reg32_write(0x3d400208,0x700);
	reg32_write(0x3d40020c,0x0);
	reg32_write(0x3d400210,0x1f1f);
	reg32_write(0x3d400214,0x7070707);
	reg32_write(0x3d400218,0x7070707);
	reg32_write(0x3d40021c,0xf0f);
	reg32_write(0x3d400220,0x3f01);
	reg32_write(0x3d400240,0x6000618);
	reg32_write(0x3d400244,0x1323);
	reg32_write(0x3d402050,0x210070);
	reg32_write(0x3d402064,0x40005e);
	reg32_write(0x3d4020dc,0x40105);
	reg32_write(0x3d4020e0,0x0);
	reg32_write(0x3d4020e8,0x2000600);
	reg32_write(0x3d4020ec,0x14);
	reg32_write(0x3d402100,0xb081209);
	reg32_write(0x3d402104,0x2020d);
	reg32_write(0x3d402108,0x5050309);
	reg32_write(0x3d40210c,0x400c);
	reg32_write(0x3d402110,0x4030205);
	reg32_write(0x3d402114,0x3030202);
	reg32_write(0x3d40211c,0x303);
	reg32_write(0x3d402120,0x3030d04);
	reg32_write(0x3d402124,0x20208);
	reg32_write(0x3d40212c,0x1005010e);
	reg32_write(0x3d402130,0x8);
	reg32_write(0x3d40213c,0x0);
	reg32_write(0x3d402180,0x1000040);
	reg32_write(0x3d402190,0x3858204);
	reg32_write(0x3d402194,0x2020303);
	reg32_write(0x3d4021b4,0x504);
	reg32_write(0x3d4021b8,0x4);
	reg32_write(0x3d402240,0x6000604);
	reg32_write(0x3d4020f4,0xec7);
	reg32_write(0x30391000,0x8f000004);
	reg32_write(0x30391000,0x8f000000);
	reg32_write(0x3d400304,0x0);
	reg32_write(0x3d400030,0xaa);
	reg32_write(0x3d400320,0x0);
	reg32_write(0x3d4001b0,0x0);

	/* Configure DDR PHY's registers */
	ddr_cfg_phy_as4c512m16d4_75bcn();

	reg32_write(DDRC_RFSHCTL3(0), 0x00000000);
	reg32_write(DDRC_SWCTL(0), 0x0000);
	/*
	 * ------------------- 9 -------------------
	 * Set DFIMISC.dfi_init_start to 1 
	 *  -----------------------------------------
	 */
	reg32_write(DDRC_DFIMISC(0), 0x00000030);
	reg32_write(DDRC_SWCTL(0), 0x0001);

	/* wait DFISTAT.dfi_init_complete to 1 */
	tmp_t = 0;
	while(tmp_t==0){
		tmp  = reg32_read(DDRC_DFISTAT(0));
		tmp_t = tmp & 0x01;
		tmp  = reg32_read(DDRC_MRSTAT(0));
	}

	reg32_write(DDRC_SWCTL(0), 0x0000);

	/* clear DFIMISC.dfi_init_complete_en */
	reg32_write(DDRC_DFIMISC(0), 0x00000010);
	reg32_write(DDRC_DFIMISC(0), 0x00000011);
	reg32_write(DDRC_PWRCTL(0), 0x00000088);

	tmp = reg32_read(DDRC_CRCPARSTAT(0));
	/*
	 * set SWCTL.sw_done to enable quasi-dynamic register
	 * programming outside reset.
	 */
	reg32_write(DDRC_SWCTL(0), 0x00000001);

	/* wait SWSTAT.sw_done_ack to 1 */
	while((reg32_read(DDRC_SWSTAT(0)) & 0x1) == 0)
		;

	/* wait STAT.operating_mode([1:0] for ddr3) to normal state */
	while ((reg32_read(DDRC_STAT(0)) & 0x3) != 0x1)
		;

	reg32_write(DDRC_PWRCTL(0), 0x00000088);
	/* reg32_write(DDRC_PWRCTL(0), 0x018a); */
	tmp = reg32_read(DDRC_CRCPARSTAT(0));

	/* enable port 0 */
	reg32_write(DDRC_PCTRL_0(0), 0x00000001);
	/* enable DDR auto-refresh mode */
	tmp = reg32_read(DDRC_RFSHCTL3(0)) & ~0x1;
	reg32_write(DDRC_RFSHCTL3(0), tmp);
}

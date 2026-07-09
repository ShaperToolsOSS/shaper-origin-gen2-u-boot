/*
 * Copyright (c) 2011 The Chromium OS Authors. All rights reserved.
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 *
 * Alternatively, this software may be distributed under the terms of the
 * GNU General Public License ("GPL") version 2 as published by the Free
 * Software Foundation.
 */

#include <common.h>
#include <command.h>
#include <part.h>
#include <fdtdec.h>
#include <fdt.h>

int do_raw_read(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
	char *ep;
	struct blk_desc *dev_desc = NULL;
	int dev;
	int part = 0;
	struct disk_partition part_info;
	ulong offset = 0u;
	ulong limit = 0u;
	void *addr;
	uint blk;
	uint cnt;

	if (argc < 4 || argc > 6) {
		cmd_usage(cmdtp);
		return 1;
	}

	dev = (int)simple_strtoul(argv[2], &ep, 16);
	if (*ep) {
		if (*ep != ':') {
			printf("Invalid block device %s\n", argv[2]);
			return 1;
		}
		part = (int)simple_strtoul(++ep, NULL, 16);
	}

	dev_desc = blk_get_dev(argv[1], dev);
	if (dev_desc == NULL) {
		printf("Block device %s %d not supported\n", argv[1], dev);
		return 1;
	}

	addr = (void *)simple_strtoul(argv[3], NULL, 16);

	if (part != 0) {
		if (part_get_info(dev_desc, part, &part_info)) {
			printf("Cannot find partition %d\n", part);
			return 1;
		}
		offset = part_info.start;
		limit = part_info.size;
	} else {
		/* Largest address not available in struct blk_desc. */
		limit = ~0;
	}

	/* Optional blk number and count */
	blk = 0;
	cnt = limit;
	if (argc > 4) {
		blk = simple_strtoul(argv[4], NULL, 16);
		if (argc == 6)
			cnt = simple_strtoul(argv[5], NULL, 16);
	}

	if (cnt + blk > limit) {
		printf("Read out of range\n");
		return 1;
	}

	if (blk_dread(dev_desc, offset + blk, cnt, addr) != cnt) {
		printf("Error reading blocks\n");
		return 1;
	}

	return 0;
}

U_BOOT_CMD(
	read,	6,	0,	do_raw_read,
	"Load binary data from a partition",
	"<interface> <dev[:part]> addr [blk# [cnt]]"
);

int do_readfit(struct cmd_tbl *cmdtp, int flag, int argc, char * const argv[])
{
	char *ep;
	struct blk_desc *dev_desc = NULL;
	int dev;
	int part = 0;
	struct disk_partition part_info;
	ulong offset = 0u;
	void *addr;
	uint blk;
	uint cnt;
	struct fdt_header *fdt_header;

	if (argc < 4 || argc > 5) {
		cmd_usage(cmdtp);
		return 1;
	}

	dev = (int)simple_strtoul(argv[2], &ep, 16);
	if (*ep) {
		if (*ep != ':') {
			printf("Invalid block device %s\n", argv[2]);
			return 1;
		}
		part = (int)simple_strtoul(++ep, NULL, 16);
	}

	dev_desc = blk_get_dev(argv[1], dev);
	if (dev_desc == NULL) {
		printf("Block device %s %d not supported\n", argv[1], dev);
		return 1;
	}

	addr = (void *)simple_strtoul(argv[3], NULL, 16);

	if (part != 0) {
		if (part_get_info(dev_desc, part, &part_info)) {
			printf("Cannot find partition %d\n", part);
			return 1;
		}
		offset = part_info.start;
	}

	/* Optional blk number */
	blk = 0;
	if (argc == 5)
		blk = simple_strtoul(argv[4], NULL, 16);
	debug("reading starting at %u %lu\n", blk, offset + blk);

	/* First read the first block */
	if (blk_dread(dev_desc, offset + blk, 1, addr) != 1) {
		printf("Error reading first fit block\n");
		return 1;
	}

	/* Check that we have a fit image */
	fdt_header = addr;
	if (fdt_magic(fdt_header) != FDT_MAGIC) {
		printf("Bad fit header magic: 0x%08x\n", fdt_header->magic);
		return 1;
	}

	/* Calculate the number of blocks to read, we already read the first block, no roundup required */
	cnt = fdt_totalsize(fdt_header) >> 9;
	printf("reading %u blocks from 0x%08lx\n", cnt, offset + blk);

	if (blk_dread(dev_desc, offset + blk + 1, cnt, addr + 512) != cnt) {
		printf("Error reading blocks\n");
		return 1;
	}

	return 0;
}

int do_readsignedfit(struct cmd_tbl *cmdtp, int flag, int argc, char * const argv[])
{
	char *ep;
	struct blk_desc *dev_desc = NULL;
	int dev;
	int part = 0;
	struct disk_partition part_info;
	ulong offset = 0u;
	void *addr;
	uint blk;
	uint cnt;
	struct fdt_header *fdt_header;

	if (argc < 4 || argc > 5) {
		cmd_usage(cmdtp);
		return 1;
	}

	dev = (int)simple_strtoul(argv[2], &ep, 16);
	if (*ep) {
		if (*ep != ':') {
			printf("Invalid block device %s\n", argv[2]);
			return 1;
		}
		part = (int)simple_strtoul(++ep, NULL, 16);
	}

	dev_desc = blk_get_dev(argv[1], dev);
	if (dev_desc == NULL) {
		printf("Block device %s %d not supported\n", argv[1], dev);
		return 1;
	}

	addr = (void *)simple_strtoul(argv[3], NULL, 16);

	if (part != 0) {
		if (part_get_info(dev_desc, part, &part_info)) {
			printf("Cannot find partition %d\n", part);
			return 1;
		}
		offset = part_info.start;
	}

	/* Optional blk number */
	blk = 0;
	if (argc == 5)
		blk = simple_strtoul(argv[4], NULL, 16);
	debug("reading starting at %u %lu\n", blk, offset + blk);

	/* First read the first block */
	if (blk_dread(dev_desc, offset + blk, 1, addr) != 1) {
		printf("Error reading first fit block\n");
		return 1;
	}

	/* Check that we have a fit image */
	fdt_header = addr;
	if (fdt_magic(fdt_header) != FDT_MAGIC) {
		printf("Bad fit header magic: 0x%08x\n", fdt_header->magic);
		return 1;
	}

	/* Calculate the number of blocks to read, we already read the first block, no roundup required */
	cnt = fdt_totalsize(fdt_header) >> 9;
	/* need to grab the fitimage, the padded tail, the ivt and the cst.bin
	 *
	 * padding takes us up to the 4k barrier (can be <=8 blocks)
	 * ivt is 32 bytes
	 *
	 * I am pretty sure the native block size is 512kb
	 *
	 * */

	cnt = cnt + 20;
	printf("reading %u blocks from 0x%08lx\n", cnt, offset + blk);

	if (blk_dread(dev_desc, offset + blk + 1, cnt, addr + 512) != cnt) {
		printf("Error reading blocks\n");
		return 1;
	}

	return 0;
}

U_BOOT_CMD(
	readsignedfit,	5,	0,	do_readsignedfit,
	"Load fit image from a partition",
	"<interface> <dev[:part]> addr [blk#]"
);

U_BOOT_CMD(
	readfit,	5,	0,	do_readfit,
	"Load fit image from a partition",
	"<interface> <dev[:part]> addr [blk#]"
);

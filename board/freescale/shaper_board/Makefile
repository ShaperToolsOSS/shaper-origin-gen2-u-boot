#
# Copyright 2018 NXP
#
# SPDX-License-Identifier:      GPL-2.0+
#

obj-y += shaper_board.o

ifdef CONFIG_SPL_BUILD

obj-y += spl.o
obj-$(CONFIG_TARGET_SHAPER_BOARD_D5116AN9CXGRK_U) += ddr4-timing-d5116an9cxgrk-u.o ddr-init-d5116an9cxgrk-u.o ddrphy-train-d5116an9cxgrk-u.o helper.o
obj-$(CONFIG_TARGET_SHAPER_BOARD_K4A8G165WC_BCTD) += ddr4-timing-k4a8g165wc-bctd.o ddr-init-k4a8g165wc-bctd.o ddrphy-train-k4a8g165wc-bctd.o helper.o
obj-$(CONFIG_TARGET_SHAPER_BOARD_AS4C512M16D4_75BCN) += ddr4-timing-as4c512m16d4-75bcn.o ddr-init-as4c512m16d4-75bcn.o ddrphy-train-as4c512m16d4-75bcn.o helper.o
obj-$(CONFIG_TARGET_SHAPER_BOARD) += ddr4-timing-k4a8g165wc-bctd.o ddr-init-k4a8g165wc-bctd.o ddrphy-train-k4a8g165wc-bctd.o helper.o
obj-$(CONFIG_TARGET_SHAPER_BOARD) += ddr4-timing-as4c512m16d4-75bcn.o ddr-init-as4c512m16d4-75bcn.o ddrphy-train-as4c512m16d4-75bcn.o helper.o
obj-$(CONFIG_TARGET_SHAPER_BOARD) += ddr4-timing-d5116an9cxgrk-u.o ddr-init-d5116an9cxgrk-u.o ddrphy-train-d5116an9cxgrk-u.o helper.o

endif

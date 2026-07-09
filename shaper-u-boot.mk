ifeq ($(findstring ${BUILD_ROOT},${CURDIR}),)
include ${PROJECT_ROOT}/tools/makefiles/target.mk
else

include ${PROJECT_ROOT}/tools/makefiles/common.mk

#DTC := ${IMAGE_ROOT}/tools/bin/dtc
ARCH := arm

#all: | ${INSTALL_ROOT}/u-boot-nodtb-${BOARD_TYPE}.bin ${INSTALL_ROOT}/mkimage_uboot ${INSTALL_ROOT}/u-boot-spl-${BOARD_TYPE}.bin ${INSTALL_ROOT}/${UBOOT_DTB}
all: ${CURDIR}/u-boot-nodtb.bin
	@:
.PHONY: all

clean:
	@echo "CLEANING uboot-imx"
	$(Q) -$(MAKE) -C ${CURDIR} O=${CURDIR} ARCH=${ARCH} CROSS_COMPILE=${CROSS_COMPILE} KCFLAGS="--sysroot=${CROSS_SYSROOT}" clean
.PHONY: clean

menuconfig: ${CURDIR}/.config
	$(Q) $(MAKE) V=${VERBOSE} -C ${SOURCE_DIR} O=${CURDIR} ARCH=${ARCH} CROSS_COMPILE=${CROSS_COMPILE} KCFLAGS="--sysroot=${CROSS_SYSROOT}" menuconfig
	$(Q) install -m 0644 ${CURDIR}/.config ${SOURCE_DIR}/configs/${UBOOT_CONFIG}
.PHONY: menuconfig

u-boot: ${CURDIR}/u-boot-nodtb.bin
.PHONY: u-boot

${CURDIR}/.config:
	@echo "CONFIGURING $@"
	$(Q) -$(MAKE) V=${VERBOSE} -C ${SOURCE_DIR} O=${CURDIR} ARCH=${ARCH} CROSS_COMPILE=${CROSS_COMPILE} KCFLAGS="--sysroot=${CROSS_SYSROOT}" ${UBOOT_CONFIG}

${CURDIR}/u-boot-nodtb.bin: ${CURDIR}/.config
	@echo "BUILDING $@"
	$(Q) +$(MAKE) V=${VERBOSE} O=${CURDIR} ARCH=${ARCH} CROSS_COMPILE=${CROSS_COMPILE} KCFLAGS="--sysroot=${CROSS_SYSROOT}" all
.PHONY: ${CURDIR}/u-boot-nodtb.bin

${INSTALL_ROOT}/mkimage_uboot: ${CURDIR}/tools/mkimage
	@echo "INSTALLING ${<} to ${@}"
	$(Q) install -m 755 -D ${<} ${@}

${INSTALL_ROOT}/u-boot-nodtb-${BOARD_TYPE}.bin: ${CURDIR}/u-boot-nodtb.bin
	@echo "INSTALLING ${<} to ${@}"
	$(Q) install -m 644 -D ${<} ${@}

${INSTALL_ROOT}/u-boot-spl-${BOARD_TYPE}.bin: ${CURDIR}/spl/u-boot-spl.bin
	@echo "INSTALLING ${<} to ${@}"
	$(Q) install -m 644 -D ${<} ${@}

${INSTALL_ROOT}/${UBOOT_DTB}: ${CURDIR}/arch/${ARCH}/dts/${UBOOT_DTB}
	@echo "INSTALLING ${<} to ${@}"
	$(Q) install -m 644 -D ${<} ${@}

endif

#!/usr/bin/env bash

set -o nounset
set -o pipefail
set -o errexit
#set -o xtrace

executedFile="${BASH_SOURCE[0]}"
scriptDirectory=$(dirname $(realpath "${executedFile}"))
rootDirectory=$(dirname "${scriptDirectory}")

sdk_path="/opt/axe/develop/latest/davis"
cross_compile="${sdk_path}/sysroots/x86_64-shapertools-linux/usr/bin/aarch64-poky-linux/aarch64-poky-linux-"

export KCFLAGS=" -Wno-error=implicit-function-declaration -Wno-error=int-conversion "
echo "you are going to need the ddr bin files: davis-firmware/future/ddr4_* copied to the root directory (or whereever you choose to build)"
make CC="${OE_QMAKE_CC}" shaper_board_defconfig
make CC="${OE_QMAKE_CC}"

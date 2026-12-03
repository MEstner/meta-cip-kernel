SUMMARY = "Linux kernel for the Civil Infrastructure Platform"
DESCRIPTION = "Linux kernel from the Civil Infrastructure Platform (CIP), using Yocto kernel tooling."
HOMEPAGE = "https://www.kernel.org/"
BUGTRACKER = "https://bugzilla.kernel.org/"
SECTION = "kernel"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://COPYING;md5=6bc538ed5bd9a7fc9398086aedcd7e46"
CVE_PRODUCT = "linux_kernel"

inherit kernel
require recipes-kernel/linux/linux-yocto.inc

SRC_URI += "git://git.kernel.org/pub/scm/linux/kernel/git/cip/linux-cip.git;branch=${LINUX_CIP_BRANCH};protocol=https \
            git://git.yoctoproject.org/yocto-kernel-cache;type=kmeta;name=meta;branch=${LINUX_CIP_KMETA_BRANCH};destsuffix=${KMETA};protocol=https \
            "

KMETA = "kernel-meta"
PV = "${LINUX_VERSION}"
LINUX_CIP_SERIES = "${@oe.utils.trim_version(d.getVar('LINUX_VERSION'), 2)}"
LINUX_CIP_KMETA_BRANCH = "yocto-${LINUX_CIP_SERIES}"
LINUX_VERSION_EXTENSION:append = "-${LINUX_CIP_RELEASE}"

SRC_URI:append:qemux86-64 = " file://qemu-x86_64-amdgpu.cfg"

COMPATIBLE_MACHINE = "^(qemux86|qemux86-64|qemuarm|qemuarmv5|qemuarm64|qemuppc|qemumips|rpi)$"

inherit kernel
LINUX_VERSION = "6.6"
FILESEXTRAPATHS:prepend := "${THISDIR}/${PN}:"

SRC_URI += "file://${LINUX_VERSION}/fragment-X-IGTW1_GPIO_full.config"

SRC_URI  += " \
	file://0033-IoT-canbus.patch \
	"
do_configure:append(){
	cat ${B}/../${LINUX_VERSION}/fragment-X-IGTW1_GPIO_full.config >> ${B}/.config
}

PACKAGE_ARCH = "${MACHINE_ARCH}"


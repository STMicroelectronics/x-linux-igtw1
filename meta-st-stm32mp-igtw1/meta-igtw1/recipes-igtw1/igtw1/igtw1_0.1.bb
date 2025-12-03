#SUMMARY = "Recipe to Build Gateway BSP and application for X-STM32MP-IGTW1 expansion board"
#DESCRIPTION = "Contains BSP and Sample applications for X-STM32MP-IGTW1 40 pin expansion board for STM32MP257F-DK carrier board "
SUMMARY = "Industrial Gateway Test Package"
LICENSE = "CLOSED"

inherit pkgconfig
inherit python3native
#inherit npm

DEPENDS += "python3-pip node-red nodejs "
DEPENDS += "python3-pip-native"
#LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835c2b6f4b4d9a6a1e8f8a1c9f3a1e1" 
SRC_URI += " file://apps/rs485_test.c \
	file://apps/Makefile \
	file://apps/modbus_test.c \
	file://apps/modbus_temp_humid.c \
	file://node_red/settings.js \
	file://node_red/flows.json \
	file://scripts/canbus_igtw1_init.sh \
	file://canbus_config.service \
	file://scripts/post_install_IGTW1.sh \
	file://gui_demo/canbus.py \
	file://gui_demo/led.py \
	file://gui_demo/led_sleep.py \
	file://gui_demo/main.py \
	file://gui_demo/modbus.py \
	file://gui_demo/rs232.py \
	file://gui_demo/rs485.py \
	file://gui_demo/rtc.py \
	"

S = "${WORKDIR}"

SYSTEMD_SERVICE:${PN} = "canbus_config.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_compile() {
    oe_runmake -C ${B}/apps CC="${CC}" CFLAGS="${CFLAGS}"
}

do_install() {
    install -d ${D}${prefix}/bin/
    install -d ${D}${prefix}/gateway_demo/
    install -d ${D}${prefix}/gateway_demo/gui_demo
    install -d ${D}${systemd_system_unitdir}
    install -m 0755 ${B}/apps/rs485_util ${D}${prefix}/bin/
    install -m 0755 ${B}/apps/modbus_util ${D}${prefix}/bin/
    install -m 0755 ${B}/apps/modbus_util_rt ${D}${prefix}/bin/
    install -m 0755 ${B}/node_red/* ${D}${prefix}/gateway_demo/
    install -m 0755 ${B}/gui_demo/* ${D}${prefix}/gateway_demo/gui_demo/
    install -m 0755 ${B}/scripts/post_install_IGTW1.sh ${D}${prefix}/gateway_demo/
    install -m 0755 ${B}/scripts/canbus_igtw1_init.sh ${D}/${prefix}/bin/
    install -m 0644 ${B}/canbus_config.service ${D}/${systemd_system_unitdir}
}
 
FILES:${PN} += "${prefix}/bin/ ${prefix}/gateway_demo/ ${prefix}/gateway_demo/gui_demo/"
FILES:${PN} += "${systemd_system_unitdir}/*"
FILES:${PN} += "${prefix}/lib/python3.*/site-packages ${libdir}/node_modules"
RDEPENDS:${PN} += " python3-core glibc qtbase python3-pyqt6 node-red nodejs bash"


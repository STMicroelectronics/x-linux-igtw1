# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause


# main.py
import sys
from PyQt6.QtWidgets import QApplication, QMainWindow, QPushButton, QVBoxLayout, QWidget

from rs485 import RS485TestWindow
from rs232 import RS232TestWindow
from canbus import CANBusTestWindow
from rtc import RTCTestWindow
from modbus import ModbusTestWindow
from led import LEDTestWindow

class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("Hardware Test Suite")
        self.setGeometry(100, 100, 300, 400)

        # Create buttons
        self.buttons = {
            "RS485 Test": QPushButton("RS485 Test"),
            "RS232 Test": QPushButton("RS232 Test"),
            "CANBUS Test": QPushButton("CANBUS Test"),
            "RTC Test": QPushButton("RTC Test"),
            "Modbus Test": QPushButton("Modbus Test"),
            "LED Test": QPushButton("LED Test"),
        }

        # Layout
        layout = QVBoxLayout()
        for name, button in self.buttons.items():
            layout.addWidget(button)

        container = QWidget()
        container.setLayout(layout)
        self.setCentralWidget(container)

        # Connect buttons to methods
        self.buttons["RS485 Test"].clicked.connect(self.open_rs485)
        self.buttons["RS232 Test"].clicked.connect(self.open_rs232)
        self.buttons["CANBUS Test"].clicked.connect(self.open_canbus)
        self.buttons["RTC Test"].clicked.connect(self.open_rtc)
        self.buttons["Modbus Test"].clicked.connect(self.open_modbus)
        self.buttons["LED Test"].clicked.connect(self.open_led)

        # Keep references to popups
        self.popups = {}

    def open_rs485(self):
        self.popups["rs485"] = RS485TestWindow()
        self.popups["rs485"].show()

    def open_rs232(self):
        self.popups["rs232"] = RS232TestWindow()
        self.popups["rs232"].show()

    def open_canbus(self):
        self.popups["canbus"] = CANBusTestWindow()
        self.popups["canbus"].show()

    def open_rtc(self):
        self.popups["rtc"] = RTCTestWindow()
        self.popups["rtc"].show()

    def open_modbus(self):
        self.popups["modbus"] = ModbusTestWindow()
        self.popups["modbus"].show()

    def open_led(self):
        self.popups["led"] = LEDTestWindow()
        self.popups["led"].show()

if __name__ == "__main__":
    app = QApplication(sys.argv)
    window = MainWindow()
    window.show()
    sys.exit(app.exec())

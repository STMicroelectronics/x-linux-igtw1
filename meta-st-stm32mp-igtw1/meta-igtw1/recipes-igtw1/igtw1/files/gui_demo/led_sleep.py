# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause

from PyQt6.QtWidgets import QWidget, QVBoxLayout, QHBoxLayout, QPushButton, QLabel
from PyQt6.QtCore import Qt
from PyQt6.QtGui import QFont
import subprocess

class LEDTestWindow(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("LED Test")
        self.setFixedSize(350, 300)
        self.setFont(QFont("Arial", 12))

        # LED configuration: name, initial state, ON command, OFF command, ON color
        self.leds = [
            {
                "name": "LD2",
                "state": False,
                "on_cmd": "gpioset -z -c gpiochip2 4=1 ; sleep 1; killall gpioset",
                "off_cmd": "gpioset -z -c gpiochip2 4=0 ; sleep 1; killall gpioset",
                "on_color": "green"
            },
            {
                "name": "LD3",
                "state": False,
                "on_cmd": "gpioset -z -c gpiochip5 7=1 ; sleep 1; killall gpioset",
                "off_cmd": "gpioset -z -c gpiochip5 7=0 ; sleep 1; killall gpioset",
                "on_color": "green"
            },
            {
                "name": "LD4",
                "state": False,
                "on_cmd": "gpioset -z -c gpiochip2 10=1 ; sleep 1; killall gpioset",
                "off_cmd": "gpioset -z -c gpiochip2 10=0 ; sleep 1; killall gpioset",
                "on_color": "green"
            },
            {
                "name": "LD5",
                "state": False,
                "on_cmd": "gpioset -z -c gpiochip7 8=1 ; sleep 1; killall gpioset",
                "off_cmd": "gpioset -z -c gpiochip7 8=0 ; sleep 1; killall gpioset",
                "on_color": "blue"
            },
            {
                "name": "LD6",
                "state": False,
                "on_cmd": "gpioset -z -c gpiochip0 5=1 ; sleep 1; killall gpioset",
                "off_cmd": "gpioset -z -c gpiochip0 5=0 ; sleep 1; killall gpioset",
                "on_color": "blue"
            },
        ]

        self.indicators = []
        self.buttons = []

        layout = QVBoxLayout()
        for idx, led in enumerate(self.leds):
            h_layout = QHBoxLayout()
            btn = QPushButton(led["name"])
            btn.setCheckable(True)
            btn.setChecked(led["state"])
            btn.clicked.connect(lambda checked, i=idx: self.toggle_led(i))
            self.buttons.append(btn)

            indicator = QLabel()
            indicator.setFixedSize(30, 30)
            indicator.setStyleSheet(self.get_indicator_style(led["state"], led["on_color"]))
            self.indicators.append(indicator)

            h_layout.addWidget(btn)
            h_layout.addWidget(indicator)
            h_layout.addStretch()
            layout.addLayout(h_layout)

        self.setLayout(layout)

    def get_indicator_style(self, state, on_color):
        color = on_color if state else "red"
        return f"background-color: {color}; border-radius: 15px; border: 2px solid black;"

    def toggle_led(self, idx):
        led = self.leds[idx]
        led["state"] = not led["state"]
        # Run the appropriate shell command
        cmd = led["on_cmd"] if led["state"] else led["off_cmd"]
        subprocess.Popen(cmd, shell=True)
        # Update indicator
        self.indicators[idx].setStyleSheet(self.get_indicator_style(led["state"], led["on_color"]))
        # Update button state
        self.buttons[idx].setChecked(led["state"])

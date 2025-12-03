# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause

from PyQt6.QtWidgets import QWidget, QVBoxLayout, QLabel, QTextEdit, QPushButton
from PyQt6.QtCore import Qt, QThread, pyqtSignal
import subprocess
import os
import re

class RTCTestWorker(QThread):
    output_ready = pyqtSignal(str)

    def run(self):
        output = []

        # 1. Check for RTC module at address 0x60 with 'UU'
        try:
            i2c_out = subprocess.check_output(
                "i2cdetect -y 1 | grep  60 | grep UU",
                shell=True, text=True, stderr=subprocess.STDOUT
            )
            module_found = bool(i2c_out.strip())
        except subprocess.CalledProcessError:
            module_found = False

        if module_found:
            output.append("RTC found.\n")
        else:
            output.append("RTC not found at address 0x60 with 'UU'.\n")
            self.output_ready.emit('\n'.join(output))
            return

        # 2. List all /sys/class/rtc* and find the one with i2c address 68
        rtc_dir = "/sys/class/rtc"
        rtc_entries = []
        try:
            for entry in os.listdir(rtc_dir):
                full_path = os.path.join(rtc_dir, entry)
                if os.path.islink(full_path):
                    target = os.readlink(full_path)
                    # Check if the symlink path contains '1-0068' (i2c-1, address 0x68)
                    if re.search(r'1-0068', target):
                        rtc_entries.append(entry)
        except Exception as e:
            output.append(f"Error listing RTC devices: {e}\n")
            self.output_ready.emit('\n'.join(output))
            return

        if not rtc_entries:
            output.append("No RTC device with I2C address 0x68 found.\n")
            self.output_ready.emit('\n'.join(output))
            return

        # Use the first matching RTC entry (e.g., rtc1)
        rtc_name = rtc_entries[0]
        output.append(f"RTC device with I2C address 0x68: {rtc_name}\n")

        # 3. Show directory listing
        device_dir = f"/sys/class/rtc/{rtc_name}/device/"
        output.append(f"Directory listing for {device_dir}:\n")
        try:
            ls_out = subprocess.check_output(
                f"ls -l {device_dir}",
                shell=True, text=True, stderr=subprocess.STDOUT
            )
            output.append(ls_out)
        except subprocess.CalledProcessError as e:
            output.append(f"Error listing directory: {e.output}\n")

        # 4. Show time via hwclock
        rtc_dev = f"/dev/{rtc_name}"
        output.append(f"RTC time from {rtc_dev}:\n")
        try:
            hwclock_out = subprocess.check_output(
                f"hwclock -f {rtc_dev}",
                shell=True, text=True, stderr=subprocess.STDOUT
            )
            output.append(hwclock_out)
        except subprocess.CalledProcessError as e:
            output.append(f"Error reading hwclock: {e.output}\n")

        self.output_ready.emit('\n'.join(output))


class RTCTestWindow(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("RTC Test")
        layout = QVBoxLayout()
        layout.addWidget(QLabel("This is the RTC test window."))

        self.output_text = QTextEdit()
        self.output_text.setReadOnly(True)
        layout.addWidget(self.output_text)

        self.run_button = QPushButton("Run RTC Test")
        self.run_button.clicked.connect(self.run_test)
        layout.addWidget(self.run_button)

        self.setLayout(layout)
        self.worker = None

    def run_test(self):
        self.output_text.clear()
        self.run_button.setEnabled(False)
        self.worker = RTCTestWorker()
        self.worker.output_ready.connect(self.show_output)
        self.worker.finished.connect(lambda: self.run_button.setEnabled(True))
        self.worker.start()

    def show_output(self, text):
        self.output_text.setPlainText(text)

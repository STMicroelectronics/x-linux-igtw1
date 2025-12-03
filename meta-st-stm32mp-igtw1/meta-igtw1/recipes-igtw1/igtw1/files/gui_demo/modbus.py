# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause


from PyQt6.QtWidgets import QWidget, QVBoxLayout, QLabel
from PyQt6.QtCore import QTimer, QProcess, Qt
from PyQt6.QtGui import QFont

class ModbusTestWindow(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("Modbus Test")
        self.setFixedSize(300, 300)  # Fix window size

        # Set font for the window and label
        font = QFont("Arial", 14, QFont.Weight.Bold)
        self.setFont(font)

        self.layout = QVBoxLayout()
        self.temp_label = QLabel("Waiting for output...")
        self.temp_label.setAlignment(Qt.AlignmentFlag.AlignCenter)
        self.temp_label.setFont(font)  # Set font for label
        self.layout.addWidget(self.temp_label)
        self.setLayout(self.layout)

        self.process = QProcess(self)
        self.process.finished.connect(self.handle_finished)
        self.process.readyReadStandardOutput.connect(self.handle_stdout)
        self.process.readyReadStandardError.connect(self.handle_stderr)

        self.latest_output = ""

        self.timer = QTimer(self)
        self.timer.timeout.connect(self.run_command)
        self.timer.start(2000)  # every 2 seconds

        self.run_command()  # initial run

    def run_command(self):
        if self.process.state() == QProcess.ProcessState.NotRunning:
            self.latest_output = ""
            self.process.start("bash", ["-c", "modbus_util | grep Temp"])

    def handle_stdout(self):
        self.latest_output += bytes(self.process.readAllStandardOutput()).decode("utf-8")

    def handle_stderr(self):
        error_output = bytes(self.process.readAllStandardError()).decode("utf-8")
        self.temp_label.setText(f"Error: {error_output}")

    def handle_finished(self):
        # Display the raw output directly
        if self.latest_output.strip():
            self.temp_label.setText(self.latest_output.strip())
        else:
            self.temp_label.setText("No output received.")


    def closeEvent(self, event):
        # Stop the timer
        self.timer.stop()
        # Kill the process if running
        if self.process.state() != QProcess.ProcessState.NotRunning:
            self.process.kill()
            self.process.waitForFinished()
        event.accept()

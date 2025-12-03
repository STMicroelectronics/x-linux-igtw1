# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause

from PyQt6.QtWidgets import QWidget, QVBoxLayout, QLabel, QTextEdit, QPushButton, QMessageBox
from PyQt6.QtCore import QTimer
import serial
from serial.serialutil import SerialException

class RS232TestWindow(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("RS232 Test")

        # Serial port setup
        try:
            self.ser = serial.Serial('/dev/ttySTM3', baudrate=115200, timeout=0.1)
        except serial.SerialException as e:
            QMessageBox.critical(self, "Serial Error", f"Could not open /dev/ttySTM3:\n{e}")
            self.ser = None

        # Layout
        layout = QVBoxLayout()
        layout.addWidget(QLabel("This is the RS232 test window."))

        # Text input for sending
        self.input_text = QTextEdit()
        self.input_text.setPlaceholderText("Type data to send...")
        layout.addWidget(self.input_text)

        # Send button
        self.send_button = QPushButton("Send")
        self.send_button.clicked.connect(self.send_data)
        layout.addWidget(self.send_button)

        # Output area for received data
        self.output_text = QTextEdit()
        self.output_text.setReadOnly(True)
        self.output_text.setPlaceholderText("Received data will appear here...")
        layout.addWidget(self.output_text)

        self.setLayout(layout)

        # Timer for reading serial data
        self.timer = QTimer()
        self.timer.timeout.connect(self.read_data)
        if self.ser:
            self.timer.start(100)  # Poll every 100 ms

    def send_data(self):
        if self.ser:
            text = self.input_text.toPlainText()
            if text:
                self.ser.write(text.encode('utf-8'))
                self.input_text.clear()

    def read_data(self):
        if self.ser and self.ser.in_waiting:
            data = self.ser.read(self.ser.in_waiting)
            if data:
                self.output_text.append(data.decode('utf-8', errors='replace'))

    def closeEvent(self, event):
        if self.timer.isActive():
            self.timer.stop()
        if self.ser:
            self.ser.close()
        event.accept()

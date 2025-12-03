# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause

from PyQt6.QtWidgets import (
    QWidget, QVBoxLayout, QLabel, QTextEdit, QPushButton, QMessageBox
)
from PyQt6.QtCore import QThread, pyqtSignal
import subprocess

class ReceiverThread(QThread):
    data_received = pyqtSignal(str)
    error = pyqtSignal(str)
    no_data = pyqtSignal()

    def run(self):
        max_retries = 3
        for attempt in range(max_retries):
            data_found = False
            try:
                process = subprocess.Popen(
                    ['rs485_util', '-R'],
                    stdout=subprocess.PIPE,
                    stderr=subprocess.PIPE,
                    encoding='utf-8',
                    errors='replace',  # or errors='ignore'
                    text=True,
                    bufsize=1
                )
                for line in process.stdout:
                    if line.startswith("Read Data"):
                        parts = line.split(":", 1)
                        if len(parts) == 2:
                            data = parts[1].strip()
                            if data:
                                self.data_received.emit(data)
                                data_found = True
                process.stdout.close()
                process.wait()
            except Exception as e:
                self.error.emit(str(e))
                return
            if data_found:
                return  # Stop retrying if data was found
        # If we reach here, no data was found in any attempt
        self.no_data.emit()

class RS485TestWindow(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("RS485 Test")

        layout = QVBoxLayout()
        layout.addWidget(QLabel("This is the RS485 test window."))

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

        # Enable Receive button
        self.enable_receive_button = QPushButton("Enable Receive")
        self.enable_receive_button.clicked.connect(self.enable_receive)
        layout.addWidget(self.enable_receive_button)

        self.setLayout(layout)

        # Serial port setup (optional, if you still want to send data)
        try:
            import serial
            from serial import Serial, SerialException
            self.ser = Serial('/dev/ttySTM3', baudrate=9600, timeout=0.1)
        except Exception as e:
            self.ser = None
            QMessageBox.critical(self, "Serial Error", f"Could not open /dev/ttySTM1:\n{e}")

        self.receiver_thread = None

    def send_data(self):
        if self.ser:
            text = self.input_text.toPlainText()
            if text:
                self.ser.write(text.encode('utf-8'))
                self.input_text.clear()

    def enable_receive(self):
        if self.receiver_thread and self.receiver_thread.isRunning():
            QMessageBox.information(self, "Already Running", "Receiver is already enabled.")
            return
        self.receiver_thread = ReceiverThread()
        self.receiver_thread.data_received.connect(self.append_received_data)
        self.receiver_thread.error.connect(self.show_error)
        self.receiver_thread.no_data.connect(self.handle_no_data)
        self.receiver_thread.start()

    def append_received_data(self, data):
        self.output_text.append(data)

    def show_error(self, message):
        QMessageBox.critical(self, "Receiver Error", message)

    def handle_no_data(self):
        QMessageBox.information(self, "No Data", "No data received after 3 attempts.")

    def closeEvent(self, event):
        if self.ser:
            self.ser.close()
        if self.receiver_thread and self.receiver_thread.isRunning():
            self.receiver_thread.terminate()
            self.receiver_thread.wait()
        event.accept()

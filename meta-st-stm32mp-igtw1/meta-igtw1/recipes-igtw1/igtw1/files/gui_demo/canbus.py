# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause

from PyQt6.QtWidgets import QWidget, QVBoxLayout, QHBoxLayout, QLabel, QLineEdit, QPushButton, QTextEdit
from PyQt6.QtCore import QProcess, Qt
from PyQt6.QtGui import QFont

class CANBusTestWindow(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("CANBUS Test")
        self.setFixedSize(400, 300)

        font = QFont("Arial", 12)
        self.setFont(font)

        # --- Send Section ---
        send_layout = QHBoxLayout()
        self.message_input = QLineEdit()
        self.message_input.setPlaceholderText("Type CAN message (e.g. 123#DEADBEEF)")
        self.send_button = QPushButton("Send Data")
        self.send_button.clicked.connect(self.send_can_message)
        send_layout.addWidget(self.message_input)
        send_layout.addWidget(self.send_button)

        # --- Receive Section ---
        receive_label_layout = QHBoxLayout()
        self.receive_label = QLabel("CAN Data receive:")
        self.receive_label.setFont(QFont("Arial", 12, QFont.Weight.Bold))
        self.clear_button = QPushButton("Clear")
        self.clear_button.clicked.connect(self.clear_receive_box)
        receive_label_layout.addWidget(self.receive_label)
        receive_label_layout.addStretch()
        receive_label_layout.addWidget(self.clear_button)

        self.receive_text = QTextEdit()
        self.receive_text.setReadOnly(True)
        self.receive_text.setFont(QFont("Courier", 10))

        # --- Layout ---
        layout = QVBoxLayout()
        layout.addLayout(send_layout)
        layout.addLayout(receive_label_layout)
        layout.addWidget(self.receive_text)
        self.setLayout(layout)

        # --- CAN Receive Process ---
        self.candump_process = QProcess(self)
        self.candump_process.readyReadStandardOutput.connect(self.handle_candump_output)
        self.candump_process.readyReadStandardError.connect(self.handle_candump_error)
        self.candump_process.start("candump", ["-x", "can0"])

    def send_can_message(self):
        message = self.message_input.text().strip()
        if message:
            # Run cansend can0 <message>
            process = QProcess(self)
            process.startDetached("cansend", ["can0", message])
            self.message_input.clear()

    def handle_candump_output(self):
        output = bytes(self.candump_process.readAllStandardOutput()).decode("utf-8")
        for line in output.strip().splitlines():
            if " RX " in line:  # Only show received messages
                self.receive_text.append(line)

    def handle_candump_error(self):
        error = bytes(self.candump_process.readAllStandardError()).decode("utf-8")
        self.receive_text.append(f"Error: {error.strip()}")

    def clear_receive_box(self):
        self.receive_text.clear()

    def closeEvent(self, event):
        # Kill candump process on close
        if self.candump_process.state() != QProcess.ProcessState.NotRunning:
            self.candump_process.kill()
            self.candump_process.waitForFinished()
        event.accept()

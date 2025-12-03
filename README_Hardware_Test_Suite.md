**Table of Contents**

### 1.  Introduction

### 2.  Hardware Prerequisites

### 3.  Software Prerequisites

### 4.  Hardware Setup

### 5.  Application usage

### 6. Appendix


## 1. Introduction  
This application is intened for unit testing of X-STM32MP-IGTW1 using STM32MP257F-DK2 carrier board.

## 2. Hardware prerequisites:  
To validate CANBus, RS485/RS232 additional hardware might be needed if user doesnt have relevant nodes.

**CANBus:** Waveshare USB to CAN Adapter  
(https://robu.in/product/usb-to-can-adapter-model-a-stm32-chip-solution-multiple-working-modes-multi-system-compatible/)

**RS232/RS485:** Waveshare FT232RL USB TO RS232/485/TTL Interface Converter, Industrial Isolation  
(https://robu.in/product/waveshare-usb-to-rs232-rs485-ttl-industrial-isolated-converter/)

**RS485 + MODBUS**: XY-MD02 Temperature and Humidity Transmitter SHT20 Sensor Modbus RS485  
(https://robu.in/product/xy-md02-temperature-and-humidity-transmitter-sht20-sensor-modbus-rs485/)


## 3. Software prerequisites:
    3.1 Install Teraterm, FTDI VCP drivers, waveshare CANBUS drivers and Tool  
      - https://github.com/TeraTermProject/osdn-download/releases/download/teraterm-4_106/teraterm-4.106.exe  
      - https://ftdichip.com/drivers/  
      - USB-CAN-A (refer to: https://www.waveshare.com/wiki/USB-CAN-A#2-CH_CAN_FD_HAT_Connection_Test )  

## 4. Hardware Setup
Overall hardware setup is shown below.  
<img src="_htmresc/media/overall_connection_HW_test_suite.png" width="500" height="500">  

4.1 Connection example for RS485, CANBUS and RS232  
**NOTE: Connect only one of RS485 or RS232 at a time**    
<br>
<br>
<br>
<img src="_htmresc/media/example_connection_rs485_canbus.png" width="500" height="500">  
Sample CANBus and RS485 connection on X-STM32MP-IGTW1.  
<br>
<br>
<br>

<img src="_htmresc/media/rs232_overall_connection.png" width="500" height="500">  
Sample RS232 connection on X-STM32MP-IGTW1.

## 5. Application usage
To launch Test suite application run below commands.
```sh
```$ cd /usr/gateway_demo/gui_demo
```$ su
```# python3 main.py
```
<img src="_htmresc/media/launch_gui_util.png" width="500" height="500">  
<br>
<br>

after running aabove commands Test Application GUI will appear as shown below.  
<br>
<img src="_htmresc/media/gui_util_main_panel.png" width="500" height="500">  

using individual options one can test X-STM32MP-IGTW1 interfaces.

### 5.1. RS485 Test
To test RS485, make sure RS485 jumpers are set before booting the MPU board (STM32MP257F-DK2) and wires are connected on RS485 ports.  
<img src="_htmresc/media/RS485_jumpers.png" width="500" height="500" alt="RS485 Jumpers">  
Jumpers configuration is shown below and for wire connection one can refer 4.1 section above.  

**5.1.1) Launch RS485 Test**  
Click on RS485 test of main Test Application GUI, below UI will appear.  
<img src="_htmresc/media/RS485_main.png" width="500" height="500" alt="RS485 test menu GUI">

**5.1.2) Send Data over RS485 from [MPU + IGTW1] , receive on Laptop Teraterm**  

**NOTE:** Make sure to correctly identify COM port for RS485 Converter/Node. Baud rate is 115200.  
  
<img src="_htmresc/media/RS485_send_hello.png" width="500" height="500" alt="RS485 Send Data">  

on Teraterm, hello text should appear as shown below.  
<img src="_htmresc/media/rs485_hello_send_from_MP2_GUI.png" width="500" height="500" alt="RS485 Send Data">  
  
**5.1.3) Receive Data over RS485 on [MPU + IGTW1], sent by Laptop Teraterm**   
    i) Create ttl script for teraterm to send data. copy below text and create hello.ttl in  "C:\users\Public" folder.  
```sh
;Open the serial port
connect '/C=48'
setspeed 115200
;Send the string
sendln 'Hello, UART!'
;Close the connection
disconnect
```

**NOTE:C=48, modify C='X', where X= COM port of RS485 Receiver , also close any open terminal instances of port X.**

ii) Click on "Receive data" button of RS485 Test window, run below teraterm command to send data via teraterm.  
    
```sh
"C:\Program Files (x86)\teraterm\ttermpro.exe" /m=C:\Users\Public\hello.ttl
```
<img src="_htmresc/media/rs485_receive_from_windows_ttl_script.png" width="500" height="500" alt="RS485 Send Data">  

On MP2 GUi, after running the above command "hello, UART!" text should appear as shown below.  
 <img src="_htmresc/media/RS485_RX.png" width="500" height="500" alt="RS485 Send Data">  

If data is succesfully transmitted and received, Peripheral is OK. 

### 5.2. RS232 Test  
To test RS485, make sure RS232 jumpers are set before booting the MPU board (STM32MP257F-DK2) and wires are connected on RS232 ports.  
<img src="_htmresc/media/RS232_jumpers.png" width="500" height="500" alt="RS232 Jumpers">  
Jumpers configuration is shown below and for wire connection one can refer 4.1 section above.  
**5.2.1) Launch RS232 Test**  
Click on RS232 test of main Test Application GUI, below UI will appear.  

<img src="_htmresc/media/RS232_main_ui.png" width="500" height="500" alt="RS232 test menu GUI">  

**5.2.2) Send Data over RS232 from [MPU + IGTW1] , receive on Laptop Teraterm**  
As RS232 and RS485 share same GPIO Port, RS485 steps can be used to check data transfer.  
make sure jumpers are on RS232 side, RS485 wire connection is removed and only RS232 is connected.  
To send data from MPU, click on send data and to receive data on MPU, send data from Teraterm.  

If data is successfully transmitted and received, Peripheral is OK.  

### 5.3. CANBUS test  
Click on CANBus Test button, and new UI will pop-up.  
NOTE:  
    - Make sure Canbus is configured at windows end.  
    - refer to waveshare link https://www.waveshare.com/wiki/USB-CAN-A#2-CH_CAN_FD_HAT_Connection_Test.  
    - **make sure loopback is OFF**   

Waveshare settings shown below.  
<img src="_htmresc/media/CANBUS_Settings.png" width="700" height="700" alt="CANBus waveshare settings">  

5.3.1) Send and receive Message over CANBus  
Enter message to be sent and click on send as shown below.  
<img src="_htmresc/media/CAN_GUI_Send_Data.png" width="500" height="500" alt="CANBus Send Data">  

also when CANData is send via waveshare or node towards MPU , it will be shown in Receive data section as shown below.
<img src="_htmresc/media/CAN_GUI_RX_Data.png" width="500" height="500" alt="CANBus Receive Data"> 

If data is succesfully transmitted and received, Peripheral is OK.  

### 5.4. RTC Test 
To test RTC, click on RTC Test Button, new UI will appear as shown below.  
<img src="_htmresc/media/RTC_test_main_ui.png" width="500" height="500" alt="RTC UI">  

Click on "Run RTC" button, it will show minimized UI with RTC details  
<img src="_htmresc/media/run_rtc_test_ui.png" width="500" height="500" alt="RTC UI">  

Click on Expand UI (Square between _ and X ) to see complete information and current time set in RTC.  
<img src="_htmresc/media/run_rtc_test_expanded_ui.png" width="500" height="500" alt="RTC UI"> 

If No Errors are seen in UI, Peripheral is OK.  


### 5.4. MODBus Test (Optional)
This option is to test waveshare XY-MD02 MODBUS Temperature and Humid sensor with X-STM32MP-IGTW1.  
Make sure sensor is properly powered and connected to RS485 port, clicking on Modbus test buttons opens a new GUI which will show Temperature value as shown below.  
<img src="_htmresc/media/modbus_test.png" width="500" height="500" alt="RTC UI"> 

If No Errors are seen in UI, Peripheral is OK.  

**NOTE: One might have to disbale Node-Red background thread (`systemctl disable node-red && reboot ` command) as it also uses Modbus utility.**  


### 5.5 LED Test
On Board LED's LD2-LD6 are provided for users to register and indicate events and are open for implementation.  
Using this test menu one can individually control LED states.
To start Test, Click on LED Test button. new UI will pop-up.
<img src="_htmresc/media/LED_test_main_panel.png" width="500" height="500" alt="LED main panel">  
Initially LD2-LD6 LED's are off indicated by red color as shown above.  
To power on LED click on LDx button, its state will change and on UI color will become green.  
In below figure, LD2 and LD6 were toggled.  
<img src="_htmresc/media/LED_test_LD2_LD3_Green.png" width="500" height="500" alt="LED UI state"> 

<img src="_htmresc/media/LD2_LD3_ON.jpg" width="500" height="500" alt="LED state on Board"> 

If User is able to control LED's via this UI, Peripheral is OK. 

## 6. Appendix

<img src="_htmresc/media/ST_logo_2024_blue.png" width="100" height="100" alt="Reference application Demo Setup">

## X-STM32MP-IGTW1 Reference Application Manual

**Table of Contents**

### 1.  Introduction

### 2.  Hardware Prerequisites

### 3.  Setup and Connection Details

### 4.  Provided Files and Software

### 5.  Flashing and Software Installation

### 6.  Network Configuration

### 7.  Node-RED .

### 8.  Hardware Test Suite Application

### 9. Appendix


#### 1.  Introduction

| **Date**      |  *18/08/2025*  | **Board Code**             |  *X-STM32MP-IGTW1*  |
|---------------|----------------|----------------------------|---------------------|
| **Version**   |  *1.0*         | **Supported OpenSTLinux**  |  *6.1*              |

### 2.  Hardware Prerequisites
    
#### 2.1. HW Components List

| S.no | Item Name                                   | Link / Description                                                                                                                                                                                                 |
|------|---------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| 1    | X-STM32MP-IGTW1                             | Board to be arranged locally                                                                                                                                                                                       |
| 2    | STM32MP257F-DK                              | [STM32MP257F-DK - Discovery kit with STM32MP257F MPU - STMicroelectronics](https://www.st.com/en/evaluation-tools/stm32mp257f-dk.html)                                                                             |
| 3    | X-NUCLEO-ISO1A1                             | [X-NUCLEO-ISO1A1 - Industrial isolated input/output expansion board based on STISO620/621, CLT03-2Q3 and IPS1025HQ for STM32 Nucleo - STMicroelectronics](https://www.st.com/en/ecosystems/x-nucleo-iso1a1.html)   |
| 4    | NUCLEO-C092RC                               | [NUCLEO-C092RC - STM32 Nucleo-64 development board with STM32C092RC MCU, supports Arduino and ST morpho connectivity - STMicroelectronics](https://www.st.com/en/evaluation-tools/nucleo-c092rc.html)               |
| 5    | Modbus Node: Temp Sensor: XY-MD01/XY-MD02   | [XY-MD02 Temperature and Humidity Transmitter SHT20 Sensor Modbus RS485](https://robu.in/product/xy-md02-temperature-and-humidity-transmitter-sht20-sensor-modbus-rs485/#tab-product_download_66939_tab)            |
| 6    | Tera-term                                   | To communicate with STM32MP257F-DKs                                                                                                                                                                                |
| 7    | 2 Switches, 2 Light for 24V output from ISO1A1 | -                                                                                                                                                                                                                  |
| 8    | 24V power supply for X-NUCLEO-ISO1A1        | -                                                                                                                                                                                                                  |
| 9    | PC/Tablet                                   | To connect with MP2 via ethernet/wifi                                                                                                                                                                                   |
| 10   | 2 pairs of Cables (8-10 Meters) for RS485 and CANBUS | Note: Long cable loop to demonstrate communication over distance                                                                                                             |
| 11   | Power Supply for STM32MPU Board (USB Type-C PD adapter) | -                                                                                                                                                                                                                  |
| 12   | SD card Reader                            | To flash Image                                                                                                                       |


### 3.  Setup and Connection Details

    a.  STM32MP257F-DK and X-STM32MP-IGTW1 connection
![](_htmresc/media/mp2_igtw1_connection.jpeg)    
        *Figure 1: STM32MP257F-DK + X-STM32MP-IGTW1*
        

    b.  Jumper settings:

        -    RS485 should be enabled
<img src="_htmresc/media/rs485_jumpers.jpeg" width="400" height="400" alt="Jumper Settings">

        -   X-NUCLEO- ISO1A1 + NUCLEO-C092RC  
            (BOTH images are for same configuration just different
            angles/depth)
            
<img src="_htmresc/media/iso_jumpers_view1.jpeg" width="500" height="500" alt="Jumper Settings">
<img src="_htmresc/media/iso_jumpers_view2.jpeg" width="500" height="500" alt="Jumper Settings">

    c.  Cable Connections:

        -   CANBUS Connection from NUCLEO-C092RC to X-STM32MP-IGTW1
  
![Canbus connection C092RC](_htmresc/media/CANBus_connection_c092rc.jpeg)
![Canbus connection MP2](_htmresc/media/CANBus_connection_IGTW1.jpeg)
            

        -   Connection of Temperature/Humidity sensor with X-STM32MP-IGTW1
            a. Connect A with A, B with B port of X-STM32MP-IGTW1 and Sensor.
            b. Connect Power supply to (+ , -) ports of Temperature/Humidity sensor

  ![Temp/Humid sensor connection.](_htmresc/media/RS485_MODBUS_sensor_connection.jpeg)
  ![Temp/Humid sensor connection.](_htmresc/media/RS485_MODBUS_igtw1_connection.jpeg)




### 4.  Provided Files and Software
    1.  X-LINUX-IGTW1: layers and recipes to build IGTW1 image.
   
    2.  X-NUCLEO-C092RC Firmware: C092RC_IGTW1.elf

    

### 5.  Flashing and Software Installation

    1.  STM32MP257F-DK setup: Follow User Manual for X-LINUX-IGTW1.



    2.  X-NUCLEO-C092 setup

        a.  Flash Firmware C092RC_IGTW1.elf using
            stm32CubeProgrammer

        b.  Connect C092+ ISO1A1 with power supply

    3.  MODBUS Sensor setup

        a.  Connect with Power Supply

    4.  Power ON STM32MP257F-DK

        a.  Connect SD Card to STM32MP257F-DK and boot

        b.  Connect tera-term and Check boot logs/shell.

> NOTE: always make sure that (NUCLEO-C092RC+X-NUCLEO-ISO1A1) and Modbus
> sensor are powered ON before booting STM32MP257F-DK

### 6.  Network Configuration:

    1.  MPU acts as a Wi-Fi Hotspot, one can connect it with
        mobile/tablet/Desktop's Wi-Fi etc. using below login.
        
        Hotspot name: STIGTW1Network
        password: igtw1@STmicro
        
        

### 7.  Node-RED.
Node-RED is built on Node.js, taking full advantage of its event-driven, non-blocking model. 
This makes it ideal to run at the edge of the network on low-cost hardware such as the STM32MP as well as in the cloud.
for more details refer to *https://nodered.org/*

**Node-RED GUI and Interaction details**
    1.  Identify Node-red GUI URL

        a.  After connecting with STM32MP257F-DK via wifi-hotspot,
            one can access Node-Red then below are GUI and node-red
            URLs. access them via Tablet/PC.
            
            FLOW URL:
            <http://192.168.50.1:1880/#flow>
            
            GUI URL'S:
            <http://192.168.50.1:1880/ui/>

    2.  Connection and explanation of GUIs

        a.  When Flow URL is used, it asks for authentication.  
            
            2 users are available: guest, admins  
            (password: guest, STNoderedSPS respectively.)  
            NOTE: Don't share admin password with anyone, one can delete
            node accidently and can cause demo to not work.  
            share only guest credentials for viewing.

        b.  Guest cannot edit connections, admin can  
![](_htmresc/media/Node-Red_Login_page.png)
        

         After login
![](_htmresc/media/Node-Red_Flow_page.png)

        c.  When GUI URL is used:
    
![sample GUI.](_htmresc/media/Node-Red_GUI_page.png)

        d.  When switch connected to input of X-NUCLEO-ISO1A1 is pressed, Switch
            A0/A1 and LED 0/LED 1 states are changed in GUI.

### 8.  Hardware Test Suite
       Refer to README_Hardware_Test_Suite.md to run and test RS232, RS485, CANBUS, LED's, RTC peripherals of X-STM32MP-IGTW1.
### 9.  Appendix




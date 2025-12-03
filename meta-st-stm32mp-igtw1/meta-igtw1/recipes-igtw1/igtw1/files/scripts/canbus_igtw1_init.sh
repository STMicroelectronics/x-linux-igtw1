#!/bin/bash

# Copyright (c) 2025 STMicroelectronics. All rights reserved.
#
# This software component is licensed by ST under BSD 3-Clause license,
# the "License"; You may not use this file except in compliance with the
# License. You may obtain a copy of the License at:
#                     opensource.org/licenses/BSD-3-Clause

can_init_1mbps(){
    ip link set can0 type can bitrate 1000000
    ifconfig can0 up
}


can_send_test_data(){
    cansend can0 123#1122334455667788
}


can_receive_data(){
   candump can0 &
   sleep 10
   killall candump
}

can_init_1mbps

#/**
#  ******************************************************************************
#  * @file    Makefile
#  ******************************************************************************
#  * @attention
#  *
#  * Copyright (c) 2025 STMicroelectronics.
#  * All rights reserved.
#  *
#  * This software is licensed under terms that can be found in the LICENSE file
#  * in the root directory of this software component.
#  * If no LICENSE file comes with this software, it is provided AS-IS.
#  *
#  ******************************************************************************
#  */


all: rs485_util modbus_util modbus_util_rt

rs485_util: rs485_test.c
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)


modbus_util: modbus_test.c
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

modbus_util_rt: modbus_temp_humid.c
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

clean: ; rm -rf *.o rs485_util modbus_util

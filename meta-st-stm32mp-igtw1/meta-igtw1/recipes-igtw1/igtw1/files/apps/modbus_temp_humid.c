/**
  ******************************************************************************
  * @file    modbus_temp_humid.c
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdint.h>
#include <linux/serial.h>

#include <linux/gpio.h>

#include <termios.h>

#define DE_GPIO_NODE "/dev/gpiochip0"
#define DE_GPIO_PIN 1
#define DE_LABEL "led_GPIO_A1"


#define RE_GPIO_NODE "/dev/gpiochip9"
#define RE_GPIO_PIN 0
#define RE_LABEL "led_GPIO_Z0"

#define TTY_DEVICE "/dev/ttySTM3"

typedef struct re_de_val {
    int re_val;
    int de_val;
    struct gpiohandle_request req_de;
    struct gpiohandle_request req_re;
};
 
int init_re_de(struct re_de_val *re_de, int fd_re, int fd_de){
    int re = 1; /* disabled , Low Enable */
    int de = 0; /* disabled, High Enable */
    struct gpiohandle_data data;
    int ret;
    if((fd_re == -1 ) || (fd_de == -1)){
        printf("ERROR: FD DE/RE NULL\n");
        return -1;
    }
    /* DE: Z0 Pin */
    re_de->req_de.lineoffsets[0] = DE_GPIO_PIN;
    re_de->req_de.flags = GPIOHANDLE_REQUEST_OUTPUT;
    
    memcpy(re_de->req_de.default_values, &data, sizeof(re_de->req_de.default_values));
    strcpy(re_de->req_de.consumer_label, DE_LABEL);
    re_de->req_de.lines  = 1;
    
    ret = ioctl(fd_de, GPIO_GET_LINEHANDLE_IOCTL, &re_de->req_de);
    if (ret == -1) {
        ret = -errno;
        fprintf(stderr, "Failed to issue DE: GET LINEHANDLE IOCTL (%d)\n",
            ret);
    }
    data.values[0]= de;
    ret = ioctl(re_de->req_de.fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
    if (ret == -1) {
        ret = -errno;
        fprintf(stderr, "Failed to issue %s (%d)\n",
                "GPIOHANDLE_SET_LINE_VALUES_IOCTL", ret);
    }
    
    /* RE: A1 Pin */
    re_de->req_re.lineoffsets[0] = RE_GPIO_PIN;
    re_de->req_re.flags = GPIOHANDLE_REQUEST_OUTPUT;
    
    memcpy(re_de->req_re.default_values, &data, sizeof(re_de->req_re.default_values));
    strcpy(re_de->req_re.consumer_label, RE_LABEL);
    re_de->req_re.lines  = 1;
    
    ret = ioctl(fd_re, GPIO_GET_LINEHANDLE_IOCTL, &re_de->req_re);
    if (ret == -1) {
        ret = -errno;
        fprintf(stderr, "Failed to issue DE: GET LINEHANDLE IOCTL (%d)\n",
                ret);
    }
    data.values[0]= re;
    ret = ioctl(re_de->req_re.fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
    if (ret == -1) {
        ret = -errno;
        fprintf(stderr, "Failed to issue %s (%d)\n",
                "GPIOHANDLE_SET_LINE_VALUES_IOCTL", ret);
    }
    
    printf("succesfully initialized FD's for Linehandles\n");
    return 0;
}

int set_interface_attribs (int fd, int speed, int parity)
{
    struct termios tty;
    if (tcgetattr (fd, &tty) != 0)
    {
        printf("error %d from tcgetattr", errno);
        return -1;
    }
    
    cfsetospeed (&tty, speed);
    cfsetispeed (&tty, speed);
    
    tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8;
    tty.c_iflag &= ~IGNBRK;
    tty.c_lflag = 0;
    tty.c_oflag = 0;
    tty.c_cc[VMIN]  = 7;  /* read blocks size */
    tty.c_cc[VTIME] = 20; /*read timeout */
    
    tty.c_iflag &= ~(IXON | IXOFF | IXANY); // shut off xon/xoff ctrl
    
    tty.c_cflag |= (CLOCAL | CREAD);
    tty.c_cflag &= ~(PARENB | PARODD);
    tty.c_cflag |= parity;
    tty.c_cflag &= ~CSTOPB;
    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ECHONL | ISIG);
    tcflush(fd,TCIOFLUSH);
    if (tcsetattr (fd, TCSANOW, &tty) != 0)
    {
        printf("error %d from tcsetattr", errno);
        return -1;
    }
    return 0;
}


void
set_blocking (int fd, int should_block)
{
    struct termios tty;
    memset (&tty, 0, sizeof tty);
    if (tcgetattr (fd, &tty) != 0)
    {
        printf ("error %d from tggetattr", errno);
        return;
    }
    
    tty.c_cc[VMIN]  = should_block ? 1 : 0;
    tty.c_cc[VTIME] = 5; /* 0.5 seconds read timeout */
    
    if (tcsetattr (fd, TCSANOW, &tty) != 0)
        printf("error %d setting term attributes", errno);
}

/*
    DE is the 'Driver Enable' pin and must be pulled high
    while you're transmitting data */
/*
    RE is the 'Receiver Enable' pin and must be pulled low 
    whenever you want to be able to receive data.
*/

/*
    DE is active-high and RE is active-low
*/

int enable_rx(struct re_de_val *re_de){
    int re_val = 0;
    int ret;
    struct gpiohandle_data data;
    struct gpiohandle_request req;

    printf("RS485:Enabled RX\n");
    re_de->re_val = re_val;
    req = re_de->req_re;
    memcpy(req.default_values, &data, sizeof(req.default_values));
    data.values[0]= re_val;

    ret = ioctl(req.fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
    if (ret == -1) {
        ret = -errno;
        fprintf(stderr, "DE: Failed to issue %s (%d)\n",
                "GPIOHANDLE_SET_LINE_VALUES_IOCTL", ret);
    }
    //sleep(1);
    usleep(10000); /* 10ms */

};

int disable_rx(struct re_de_val *re_de){
    int re_val = 1;
    int ret;
    struct gpiohandle_data data;
    struct gpiohandle_request req;

        printf("RS485:Disabled RX\n");
    re_de->re_val = re_val;
    req = re_de->req_re;
    memcpy(req.default_values, &data, sizeof(req.default_values));
    data.values[0]= re_val;

    ret = ioctl(req.fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
    if (ret == -1) {
        ret = -errno;
        fprintf(stderr, "DE: Failed to issue %s (%d)\n",
                "GPIOHANDLE_SET_LINE_VALUES_IOCTL", ret);
    }
    usleep(10000); /* 10ms */

};

int enable_tx(struct re_de_val *re_de){
    int de_val = 1;
    int ret;
    struct gpiohandle_data data;
    struct gpiohandle_request req;
        printf("RS485:Enabled TX\n");
    re_de->de_val = de_val;
    req = re_de->req_de;
    memcpy(req.default_values, &data, sizeof(req.default_values));
    data.values[0]= de_val;

    ret = ioctl(req.fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
    if (ret == -1) {
        ret = -errno;
        fprintf(stderr, "DE: Failed to issue %s (%d)\n",
                "GPIOHANDLE_SET_LINE_VALUES_IOCTL", ret);
    }
    //sleep(1);
    usleep(10000); /* 10ms */
};

int disable_tx(struct re_de_val *re_de){
    int de_val = 0;
    int ret;
    struct gpiohandle_data data;
    struct gpiohandle_request req;

    printf("RS485:Disabled TX\n");
    re_de->de_val = de_val;
    req = re_de->req_de;
    memcpy(req.default_values, &data, sizeof(req.default_values));
    data.values[0]= 0;

    ret = ioctl(req.fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
    if (ret == -1) {
        ret = -errno;
        fprintf(stderr, "DE: Failed to issue %s (%d)\n",
                "GPIOHANDLE_SET_LINE_VALUES_IOCTL", ret);
    }
    usleep(10000); /* 10ms */
};

int disable_comm(struct re_de_val *re_de){
    disable_tx(re_de);
    disable_rx(re_de);
}


// Function to calculate Modbus CRC16
uint16_t Modbus_CRC16(uint8_t *buf, uint8_t len) {
    uint16_t crc = 0xFFFF;
    for (uint8_t pos = 0; pos < len; pos++) {
        crc ^= (uint16_t)buf[pos];
        for (uint8_t i = 8; i != 0; i--) {
            if ((crc & 0x0001) != 0) {
                crc >>= 1;
                crc ^= 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    printf("crc[0x%x]:0x%x,0x%x\n",crc,(crc >>8)&0xFF, crc&0xFF);
    return crc;
}

#define MD01_DEV_ADDRESS 0x1
#define SCALE_TEMP 0xA      /* scale value = 10 in decimals */
#define SCALE_HUMID 0xA         /* scale value = 10 in decimals */

/* Input Registers */
#define REG_TEMP 0x0001
#define REG_HUMID 0x0002

/* Configuration Registers */
#define REG_BAUD 0x0102
#define REG_DEV_ADDR 0x0102
#define REG_TEMP_CORRECTION 0x0103
#define REG_HUMID_CORRECTION 0x0104
#define REPLY_BUFF_SIZE 7


enum MD01_FUNCTIONS{
    REG_KEEP = 0x3,
    REG_READ = 0x4,
    REG_KEEP_SINGLE = 0x6,
    REG_KEEP_MORE =0x10,
    REG_MAX,
}; 

void build_modbus_request(uint8_t device_addr, uint8_t function_code, uint16_t start_addr, uint16_t quantity, uint8_t *frame) {
    frame[0] = device_addr;
    frame[1] = function_code;
    frame[2] = (start_addr >> 8) & 0xFF; // Starting Address High
    frame[3] = start_addr & 0xFF;        // Starting Address Low
    frame[4] = (quantity >> 8) & 0xFF;   // Quantity High
    frame[5] = quantity & 0xFF;          // Quantity Low

    uint16_t crc = Modbus_CRC16(frame, 6);
    frame[6] = crc & 0xFF;               // CRC HIGH
    frame[7] = (crc >> 8) & 0xFF;        // CRC Low
}

debug_modbus_buff(char *buff,int size){
//#define DEBUG_RX_BUFF
#ifdef DEBUG_RX_BUFF
    int i;
    printf("\n\nByte DUMP:\n");
    for( i=0; i<size; i++){
    printf("[0x%x] ", buff[i]);
    }
#endif
}

int main(int argc, char **argv)
{
    struct gpiohandle_request req_re,req_de;
    struct gpiohandle_data data_re, data_de;
    char de_name[20];
    char re_name[20];
    int fd_de, fd_re, fd_tty, ret,i;
    int try=0;
    struct re_de_val re_de;
    char modbus_rx_buff[12];
    uint8_t modbus_tx_frame[8]; /* Temperature/Humidity Frame */
    struct serial_rs485 rs485conf;
    memset(modbus_rx_buff,0,sizeof(modbus_rx_buff));
    re_de.req_de.fd = (-1);
    re_de.req_re.fd = (-1);

    strcpy(de_name, DE_GPIO_NODE );
    strcpy(re_name, RE_GPIO_NODE );

    /*  Open device: gpiochipX for GPIOs */
    fd_de = open(de_name, 0);
    fd_re = open(re_name, 0);
    if (fd_de == -1) {
        ret = -errno;
        fprintf(stderr, "Failed to open %s\n", de_name);

        return ret;
    }

    if (fd_re == -1) {
        ret = -errno;
        fprintf(stderr, "Failed to open %s\n", re_name);

        return ret;
    }
    
    init_re_de(&re_de, fd_re,fd_de);

    if (close(fd_re) == -1)
        perror("Failed to close RE GPIO character device file");

    if (close(fd_de) == -1)
        perror("Failed to close DE GPIO character device file");


    /*Open TTY*/
    fd_tty = open (TTY_DEVICE , O_RDWR | O_NOCTTY | O_SYNC);
    if (fd_tty < 0)
    {
        printf ("error %d opening %s: %s", errno, TTY_DEVICE, strerror (errno));
        return -1;
    }
    
    if (tcflush(fd_tty, TCIOFLUSH) != 0){
        printf("Failed to Flush Serial port Data\n");
    }

    set_interface_attribs (fd_tty, B9600, 0);  /* set speed to 115,200 bps, 8n1 (no parity) */

start_tx:
    disable_rx(&re_de);
    enable_tx(&re_de);
    /*temperature frame, read one time*/
    //build_modbus_request(0x01, REG_READ, REG_TEMP, 0x0001, modbus_tx_frame);

    /*temperature frame, read continuous*/
    //build_modbus_request(0x01, REG_READ, REG_TEMP, 0x0001, modbus_tx_frame);

    /*temperature, humidity frame, read continuous*/
    build_modbus_request(0x01, REG_READ, REG_TEMP, 0x0002, modbus_tx_frame);
    printf("Send_data\n");
    debug_modbus_buff(modbus_tx_frame,sizeof(modbus_tx_frame));
    write(fd_tty, modbus_tx_frame, sizeof(modbus_tx_frame));
    tcdrain(fd_tty);

    static offset_rd_buff;
start_read:
    disable_tx(&re_de);
    enable_rx(&re_de);

    int read_bytes;
    read_bytes = read(fd_tty, modbus_rx_buff, sizeof(modbus_rx_buff));
    debug_modbus_buff(modbus_rx_buff, sizeof(modbus_rx_buff));
    printf("\n\n");
    i=0;
    while(i < (sizeof(modbus_rx_buff)-9))
    {
        if((modbus_rx_buff[i] == 0x01) && modbus_rx_buff[i+1] == REG_READ ){
            if(modbus_rx_buff[i+2] == 0x04)
            {
                printf("Temp Value:[ %d Celcius]\n",
                    ( (modbus_rx_buff[i+3] << 4 )| (modbus_rx_buff[i+4] ) ) / SCALE_TEMP);
                printf("Humid Value:[ %d RH]\n",
                    ( (modbus_rx_buff[i+5] << 4 )| (modbus_rx_buff[i+6] ) ) / SCALE_HUMID);

            } else {
                printf("Bytes field has invalid value:%d\n", modbus_rx_buff[i+2] );
            }
            goto end;
        }
        i++;
    }
    try++;
    if(try < 5)
        goto start_read;    
end:
    sleep(1);
    disable_rx(&re_de);
    enable_tx(&re_de);
    ret = close(re_de.req_de.fd);
    if (ret == -1) {
        perror("Failed to close DE GPIO LINEHANDLE device file");
        ret = -errno;
    }

    ret = close(re_de.req_re.fd);
    if (ret == -1) {
        perror("Failed to close RE GPIO LINEHANDLE device file");
        ret = -errno;
    }

    close(fd_tty);
    sleep(1);
        return ret; 
}

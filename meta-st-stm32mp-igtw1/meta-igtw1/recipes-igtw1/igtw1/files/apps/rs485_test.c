/**
  ******************************************************************************
  * @file    rs485_test.c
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

#include <linux/gpio.h>

#include <termios.h>

#define RE_GPIO_NODE "/dev/gpiochip0"
#define RE_GPIO_PIN 1
#define RE_LABEL "led_GPIO_A1"


#define DE_GPIO_NODE "/dev/gpiochip9"
#define DE_GPIO_PIN 0
#define DE_LABEL "led_GPIO_Z0"

#define TTY_DEVICE "/dev/ttySTM3"

typedef struct re_de_val {
    int re_val;
    int de_val;
    struct gpiohandle_request req_de;
    struct gpiohandle_request req_re;
};
 
/* Function to check if 'word' exists anywhere in 'buff' of length buff_len */
bool contains_word(const char *buff, int buff_len, const char *word) {
    int word_len = strlen(word);
 
    if (word_len == 0 || buff_len < word_len) {
        return false;
    }
 
    for (int i = 0; i <= buff_len - word_len; i++) {
        if (strncmp(&buff[i], word, word_len) == 0) {
            return true;  /* Found the word at position i */
        }
    }
    return false;  /* Word not found */
}

int init_re_de(struct re_de_val *re_de, int fd_re, int fd_de){
    int re = 1; /* disabled , Low Enable */
    int de = 0; /* disabled, High Enable */
    struct gpiohandle_data data;
    int ret;
    if((fd_re == -1 ) || (fd_de == -1)){
        printf("ERROR: FD DE/RE NULL\n");
        return -1;
    }
    /* DE: Z0 Pin*/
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

    /* RE: A1 */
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
    tty.c_cc[VMIN]  = 0;
    tty.c_cc[VTIME] = 5;
    
    tty.c_iflag &= ~(IXON | IXOFF | IXANY);
    
    tty.c_cflag |= (CLOCAL | CREAD);
    tty.c_cflag &= ~(PARENB | PARODD);
    tty.c_cflag |= parity;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CRTSCTS;
    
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
    tty.c_cc[VTIME] = 5;            // 0.5 seconds read timeout
    
    if (tcsetattr (fd, TCSANOW, &tty) != 0)
        printf("error %d setting term attributes", errno);
}

/*
    DE is the 'Driver Enable' pin and must be pulled high
    while you're transmitting data 

    RE is the 'Receiver Enable' pin and must be pulled low 
    whenever you want to be able to receive data.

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
    data.values[0]= de_val;

    ret = ioctl(req.fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
    if (ret == -1) {
        ret = -errno;
        fprintf(stderr, "DE: Failed to issue %s (%d)\n",
                "GPIOHANDLE_SET_LINE_VALUES_IOCTL", ret);
    }
};

int disable_comm(struct re_de_val *re_de){
    disable_tx(re_de);
    disable_rx(re_de);
}





int main(int argc, char **argv)
{
    struct gpiohandle_request req_re,req_de;
    struct gpiohandle_data data_re, data_de;
    char de_name[20];
    char re_name[20];
    int fd_de, fd_re, fd_tty, i=0, ret;
    struct re_de_val re_de;
    char buff[20];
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
    

    set_interface_attribs (fd_tty, B115200, 0);  /* set speed to 115,200 bps, 8n1 (no parity) */
    set_blocking (fd_tty, 0);                /* set no blocking */

    if(argc == 1) { /*no arguments, send data first, then receive */
        enable_tx(&re_de);
        sleep(1);
        printf("Sending hello! over RS485 \n");
        for(int i=0;i<3;i++){
            write(fd_tty, "hello!\n", 7);           /* send 7 character greeting */
            sleep(1);
        }
        disable_tx(&re_de);
        enable_rx(&re_de);
        printf("Enabled Receive data\n");
        for(int i=0;i<5;i++){
            read(fd_tty, &buff, sizeof(buff));
            sleep(1);
            printf("Read Data[%d]:%s\n",i,buff);
        }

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

    }else if (argc == 2) {
        if (strcmp(argv[1], "-R") == 0){
        /* Receive enable */
            disable_tx(&re_de);
            enable_rx(&re_de);
            sleep(1);
            for(int i=0;i<5;i++){
                read(fd_tty, &buff, sizeof(buff));
                sleep(1);
                    printf("Read Data[%d]:%s\n",i,buff);
            }
        } else if (strcmp(argv[1], "-T") == 0){
        /* Send enable */
            enable_tx(&re_de);
            disable_rx(&re_de);
            sleep(1);
            printf("Sending hello! over RS485 \n");
            for(int i=0;i<2;i++){
                write(fd_tty, "hello!\n", 7);           /* send 7 character greeting */
                sleep(1);
            }
        } else {
            printf("unknown option:%s\n",argv[1]);
            printf("Usage:%s [-R | -T ]\n",argv[0]);
        }
    } else {
            printf("Too many arguments:\n");
            printf("Usage:%s [-R | -T ]\n",argv[0]);
    }

    return ret; 
}

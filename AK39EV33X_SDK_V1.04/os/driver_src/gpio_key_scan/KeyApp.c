#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>  

/*
 *argc:应用程序参数个数
 *argv[]:具体的参数内容，字符串形式 
 *./ledAPP  <filename>  <0:1> 0表示关灯，1表示开灯
 * ./ledAPP /dev/led 0    关灯
 * ./ledAPP /dev/led 1    开灯
 */

#define DEV_NAME    "/dev/GpioScanKey"

int main(int argc, char *argv[])
{
    int fd;
    char vol;
    int ret;

    fd = open(DEV_NAME, O_RDWR);
    if(fd < 0) {
        printf("file %s open failed!\r\n", DEV_NAME);
        return -1;
    }

    while (1)
    {
        if(read(fd,&vol,1))
            printf("ret:%d,scan key :%d\n",ret,vol);
        usleep(1000*10);
    }
    close(fd);

    return 0;
}

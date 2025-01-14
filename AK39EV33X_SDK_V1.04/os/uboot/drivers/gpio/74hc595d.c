/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @Date: 2024-06-03 15:06:47
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2024-09-15 17:31:18
 * @FilePath: /uboot/drivers/gpio/74hc595d.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include <config.h>
#include <common.h>
#include <fdtdec.h>
#include <libfdt.h>
#include <asm/arch-ak39ev33x/ak_gpio.h>
#define NODE_PATH "/_74hc595d_control"
#define _74HC595D_DEFAULT_VOL 0x0

static int _74hc595d_si = -1;
static int _74hc595d_rck = -1;
static int _74hc595d_sck = -1;

static int _74hc595d26_data_write(char data)
{
    return -1;
    int i = 0;

    for (i = 8; i >= 1; i--)
    {
        gpio_set_pin_level(_74hc595d_si, (data & 0x80) ? 1 : 0);
        data <<= 1;
        udelay(1);
        gpio_set_pin_level(_74hc595d_sck, 0);
        udelay(2);
        gpio_set_pin_level(_74hc595d_sck, 1);
    }
    udelay(1);
    gpio_set_pin_level(_74hc595d_rck, 0);
    udelay(2);
    gpio_set_pin_level(_74hc595d_rck, 1);
    udelay(2);
    return 0;
}

int initr_74hc595d(const void *blob)
{
    return -1;
    int i;
    int node;
    unsigned int ret = 0; // i;

    ret = fdt_check_header(blob);
    if (0 != ret)
    {
        printf("fdt_check_header err:%d\n", ret);
        return -1;
    }

    node = fdt_path_offset(blob, NODE_PATH);
    if (node < 0)
    {
        printf("WARNING: Missing _74hc595d_control node:%d\n", node);
        return -1;
    }

    _74hc595d_si = fdtdec_get_valoffset_int(blob, node, "gpio_si", 1, -1);
    _74hc595d_rck = fdtdec_get_valoffset_int(blob, node, "gpio_rck", 1, -1);
    _74hc595d_sck = fdtdec_get_valoffset_int(blob, node, "gpio_sck", 1, -1);
    printf("Init +74HC595D\nSI:%d   RCK:%d  SCK:%d \n\n", _74hc595d_si, _74hc595d_rck, _74hc595d_sck);

    if (_74hc595d_si == -1 || _74hc595d_rck == -1 || _74hc595d_sck == -1)
    {
        return -1;
    }

    gpio_set_pin_as_gpio(_74hc595d_si);
    gpio_direction_output(_74hc595d_si, 0);

    gpio_set_pin_as_gpio(_74hc595d_rck);
    gpio_direction_output(_74hc595d_rck, 0);

    gpio_set_pin_as_gpio(_74hc595d_sck);
    gpio_direction_output(_74hc595d_sck, 0);

    return 0;
}
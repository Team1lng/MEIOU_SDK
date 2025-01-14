#include "stdlib.h"
#include "fcntl.h"
#include <dirent.h>
#include "string.h"
#include <sys/stat.h>
#include "stdio.h"
#include <linux/fb.h>
#include <sys/mman.h>
#include <sys/ioctl.h>

#define FB_UPGRADE_DEV "/dev/fb0"

#define UPGRADE_NONE            0X00
#define UPGRADE_FIRMWARE_FLG    0X01
#define UPGRADE_PHOTO_FLG       0X10
static unsigned char upgrade_flag = UPGRADE_NONE;
static unsigned char cur_upgrade_flag = UPGRADE_NONE;

static int upgrade_total = 0;
static int upgrade_count = 1;


#define MMCBLK0_PATH     "/dev/mmcblk0"
#define MMCBLK0P1_PATH  "/dev/mmcblk0p1"

#define SDCARD_PATH         "/mnt/tf/"
#define DST_PATH        "/etc/config/"

#define FIRMWARE_SRC_PATH     SDCARD_PATH"two_wire_indoor.update"
#define FIRMWARE_DST_PATH     DST_PATH"two_wire_indoor.update"


#define APP_NAME                "ANYKA37E.BIN"
#define FIRMWARE__TMP_APP        "/tmp/two_wire_indoor.update"
#define APP_DST_PATH            DST_PATH"ANYKA37E.BIN"
#define APP_TMP_APP                "/tmp/ANYKA37E.BIN & | tee /mnt/tf/run.log"

#define PHOTO_SRC_PATH     "/etc/config/Photo/"
#define PHOTO_BACKUP_PATH    SDCARD_PATH"backup/"

static int backup_photo_total = 0;
static int copy_ring_total = 0;

static int check_sdcard_insert(void) {

    int cur_insert = 0;
    if (access(MMCBLK0P1_PATH, F_OK) == 0) {
        cur_insert = (access(MMCBLK0P1_PATH, F_OK) == 0) ? 1 : 0;
    } else {
        cur_insert = (access(MMCBLK0_PATH, F_OK) == 0) ? 1 : 0;
    }
    return cur_insert;
}


static void mount_sdcard(void) {

    mkdir(SDCARD_PATH, 0777);
    if (access(MMCBLK0P1_PATH, F_OK) == 0) {
        system("mount /dev/mmcblk0p1 " SDCARD_PATH);
    } else {
        system("mount /dev/mmcblk0 " SDCARD_PATH);
    }


    /*****************
    创建backup文件夹
    ******************/
    if (access(PHOTO_BACKUP_PATH, F_OK) != 0) {
        mkdir(PHOTO_BACKUP_PATH, 0777);
    }
    system("sync");
}


static int check_upgrade_firmware(void) {

    if (access(FIRMWARE_SRC_PATH, F_OK) == 0) {

        upgrade_flag |= UPGRADE_FIRMWARE_FLG;
        upgrade_total++;
        printf("find firmware \n\r");
        return 1;
    }
    return 0;
}


static int check_file_is_photo(const char *file) {

    char *dot = strrchr(file, '.') + 1;
    if (strncasecmp(dot, "jpg", 3) == 0) {
        return 1;
    }
    return 0;
}

static int check_photo_src(void) {

    char cmd_buffer[64] = {0};
    sprintf(cmd_buffer, "find %s -type f", PHOTO_SRC_PATH);

    FILE *pf = popen(cmd_buffer, "r");
    char buffer[128] = {0};
    while (fgets(buffer, 128, pf)) {
        if (check_file_is_photo(buffer) == 1) {
            backup_photo_total++;
        }
        memset(buffer, 0, sizeof(buffer));
    }
    pclose(pf);
    return backup_photo_total ? 1 : 0;
}

static int check_backup_photo(void) {

    if (access(PHOTO_SRC_PATH, F_OK) == 0) {
        if (check_photo_src() == 0) {
            return 0;
        }
        upgrade_flag |= UPGRADE_PHOTO_FLG;
        upgrade_total++;
        printf("find photo \n\r");
        return 1;
    }
    return 0;
}

static int upgrade_load(void) {

    int reslut = 0;
    reslut = check_upgrade_firmware();
    reslut |= check_backup_photo();
    return reslut;
}


static int fb_fd = -1;
static long fb_size = 0;
static unsigned char *fb_addres = NULL;
static int srceen_width = 0;
static int srceen_height = 0;


static void draw_rect(int x, int y, int w, int h, int color) {

    unsigned char *dst_addr = fb_addres + y * srceen_width * 3 + x * 3;
    unsigned char r = (color >> 16) & 0xFF;
    unsigned char g = (color >> 8) & 0xFF;
    unsigned char b = (color) & 0xFF;
    int j, i;
    int line_size = w * 3;
    for (j = 0; j < h; j++) {

        for (i = 0; i < line_size; i += 3) {

            dst_addr[j * srceen_width * 3 + i] = r;
            dst_addr[j * srceen_width * 3 + i + 1] = g;
            dst_addr[j * srceen_width * 3 + i + 2] = b;
        }
    }
}


static void draw_progress_bg(void) {

    draw_rect(212, 290, 600, 1, 0x2693FF);
    draw_rect(811, 290, 1, 20, 0x2693FF);
    draw_rect(212, 290, 1, 20, 0x2693FF);
    draw_rect(212, 309, 600, 1, 0x2693FF);
}

static int fb_open(void) {

    /**************
    设置fb的分辨率
    ***************/
    system("fbset -fb /dev/fb0 -g 1024 600 1024 600 24");

    fb_fd = open(FB_UPGRADE_DEV, O_RDWR);
    if (fb_fd < 0) {
        printf("----------->>>open %s fail \n\r", FB_UPGRADE_DEV);
        return 0;
    }

    struct fb_fix_screeninfo finfo;
    ioctl(fb_fd, FBIOGET_FSCREENINFO, &finfo);

    struct fb_var_screeninfo vinfo;
    ioctl(fb_fd, FBIOGET_VSCREENINFO, &vinfo);

    long linesize = vinfo.xres * vinfo.bits_per_pixel / 8;
    fb_size = linesize * vinfo.yres;

    srceen_width = vinfo.xres;
    srceen_height = vinfo.yres;
    printf("srceen width:%d,height:%d \n\r", srceen_width, srceen_height);
    fb_addres = (unsigned char *) mmap(0, finfo.smem_len, PROT_READ | PROT_WRITE, MAP_SHARED, fb_fd, 0);
    memset(fb_addres, 0x00, fb_size);
    draw_progress_bg();
    printf("srceen addres :%p size:%d\n\r", fb_addres, finfo.smem_len);
    return 1;
}

static int fb_close(void) {
    if ((fb_fd == -1) || (fb_addres == NULL)) {
        goto EXIT;
    }
    munmap(fb_addres, fb_size);
    close(fb_fd);
    EXIT:
    //ak_sdk_exit();
    return 1;
}

static void printf_progress(int per) {

    unsigned char str_buffer[128] = {0};
    int str_len = 0;
    if (cur_upgrade_flag == UPGRADE_FIRMWARE_FLG) {
        sprintf(str_buffer, "upgrade firmware:%d%%", per);
    } else if (cur_upgrade_flag == UPGRADE_PHOTO_FLG) {
        sprintf(str_buffer, "backup Photo:%d%%", per);
    }
    printf("%s", str_buffer);
    str_len = strlen(str_buffer);
    while (str_len--) {
        putc('\b', stdout);
    }
    fflush(stdout);
}


static int draw_progress(int per) {

    int upgrade_per = upgrade_count * 594 / upgrade_total;
    int width = upgrade_per * per / 100;
    if (width > 594) {
        printf("error :w = %d per=%d count=%d total=%d\n", width, per, upgrade_count, upgrade_total);
        return 0;
    }
    draw_rect(215, 292, width, 16, 0x2693FF);
    printf_progress(per);
    return 0;
}

static int file_size_get(FILE *fp) {

    fseek(fp, 0, SEEK_END);
    int file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    return file_size;
}

static void upgrade_firmware_start(void) {

    int file_size = 0;
    int read_size = 0;
    int read_len = 0;
    unsigned char read_buffer[10 * 1024] = {0};

    if ((upgrade_flag & UPGRADE_FIRMWARE_FLG) == 0x00) {
        return;
    }
    system("killall ANYKA37E.BIN");
    system("rm -rf /tmp/*");

    FILE *src_fp = NULL;
    FILE *dst_fp = NULL;
    /*********************************
    打开升级包，判断是否存在有升级包
    *********************************/
    src_fp = fopen(FIRMWARE_SRC_PATH, "r");
    if (src_fp == NULL) {
        printf("open %s fail \n\r", FIRMWARE_SRC_PATH);
        goto EXIT;
    }
    /*******************
    判断是否有旧的升级包
    *******************/
    if (access(FIRMWARE_DST_PATH, F_OK) == 0) {
        remove(FIRMWARE_DST_PATH);
    }

    dst_fp = fopen(FIRMWARE_DST_PATH, "w");
    if (dst_fp == NULL) {
        printf(" open %s fail \n\r", FIRMWARE_DST_PATH);
        goto EXIT;
    }

    file_size = file_size_get(src_fp);

    /************************
    清屏和重置升级标志
    ************************/
    cur_upgrade_flag = UPGRADE_FIRMWARE_FLG;
    while ((read_len = fread(read_buffer, 1, 10 * 1024, src_fp)) > 0) {

        fwrite(read_buffer, read_len, 1, dst_fp);
        read_size += read_len;
        /*******************
        当前文件占用的百分比
        ********************/
        draw_progress(read_size * 100 / file_size);
    }
    system("rm -rf /etc/config/user_data.cfg");
    EXIT:
    if (src_fp != NULL) {
        fclose(src_fp);
    }
    if (dst_fp != NULL) {
        fclose(dst_fp);
    }
    char chmod_buffer[128] = {0};
    sprintf(chmod_buffer, "chmod -R 777 %s", FIRMWARE_DST_PATH);
    system(chmod_buffer);
    system("sync");
    upgrade_count++;
}

static void upgrade_start(void) {

    upgrade_firmware_start();
    putc('\n', stdout);
    fflush(stdout);

    //char buffer[128] = {0};
    //memset(buffer, 0, sizeof(buffer));
    //sprintf(buffer, "rm -rf /tmp/* ;tar -xzvf %s -C /tmp;chmod -R 777 /tmp/*", FIRMWARE_DST_PATH);
    //printf("%s\n\r", buffer);
    //system(buffer);
}


static void run_system_bin(void) {

    char buffer[128] = {0};
    //sprintf(buffer, "cp %s %s", FIRMWARE_DST_PATH, FIRMWARE__TMP_APP);
    //printf("%s\n\r", buffer);
    //system(buffer);

    //printf("run_system_bin ---------------- 1\n\r");

    //char buffer[128] = {0};
    //memset(buffer, 0, sizeof(buffer));
    //sprintf(buffer, "tar -xzvf %s -C /tmp", FIRMWARE__TMP_APP);
    sprintf(buffer, "rm -rf /tmp/* ;tar -xzvf %s -C /tmp;chmod -R 777 /tmp/*;%s ", FIRMWARE_DST_PATH, APP_TMP_APP);
    printf("%s\n\r", buffer);
    system(buffer);
    //printf("run_system_bin ---------------- 2\n\r");
    //sprintf(buffer, "rm -rf %s", FIRMWARE__TMP_APP);
    //printf("%s\n\r", buffer);
    //system(buffer);

    //sprintf(buffer, "chmod -R 777 /tmp/*");
    //printf("%s\n\r", buffer);
    //system(buffer);
    //printf("run_system_bin ---------------- 1\n\r");
    //system(APP_TMP_APP);
    //printf("run_system_bin ---------------- 2\n\r");
}


static void upgrade_param_init(void) {

    system("[ \"`lsmod | grep ak_fb`\" != \"\" ] && echo mode exist  ||  insmod /usr/modules/ak_fb.ko");
    system("[ \"`lsmod | grep ak_gui`\" != \"\" ] && echo mode exist  ||  insmod /usr/modules/ak_gui.ko");

    //if (access(PHOTO_SRC_PATH, F_OK) != 0) {
    //    mkdir(PHOTO_SRC_PATH, 0777);
    //}
    //system("sync");
}

int main(int argc, char **argv) {

    /********************
    检测SDcard 是否插入
    *********************/
    if (check_sdcard_insert() == 0) {
        goto EXIT;
    }

    /********************
    挂载SDcard
    *********************/
    mount_sdcard();

    /***************
    加载更新的数据包
    *****************/
    if (upgrade_load() == 0) {
        goto EXIT;
    }
    upgrade_param_init();

    if (fb_open() == 0) {
        goto EXIT;
    }

    /***************
    开始升级
    *****************/
    printf("start upgrade \n\r");
    upgrade_start();

    EXIT:
    fb_close();

    run_system_bin();
    exit(0);
}



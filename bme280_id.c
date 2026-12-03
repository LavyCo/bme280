#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <i2c/smbus.h>

#define I2C_BUS "/dev/i2c-1"
#define BME280_ADDR 0x76
#define ID_REG 0xD0

int main(void)
{
    int fd;
    int id;

    fd = open(I2C_BUS, O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    if (ioctl(fd, I2C_SLAVE, BME280_ADDR) < 0) {
        perror("ioctl");
        close(fd);
        return 1;
    }

    id = i2c_smbus_read_byte_data(fd, ID_REG);
    if (id < 0) {
        perror("read");
        close(fd);
        return 1;
    }

    printf("BME280 Chip ID: 0x%02X\n", (unsigned int)id);

    close(fd);

    return 0;
}
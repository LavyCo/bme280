#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <i2c/smbus.h>

#define I2C_DEVICE "/dev/i2c-1"
#define BME280_ADDR 0x76

#define CTRL_HUM_REG  0xF2
#define STATUS_REG    0xF3
#define CTRL_MEAS_REG 0xF4

#define TEMP_MSB_REG  0xFA
#define TEMP_LSB_REG  0xFB
#define TEMP_XLSB_REG 0xFC

#define DIG_T1_REG 0x88
#define DIG_T2_REG 0x8A
#define DIG_T3_REG 0x8C
int open_sensor(void)
{
    int fd = open(I2C_DEVICE, O_RDWR);

    if (fd < 0) {
        perror("Failed to open I2C device");
        return -1;
    }

    if (ioctl(fd, I2C_SLAVE, BME280_ADDR) < 0) {
        perror("Failed to select BME280");
        close(fd);
        return -1;
    }

    return fd;
}
int read_calibration(int fd, uint16_t *dig_T1,
                     int16_t *dig_T2, int16_t *dig_T3)
{
    int t1, t2, t3;

    t1 = i2c_smbus_read_word_data(fd, DIG_T1_REG);
    t2 = i2c_smbus_read_word_data(fd, DIG_T2_REG);
    t3 = i2c_smbus_read_word_data(fd, DIG_T3_REG);

    if (t1 < 0 || t2 < 0 || t3 < 0) {
        perror("Failed to read calibration");
        return -1;
    }

    *dig_T1 = (uint16_t)t1;
    *dig_T2 = (int16_t)t2;
    *dig_T3 = (int16_t)t3;

    return 0;
}
int start_measurement(int fd)
{
    if (i2c_smbus_write_byte_data(fd, CTRL_HUM_REG, 0x00) < 0) {
        perror("Failed to configure humidity");
        return -1;
    }

    if (i2c_smbus_write_byte_data(fd, CTRL_MEAS_REG, 0x21) < 0) {
        perror("Failed to start measurement");
        return -1;
    }

    usleep(10000);

    return 0;
}
int read_raw_temperature(int fd, int32_t *adc_T)
{
    uint8_t data[3];
    int ret;

    ret = i2c_smbus_read_i2c_block_data(fd, TEMP_MSB_REG,
                                       3, data);

    if (ret != 3) {
        fprintf(stderr, "Failed to read temperature\n");
        return -1;
    }

    *adc_T = ((int32_t)data[0] << 12) |
             ((int32_t)data[1] << 4) |
             ((int32_t)data[2] >> 4);

    return 0;
}
double compensate_temperature(int32_t adc_T,
                              uint16_t dig_T1,
                              int16_t dig_T2,
                              int16_t dig_T3)
{
    int32_t var1, var2, t_fine, T;

    var1 = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1)))
            * ((int32_t)dig_T2)) >> 11;

    var2 = (((((adc_T >> 4) - ((int32_t)dig_T1)) *
              ((adc_T >> 4) - ((int32_t)dig_T1))) >> 12) *
              ((int32_t)dig_T3)) >> 14;

    t_fine = var1 + var2;

    T = (t_fine * 5 + 128) >> 8;

    return T / 100.0;
}
int main(void)
{
    int fd;
    uint16_t dig_T1;
    int16_t dig_T2, dig_T3;
    int32_t adc_T;
    double temperature;

    fd = open_sensor();

    if (fd < 0)
        return 1;

    if (read_calibration(fd, &dig_T1, &dig_T2, &dig_T3) < 0)
        goto error;

    if (start_measurement(fd) < 0)
        goto error;

    if (read_raw_temperature(fd, &adc_T) < 0)
        goto error;

    temperature = compensate_temperature(adc_T,
                                         dig_T1,
                                         dig_T2,
                                         dig_T3);

    printf("Temperature: %.2f C\n", temperature);

    close(fd);
    return 0;

error:
    close(fd);
    return 1;
}
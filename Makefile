CC = $(HOME)/rpi-buildroot-2026.08/output/host/bin/aarch64-linux-gcc

CFLAGS = -Wall -Wextra -Werror -g
LDLIBS = -li2c

TARGETS = bme280_id bme280_temp

.PHONY: all clean

all: $(TARGETS)

bme280_id: bme280_id.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

bme280_temp: bme280_temp.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

clean:
	rm -f $(TARGETS)
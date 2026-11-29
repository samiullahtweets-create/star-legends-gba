ifeq ($(strip $(DEVKITARM)),)
$(error Set DEVKITARM - install devkitPro with the gba-dev package)
endif

CC      := $(DEVKITARM)/bin/arm-none-eabi-gcc
OBJCOPY := $(DEVKITARM)/bin/arm-none-eabi-objcopy
GBAFIX  := $(DEVKITPRO)/tools/bin/gbafix
CFLAGS  := -O2 -Wall -mthumb -mthumb-interwork

all: starlegends.gba

starlegends.gba: main.c
	$(CC) -specs=gba.specs $(CFLAGS) main.c -o starlegends.elf
	$(OBJCOPY) -O binary starlegends.elf starlegends.gba
	$(GBAFIX) starlegends.gba -tSTARLEGENDS

clean:
	rm -f starlegends.elf starlegends.gba

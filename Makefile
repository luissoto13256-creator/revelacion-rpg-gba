PREFIX   := arm-none-eabi-
CC       := $(PREFIX)gcc
AS       := $(PREFIX)as
OBJCOPY  := $(PREFIX)objcopy
SIZE     := $(PREFIX)size

TARGET   := rom/revelacion-rpg.gba
ELF      := build/revelacion-rpg.elf

CFLAGS   := -mcpu=arm7tdmi -mthumb -mthumb-interwork -O2 -Wall -Wextra \
            -ffreestanding -fno-strict-aliasing -fno-builtin -Iinclude \
            -Wno-unused-parameter
ASFLAGS  := -mcpu=arm7tdmi -mthumb-interwork
LDFLAGS  := -T gba.ld -nostdlib -Wl,--gc-sections -lgcc

C_SRCS   := $(wildcard src/*.c)
S_SRCS   := $(wildcard src/*.s)
OBJS     := $(patsubst src/%.c,build/%.o,$(C_SRCS)) \
            $(patsubst src/%.s,build/%.o,$(S_SRCS))

.PHONY: all clean

all: $(TARGET)

build:
	@mkdir -p build rom

build/%.o: src/%.s | build
	$(AS) $(ASFLAGS) -o $@ $<

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c -o $@ $<

$(ELF): $(OBJS) gba.ld | build
	$(CC) -mcpu=arm7tdmi -mthumb-interwork -o $@ $(OBJS) $(LDFLAGS)
	$(SIZE) $@

$(TARGET): $(ELF) tools/gba_fix.py
	$(OBJCOPY) -O binary $< $@
	python3 tools/gba_fix.py $@ "REVELACION" "BRVE" "LS"

clean:
	rm -rf build $(TARGET)

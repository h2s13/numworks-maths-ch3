Q ?= @
CC = arm-none-eabi-gcc
NWLINK = npx --yes nwlink@0.0.19

CFLAGS = $(shell $(NWLINK) eadk-cflags) -Os -Wall -Wextra -std=c11
LDFLAGS = -Wl,--relocatable -nostartfiles --specs=nano.specs --specs=nosys.specs -lm

SRCS = src/main.c src/ui.c src/stats.c src/lessons.c
OBJS = $(patsubst src/%.c,target/%.o,$(SRCS))

.PHONY: all clean run

all: target/maths_ch3.nwa

target:
	$(Q) mkdir -p target

target/icon.o: src/icon.png | target
	@echo "ICON    $<"
	$(Q) $(NWLINK) png-icon-o $< $@

target/%.o: src/%.c | target
	@echo "CC      $<"
	$(Q) $(CC) $(CFLAGS) -c $< -o $@

target/maths_ch3.nwa: $(OBJS) target/icon.o
	@echo "LD      $@"
	$(Q) $(CC) $(CFLAGS) $(OBJS) target/icon.o -o $@ $(LDFLAGS)

run: target/maths_ch3.nwa
	$(Q) $(NWLINK) install-nwa $<

clean:
	$(Q) rm -rf target

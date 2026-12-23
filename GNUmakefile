# My additions to the CubeMX Makefile.
# "make" reads this file first. CubeMX never changes it.

# 1. Load everything from CubeMX's Makefile
include Makefile

# 2. List your own .c files here (one per line, " \" on every line but the last)
MY_SOURCES = \
Core/Src/encoder.c

# 3. Skip any file CubeMX already lists, so nothing is compiled twice
MY_SOURCES := $(filter-out $(C_SOURCES),$(MY_SOURCES))

# 4. Add them to the build
C_SOURCES += $(MY_SOURCES)
vpath %.c $(sort $(dir $(MY_SOURCES)))
$(BUILD_DIR)/$(TARGET).elf: $(addprefix $(BUILD_DIR)/,$(notdir $(MY_SOURCES:.c=.o)))

C_CODE = main.c
ASM_CODE = 
CLEAN = test.bin

all: test.bin

USER_BIN_FILE = test
INSTALL_BINS = test.bin

include $(BUILD_HELPERS)/Makefile.common
include $(BUILD_HELPERS)/Makefile.user

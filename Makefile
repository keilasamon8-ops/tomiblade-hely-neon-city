TARGET = NeonCity
OBJS = main.o

BUILD_PRX = 1
PSP_EBOOT_TITLE = Tomiblade y Hely Neon City

EXTRA_TARGETS = EBOOT.PBP

include $(PSPSDK)/lib/build.mak

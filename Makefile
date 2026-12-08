TARGET = game
OBJS = main.o
CFLAGS = -O2 -G0 -Wall
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti -std=c++11
LIBS = -lpspgu -lpspgum -lpspctrl -lpspdisplay -lpspaudio -lpspaudiolib -lpspsdk -lc -lpspuser -lpspkernel
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Night City Ripperdoc
PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

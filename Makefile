EE_BIN = SLUS_999.99
EE_OBJS = main.o
EE_LIBS = -lpatches -lkernel

all: $(EE_BIN)

clean:
	rm -f $(EE_BIN) $(EE_OBJS)

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal

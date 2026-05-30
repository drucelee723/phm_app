CROSS_COMPILE ?= arm-linux-gnueabihf-
CC = $(CROSS_COMPILE)gcc
CFLAGS = -DNOT_USE_DYNAMIC_LOADING
TARGET = unix
CAN_DRIVER = can_socket
TIMERS_DRIVER = timers_unix

INCLUDES = -Iinclude -Iinclude/$(TIMERS_DRIVER) -Iinclude/$(TARGET) -I./

DRV_OBJS = drv/can_socket/can_socket.o	\
		   drv/timers_unix/timers_unix.o \
		   drv/unix/unix.o

SRC_OBJS = src/dcf.o \
		   src/emcy.o \
		   src/lifegrd.o \
		   src/nmtMaster.o \
		   src/nmtSlave.o \
		   src/objacces.o \
		   src/pdo.o \
		   src/sdo.o \
		   src/states.o \
		   src/sync.o \
		   src/timer.o

OBJS_FILE = CAN0SlaveOD.o CAN1SlaveOD.o $(DRV_OBJS) $(SRC_OBJS)

OBJS = $(OBJS_FILE)

all: $(OBJS)

$(OBJS_FILE): %.o:%.c
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ -c $<
	
CAN0SlaveOD.c CAN1SlaveOD.c: CAN0SlaveOD.od CAN1SlaveOD.od
#	$(MAKE) -C ../../objdictgen gnosis
	python ../../../tools/objdictgen/objdictgen.py CAN0SlaveOD.od CAN0SlaveOD.c
	python ../../../tools/objdictgen/objdictgen.py CAN1SlaveOD.od CAN1SlaveOD.c

clean:
	rm -f $(OBJS)

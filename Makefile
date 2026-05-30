TOP_DIR = $(shell .\tools\pwd)
OUT_DIR	=$(TOP_DIR)\out
CROSS_COMPILE = $(TOP_DIR)\tools\toolchain\bin\arm-linux-gnueabihf-

AS		    = $(CROSS_COMPILE)as
LD		    = $(CROSS_COMPILE)ld
CC		    = $(CROSS_COMPILE)gcc
AR		    = $(CROSS_COMPILE)ar
STRIP		= $(CROSS_COMPILE)strip
RANLIB		= $(CROSS_COMPILE)ranlib
DDBUILDER		=perl $(TOP_DIR)\tools\ddbuilder.pl
FILEINCLUDER	=$(TOP_DIR)\tools\fileincluder
CFGGEN 			=$(TOP_DIR)\tools\CfgGen
DATADEFIO		=$(TOP_DIR)\tools\datadef_io.py
MAPCOMP			=$(TOP_DIR)\tools\mapcomp
VERSION			=$(TOP_DIR)\tools\version
RENFILE 		=perl $(TOP_DIR)\tools\renfile.pl
CONFIG          =kwt_config.ini

APP_NAME = k_app

MAJOR_VER = szt16d2
MINOR_VER1 = phm
MINOR_VER2 = app

TAR_NAME = $(MAJOR_VER)_$(MINOR_VER1)_$(MINOR_VER2)

TRDP_ENABLE=1
DIS32_FAT  =1
#define communication type of VCU 
#VCU_COMM = CANOPEN
VCU_COMM = MVB
#VCU_COMM = ETH
#define FAT Enable for Diagnose Record
FAT=1
#define Diagnose Record in File System Format
EVENT_FAT=1
#define BBOX in File System Format
BBOX_FAT=1
INOBUS_ENABLE=0

BUILD_ROOT   := $(TOP_DIR)\product
MAIN_FILE    := $(BUILD_ROOT)\app\main.c

SRC_FILE     := $(BUILD_ROOT)\common\src\kwt_base.c	\
			    $(BUILD_ROOT)\common\src\kwt_comm.c	\
				$(BUILD_ROOT)\common\src\kwt_iniparse.c	\
			    $(BUILD_ROOT)\modules\kwt_dismon\src\kwt_dismon.c \
				$(BUILD_ROOT)\modules\kwt_dismon\src\dismonCfg.c \
				$(BUILD_ROOT)\modules\kwt_aio\src\hvac_aio.c \
				$(BUILD_ROOT)\modules\kwt_log\src\elog.c \
				$(BUILD_ROOT)\modules\kwt_log\src\elog_file.c \
				$(BUILD_ROOT)\modules\kwt_log\src\elog_file_port.c \
				$(BUILD_ROOT)\modules\kwt_log\src\elog_port.c \
				$(BUILD_ROOT)\modules\kwt_log\src\elog_utils.c \
				$(BUILD_ROOT)\modules\kwt_log\src\kwt_log.c \
				$(BUILD_ROOT)\modules\kwt_phm\src\data_packet.c \
				$(BUILD_ROOT)\modules\kwt_phm\src\ftp_transfer.c \
				$(BUILD_ROOT)\modules\kwt_phm\src\tcp_func.c \
				$(BUILD_ROOT)\modules\kwt_phm\src\ftp_thread.c \
				$(BUILD_ROOT)\modules\kwt_phm\src\ftpClient.c \
				$(BUILD_ROOT)\hal\can\src\kwt_can.c \
				$(BUILD_ROOT)\hal\eeprom\src\kwt_eeprom.c \
				$(BUILD_ROOT)\hal\eth\src\kwt_eth.c \
				$(BUILD_ROOT)\hal\fpga\src\kwt_fpga_spi.c \
				$(BUILD_ROOT)\hal\fpga\src\kwt_fpga_sdio.c \
				$(BUILD_ROOT)\hal\fpga_reg\src\fpga_reg.c \
				$(BUILD_ROOT)\hal\led\src\kwt_led.c \
				$(BUILD_ROOT)\hal\rtc\src\kwt_rtc.c \
				$(BUILD_ROOT)\hal\gpio\src\kwt_gpio.c \
				$(BUILD_ROOT)\user\ec1_lib_params_vrs00770\parameters.c \
				$(BUILD_ROOT)\user\par\par_def.c \
				$(BUILD_ROOT)\user\par\par_def_asm.c \
				$(BUILD_ROOT)\user\par\par_srv.c \
				$(BUILD_ROOT)\user\event_cfg\event_cfg.c \
				$(BUILD_ROOT)\user\ec1_lib_glib_vrs00736\versions\versions.c \
				$(BUILD_ROOT)\user\ec1_lib_glib_vrs00736\crc16\crc16.c \
				$(BUILD_ROOT)\user\ec1_lib_glib_vrs00736\rtc\rtc.c \
				$(BUILD_ROOT)\user\app\app_thread.c \
				$(BUILD_ROOT)\user\err_trigger\err_trigger.c

INC_PATH     := -I$(BUILD_ROOT)\common\include \
				-I$(BUILD_ROOT)\modules\kwt_log\include \
				-I$(BUILD_ROOT)\modules\kwt_dismon\include \
				-I$(BUILD_ROOT)\modules\kwt_aio\include \
				-I$(BUILD_ROOT)\modules\kwt_phm\include \
				-I$(BUILD_ROOT)\hal\can\include \
				-I$(BUILD_ROOT)\hal\fpga_reg\include \
				-I$(BUILD_ROOT)\hal\fpga\include \
		        -I$(BUILD_ROOT)\hal\eth\include \
				-I$(BUILD_ROOT)\hal\led\include \
				-I$(BUILD_ROOT)\hal\rtc\include \
				-I$(BUILD_ROOT)\hal\uart\include \
				-I$(BUILD_ROOT)\hal\misc\include \
				-I$(BUILD_ROOT)\hal\eeprom\include \
				-I$(BUILD_ROOT)\hal\gpio\include \
				-I$(BUILD_ROOT)\libs\ec1_lib_glib_vrs00736 \
				-I$(BUILD_ROOT)\libs\iniparse\include \
				-I$(BUILD_ROOT)\libs\gpioctrl\include \
				-I$(BUILD_ROOT)\libs\socketcan\include \
				-I$(BUILD_ROOT)\user \
				-I$(BUILD_ROOT)\user\app\fat_app \
				-I$(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727 \
				-I$(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727_cfg \
				-I$(BUILD_ROOT)\user\ec1_lib_glib_vrs00736 \
				-I$(BUILD_ROOT)\user\ec1_lib_glib_vrs00736\rtc \
				-I$(BUILD_ROOT)\user\ec1_lib_params_vrs00770 \
				-I$(BUILD_ROOT)\user\ec1_lib_types_vrs00715

USR_DEF = 

SRC_TRDP	:= $(BUILD_ROOT)\third_party\trdp_2.1.0.0\vos\common\vos_mem.c   \
		       $(BUILD_ROOT)\third_party\trdp_2.1.0.0\vos\common\vos_utils.c \
		       $(BUILD_ROOT)\third_party\trdp_2.1.0.0\vos\posix\vos_sock.c   \
		       $(BUILD_ROOT)\third_party\trdp_2.1.0.0\vos\posix\vos_thread.c \
		       $(BUILD_ROOT)\third_party\trdp_2.1.0.0\common\trdp_stats.c    \
		       $(BUILD_ROOT)\third_party\trdp_2.1.0.0\common\trdp_utils.c    \
		       $(BUILD_ROOT)\third_party\trdp_2.1.0.0\common\trdp_pdindex.c  \
		       $(BUILD_ROOT)\third_party\trdp_2.1.0.0\common\trdp_pdcom.c    \
		       $(BUILD_ROOT)\third_party\trdp_2.1.0.0\common\tlp_if.c        \
		       $(BUILD_ROOT)\third_party\trdp_2.1.0.0\common\tlc_if.c        

INC_TRDP += -I$(BUILD_ROOT)\third_party\trdp_2.1.0.0\vos\api
INC_TRDP += -I$(BUILD_ROOT)\third_party\trdp_2.1.0.0\vos\posix
INC_TRDP += -I$(BUILD_ROOT)\third_party\trdp_2.1.0.0\common
INC_TRDP += -I$(BUILD_ROOT)\third_party\trdp_2.1.0.0\api


DEF_TRDP+= -DPOSIX -D__linux -DL_ENDIAN

ifeq ($(TRDP_ENABLE),1)
	SRC_FILE += $(SRC_TRDP)
	INC_PATH += $(INC_TRDP)
	USR_DEF  += $(DEF_TRDP)    
endif

SRC_TRDP_APP += $(BUILD_ROOT)\user\app\trdp_app\src\trdp_cfg.c
SRC_TRDP_APP += $(BUILD_ROOT)\user\app\trdp_app\src\trdp_diag.c
SRC_TRDP_APP += $(BUILD_ROOT)\user\app\trdp_app\src\trdp_proc.c
SRC_TRDP_APP += $(BUILD_ROOT)\user\app\trdp_app\src\trdp_thread.c

INC_TRDP_APP += -I$(BUILD_ROOT)\user\app\trdp_app\include

ifeq ($(TRDP_ENABLE),1)
	SRC_FILE += $(SRC_TRDP_APP)
	INC_PATH += $(INC_TRDP_APP)
	USR_DEF  += $(DEF_TRDP_APP)    
endif


SRC_DIS32_APP += $(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727\dis32_online.c
SRC_DIS32_APP += $(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727\dis32_archive.c
SRC_DIS32_APP += $(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727\dis32_archive_ram.c
SRC_DIS32_APP += $(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727\dis32_archive_var.c
SRC_DIS32_APP += $(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727\dis32_sampling.c
SRC_DIS32_APP += $(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727\dis32_sampling_buffer.c

INC_DIS32_APP += -I$(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727
INC_DIS32_APP += -I$(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727_cfg

SRC_FILE += $(SRC_DIS32_APP)
INC_PATH += $(INC_DIS32_APP)

SRC_FAT_APP += $(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727\dis32_archive_fat.c
SRC_FAT_APP += $(BUILD_ROOT)\user\app\fat_app\fat_app.c
SRC_FAT_APP += $(BUILD_ROOT)\user\app\fat_app\fat_thread.c
SRC_FAT_APP += $(BUILD_ROOT)\user\event_fat\event_fat.c
SRC_FAT_APP += $(BUILD_ROOT)\user\event_fat\event_info.c
SRC_FAT_APP += $(BUILD_ROOT)\user\event_fat\event_var_str.c

INC_FAT_APP += -I$(BUILD_ROOT)\user\ec1_lib_dis32_vrs00727
INC_FAT_APP += -I$(BUILD_ROOT)\user\app\fat_app
INC_FAT_APP += -I$(BUILD_ROOT)\user\event_fat

DEF_FAT_APP += -DDIS32_FAT

ifeq ($(DIS32_FAT), 1)
	SRC_FILE += $(SRC_FAT_APP)
	INC_PATH += $(INC_FAT_APP)
	USR_DEF  += $(DEF_FAT_APP)
endif

VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\cch.c
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\mdfl_lp.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\mdfl_ls.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\mue_acc.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\mue_pd.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\mue_sv.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\muell_ls.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\tcn_ap.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\tcn_as.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\tcn_bls.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\tcn_lp.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\third_party\tcn_drv\tcn_ls.c

VCU_COMM_SRC  += $(BUILD_ROOT)\user\com_mvb\mvb_cfg.c 
VCU_COMM_SRC  += $(BUILD_ROOT)\user\com_mvb\mvb_cfg_dis.c 

VCU_COMM_INC += -I$(BUILD_ROOT)\third_party\tcn_drv
VCU_COMM_INC += -I$(BUILD_ROOT)\user\com_mvb

VCU_COMM_DEF += 

ifeq ($(VCU_COMM),MVB)
	SRC_FILE += $(VCU_COMM_SRC)
	INC_PATH += $(VCU_COMM_INC)
	USR_DEF  += $(VCU_COMM_DEF)    
endif 

SRC_INOBUS += $(BUILD_ROOT)\user\inobus\inobus_reg.c
SRC_INOBUS += $(BUILD_ROOT)\user\inobus\inobus_pdmsg.c
SRC_INOBUS += $(BUILD_ROOT)\user\inobus\inobus_diag.c
SRC_INOBUS += $(BUILD_ROOT)\user\inobus\inobus_mdmsg.c
SRC_INOBUS += $(BUILD_ROOT)\user\inobus\inobus_msg_cfg.c
SRC_INOBUS += $(BUILD_ROOT)\user\inobus\inobus.c

INC_INOBUS += -I$(BUILD_ROOT)\user\inobus

ifeq ($(INOBUS_ENABLE), 1)
	SRC_FILE += $(SRC_INOBUS)
	INC_PATH += $(INC_INOBUS)
endif

ifeq ($(FAT),1)
  USR_DEF+= -D"FAT"
endif
ifeq ($(EVENT_FAT),1)
  USR_DEF+= -D"EVENT_FAT"
endif
ifeq ($(BBOX_FAT),1)
  SRC_BBOX_FAT += $(BUILD_ROOT)\user\bbox\bbox.c
  SRC_BBOX_FAT += $(BUILD_ROOT)\user\bbox\bbox_fat.c
  SRC_BBOX_FAT += $(BUILD_ROOT)\user\bbox\bbox_var_str.c
  
  INC_BBOX_FAT += -I$(BUILD_ROOT)\user\bbox

  SRC_FILE +=$(SRC_BBOX_FAT)
  INC_PATH += $(INC_BBOX_FAT)
  USR_DEF  += -D"BBOX_FAT"
endif
USR_DEF += -D"Q_DIS_SD_ENABLED"

LDFLAGS := -lpthread -lm -lrt -lstdc++
LDFLAGS += -g -Wall -Wl,-gc-sections -Wl,-Map,$(OUT_DIR)/$(APP_NAME).map

CFLAGS := -g -Wall -O0 -gdwarf-2 -ffast-math -fomit-frame-pointer -std=gnu99 $(USR_DEF) 

LIBS = -L$(BUILD_ROOT)\libs
LIBS += $(BUILD_ROOT)\libs\iniparse\libiniparser.a
LIBS += -L$(BUILD_ROOT)\libs\gpioctrl -lgpctrl
LIBS += -L$(BUILD_ROOT)\libs\socketcan -lsocketcan

OBJS = $(SRC_FILE:%.c=%.o) $(MAIN_FILE:%.c=%.o)

TARGET := $(OUT_DIR)\$(APP_NAME)

all: $(TARGET) pre
	@del $(TOP_DIR)\tools\.kwt_build_success > NUL 2>&1
	@if exist $(TARGET) (cd /d $(TOP_DIR)\tools && .\addr_limit.bat $(APP_NAME))
	@cp -f $(TARGET) $(OUT_DIR)\$(APP_NAME).elf
	@cp -v $(BUILD_ROOT)\app\kwt_config.ini $(OUT_DIR)
	@cd /d $(OUT_DIR) && @$(MAPCOMP) $(APP_NAME).elf > NUL 2>&1
	@del $(OUT_DIR)\$(APP_NAME).elf > NUL 2>&1
	@del $(OUT_DIR)\$(MAJOR_VER)_$(MINOR_VER1)_$(MINOR_VER2)_* > NUL 2>&1
	@cd /d $(OUT_DIR) && @tar -cf $(TAR_NAME).tar $(APP_NAME) $(APP_NAME).ar $(CONFIG)
	@$(RENFILE) --verbose --input-file $(OUT_DIR)\$(MAJOR_VER)_$(MINOR_VER1)_$(MINOR_VER2).tar --template $(OUT_DIR)\$(MAJOR_VER)_$(MINOR_VER1)_$(MINOR_VER2)_@B.tar --def-file $(BUILD_ROOT)\modules\kwt_dismon\include\diag_df.h
	@echo "******** build $(TARGET) success! ********"
	@echo "******** build $(TARGET) success! ********"
	@echo "******** build $(TARGET) success! ********"

pre:
	@$(VERSION) --verbose --file $(BUILD_ROOT)\modules\kwt_dismon\include\diag_df.h

$(TARGET): $(OBJS)
	$(CC)  $^ -o $@  $(CFLAGS) $(LIBS) $(LDFLAGS)

$(OBJS): %.o:%.c
	$(CC) -c $(CFLAGS) $(INC_PATH) $< -o $@ 

clean:
	@del /s $(BUILD_ROOT)\*.o > NUL 2>&1
	@del $(OUT_DIR)\$(APP_NAME)* $(OUT_DIR)\$(MAJOR_VER)_$(MINOR_VER1)_$(MINOR_VER2)_* > NUL 2>&1
	@del $(OUT_DIR)\datadef.100 > NUL 2>&1
	@del $(TOP_DIR)\tools\.kwt_build_success > NUL 2>&1
	@echo "******** clean success! ********"

.PHONY: var_cfg
var_cfg:
	python tools/var_cfg.py product/libs/ec1_lib_dis32_vrs00727_cfg/dis32_def.h     product/user/event_fat/event_var_str.c 
	python tools/var_cfg.py product/user/bbox/bbox_def.h                            product/user/bbox/bbox_var_str.c 
	@echo "******** var cfg success ********"

.PHONY: all clean
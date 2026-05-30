#include "../ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "../ec1_lib_rpm335_vrs00713/speed_measuring.h"          //AA
#include "../ec2_tm12.3_mas_vrs01093/ec2_tm12.3_mas_vrs01093_var.h"  //AA

#include "../ec2_7ev_rcp_vrs00790_cfg/version_test/version_test_cfg.h"
#include "../ec2_tm12.3_mas_vrs01093/state_machine_states.h"
#include "../ec2_tm12.3_mas_vrs01093/state_machine_states_app.h"
#include "../ec2_tm12.3_mas_vrs01093/isr_adc.h"
#include "../ec1_lib_sys_vrs00684/brd_measurement/brd_measurement.h"
#include "../ec2_tm12.3_mas_vrs01093/cooling.h"
#include "../ec2_tm12.3_mas_vrs01093/var_bin_in_out.h"
#include "../ec2_lib_rcpafe_vrs00946/charge_dc.h"
#include "../ec2_tm12.3_mas_vrs01093/contactor.h"
#include "../ec2_tm12.3_mas_vrs01093/control_service.h"
#include "../ec1_lib_glib_vrs00736/rtc/rtc.h"
#include "../ec2_tm12.3_mas_vrs01093/vcu_comm/vcu_app_inf.h"
#ifdef TCU_TCU_CAN
#include "../ec2_tm12.3_mas_vrs01093/tcu_tcu_com.h"
#endif
#include "../ec2_tm12.3_mas_vrs01093/direction.h"
#include "../ec2_tm12.3_mas_vrs01093/adhesion.h"
#include "../ec2_tm12.3_mas_vrs01093/velocity.h"
#include "../ec2_tm12.3_mas_vrs01093/speed.h"
#include "../ec2_tm12.3_mas_vrs01093/mode.h"
#include "../ec2_tm12.3_interface_vrs01108/tm12_mas_mpi.h"
#include "../ec2_tm12.3_mas_vrs01093/canio_srv.h"
#include "../ec2_tm12.3_mas_vrs01093/power.h"
#include "../ec2_tm12.3_mas_vrs01093/torq_real.h"
#include "../ec2_tm12.3_mas_vrs01093/overspeed.h"
#include "../ec2_tm12.3_mas_vrs01093/torq_rq.h"

#include "../ec1_lib_dis32_vrs00727/dis32_sampling.c"

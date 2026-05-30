#ifndef HVAC_AIOBIT_H
#define HVAC_AIOBIT_H

#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <comm_def.h>

#define ARRAYSTART 0
#define ARRAYSIZE  16
#define ARRAY32    32
#define ARRAY64    64

#define C1AI_TMP_START  0
#define C2AI_TMP_START  16
#define C3AI_TMP_START  32
#define CAI_TMP_SIZE    24

#define C1AI_VC_START   8
#define C2AI_VC_START   24
#define C3AI_VC_START   40
#define CAI_VC_SIZE     24

#define C1AO_PWM_START  0
#define C2AO_PWM_START  2
#define C3AO_PWM_START  4
#define CAO_SIZE        6

extern volatile UINT16_X nCardCAi[ARRAY64];  //C1AI,C2AI,C3AI
extern volatile UINT16_X nCardCAo[CAO_SIZE];  //C1AO,C2AO,C3AO

typedef struct 
{
  U16 fChn0;
  U16 fChn1;
  U16 fChn2;
  U16 fChn3;
  U16 fChn4;
  U16 fChn5;
  U16 fChn6;
  U16 fChn7;
  U16 fChn8;
  U16 fChn9;
  U16 fChn10;
  U16 fChn11;
  U16 fChn12;
  U16 fChn13;
  U16 fChn14;
  U16 fChn15;
  U16 fPwm1;
  U16 fPwm2;
}T_AIO_STATUS_CHNS;

//CardC1 AI-16
#define fCardC1Ai_0  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn0      //CardC1 AI chn0
#define fCardC1Ai_1  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn1      //CardC1 AI chn1
#define fCardC1Ai_2  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn2      //CardC1 AI chn2
#define fCardC1Ai_3  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn3      //CardC1 AI chn3
#define fCardC1Ai_4  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn4      //CardC1 AI chn4
#define fCardC1Ai_5  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn5      //CardC1 AI chn5
#define fCardC1Ai_6  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn6      //CardC1 AI chn6
#define fCardC1Ai_7  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn7      //CardC1 AI chn7
#define fCardC1Ai_8  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn8      //CardC1 AI chn8
#define fCardC1Ai_9  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn9      //CardC1 AI chn9  
#define fCardC1Ai_10 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn10     //CardC1 AI chn10
#define fCardC1Ai_11 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn11     //CardC1 AI chn11
#define fCardC1Ai_12 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn12     //CardC1 AI chn12
#define fCardC1Ai_13 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn13     //CardC1 AI chn13
#define fCardC1Ai_14 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn14     //CardC1 AI chn14
#define fCardC1Ai_15 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART])->fChn15     //CardC1 AI chn15
#define fCardC1Ao_0  ((volatile T_AIO_STATUS_CHNS *) &nCardCAo[C1AO_PWM_START])->fPwm1  //CardC1 AO pwm1
#define fCardC1Ao_1  ((volatile T_AIO_STATUS_CHNS *) &nCardCAo[C1AO_PWM_START])->fPwm2  //CardC1 AO pwm2

//CardC2 AI-16
#define fCardC2Ai_0  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn0   //CardC2 AI chn0
#define fCardC2Ai_1  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn1   //CardC2 AI chn1
#define fCardC2Ai_2  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn2   //CardC2 AI chn2
#define fCardC2Ai_3  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn3   //CardC2 AI chn3
#define fCardC2Ai_4  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn4   //CardC2 AI chn4  
#define fCardC2Ai_5  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn5   //CardC2 AI chn5
#define fCardC2Ai_6  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn6   //CardC2 AI chn6  
#define fCardC2Ai_7  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn7   //CardC2 AI chn7
#define fCardC2Ai_8  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn8   //CardC2 AI chn8
#define fCardC2Ai_9  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn9   //CardC2 AI chn9
#define fCardC2Ai_10 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn10  //CardC2 AI chn10  
#define fCardC2Ai_11 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn11  //CardC2 AI chn11  
#define fCardC2Ai_12 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn12  //CardC2 AI chn12
#define fCardC2Ai_13 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn13  //CardC2 AI chn13
#define fCardC2Ai_14 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn14  //CardC2 AI chn14
#define fCardC2Ai_15 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE])->fChn15  //CardC2 AI chn15
#define fCardC2Ao_0  ((volatile T_AIO_STATUS_CHNS *) &nCardCAo[C2AO_PWM_START])->fPwm1         //CardC2 AO pwm1
#define fCardC2Ao_1  ((volatile T_AIO_STATUS_CHNS *) &nCardCAo[C2AO_PWM_START])->fPwm2         //CardC2 AO pwm2


//CardC3 AI-16
#define fCardC3Ai_0  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn0   //CardC3 AI chn0   
#define fCardC3Ai_1  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn1   //CardC3 AI chn1
#define fCardC3Ai_2  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn2   //CardC3 AI chn2
#define fCardC3Ai_3  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn3   //CardC3 AI chn3
#define fCardC3Ai_4  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn4   //CardC3 AI chn4
#define fCardC3Ai_5  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn5   //CardC3 AI chn5
#define fCardC3Ai_6  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn6   //CardC3 AI chn6
#define fCardC3Ai_7  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn7   //CardC3 AI chn7
#define fCardC3Ai_8  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn8   //CardC3 AI chn8
#define fCardC3Ai_9  ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn9   //CardC3 AI chn9
#define fCardC3Ai_10 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn10  //CardC3 AI chn10
#define fCardC3Ai_11 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn11  //CardC3 AI chn11
#define fCardC3Ai_12 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn12  //CardC3 AI chn12
#define fCardC3Ai_13 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn13  //CardC3 AI chn13
#define fCardC3Ai_14 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn14  //CardC3 AI chn14
#define fCardC3Ai_15 ((volatile T_AIO_STATUS_CHNS *) &nCardCAi[ARRAYSTART+ARRAYSIZE*2])->fChn15  //CardC3 AI chn15
#define fCardC3Ao_0  ((volatile T_AIO_STATUS_CHNS *) &nCardCAo[C3AO_PWM_START])->fPwm1           //CardC3 AO pwm1
#define fCardC3Ao_1  ((volatile T_AIO_STATUS_CHNS *) &nCardCAo[C3AO_PWM_START])->fPwm2           //CardC3 AO pwm2

#endif
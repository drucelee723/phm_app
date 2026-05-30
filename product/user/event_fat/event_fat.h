/**
 * @file event_fat.h
 * @brief event fat Header File.
 * @version 0.1.0
 */
#ifndef __EVENT_FAT_H__
#define __EVENT_FAT_H__

#include "ec1_lib_types_vrs00715.h"
#include "fat_app.h"
#include "log.h"

#define Q_DIS_SD_N_EVENTS            (1000)       /**< Number of events saved in sd card*/
#define EVE_SUBFOLDER_NUM            (10)
#define EVE_NUM_OF_SUBFLODER         (Q_DIS_SD_N_EVENTS/EVE_SUBFOLDER_NUM)

#define rtos_snprintf                snprintf
#define rtos_kprintf                 log_f_i
#define rtos_aprintf                 log_f_i

/****************************************************************************************************************************
                                                             ----------
                                                            | 0:/event |
                                                             ----------
                                                                 |
                       -------------------------------------------------------------------------------------
                      |                                          |                                          |          
                    ------                                     ------                                     ------       
                   | hdr1 |                                   | hdr2 |                ...                | hdrN |      
                    ------                                     ------                                     ------       
                      |                                          |                                          |          
         -----------------------                    -----------------------                    -----------------------   
        |      |      |         |                  |      |      |         |                  |      |      |         |
              ---    ---       ---                       ---    ---       ---                       ---    ---       ---
       hdr   | 0 |  | 1 | ... | 9 |               hdr   | 0 |  | 1 | ... | 9 |               hdr   | 0 |  | 1 | ... | 9 |
              ---    ---       ---                       ---    ---       ---                       ---    ---       ---
               |                                          |                                          |          
       --------------------                       --------------------                       --------------------     
      |        |           |                     |        |           |                     |        |           |   
     e00      e02   ...   e99                   e00      e02   ...   e99                   e00      e02   ...   e99  


*********************************************************************************************************************************/

extern U8 b_delete_events;
extern const U16 nEveHeadLength;
extern const U16 nEveInfoLength;
extern const U16 nEveArchLenLength;
extern const U16 nEveVarListLength;
extern const U16 nEveSampleLength;
extern U16 start_eve_idx_dis;


void    event_fat_init(void);
void    event_fat_process(void);
FRESULT event_get_file_name(U16 file_idx, char ** filename);




#endif 


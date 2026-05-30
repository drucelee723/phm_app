/* ==========================================================================
 *
 *  File      : TCN_BLS.C
 *
 *  Purpose   : Bus Controller Link Layer Selector
 *              - HOST: PC
 *              - OS  : - Windows 9x       (Microsoft Visual C++ V6.0)
 *                      - Windows NT/2K/XP (Microsoft Visual C++ V6.0)
 *              - UART: MVB UART Emulation 'MDFULL'
 *                      accessible over PAR communication channel
 *
 *  Project   : TCN Driver Software for D013
 *              - MVB UART Emulation Protocol (d-000206-nnnnnn)
 *              - TCN Software Architecture   (d-000487-nnnnnn)
 *
 *  Licence   : Duagon Software Licence (see file 'licence.txt')
 *
 * --------------------------------------------------------------------------
 *
 *  (C) COPYRIGHT, Duagon GmbH, CH-8953 Dietikon, Switzerland
 *  All Rights Reserved.
 *
 * ==========================================================================
 */


/* ==========================================================================
 *
 *  Project specific Definitions used for Conditional Compiling
 *
 * ==========================================================================
 */
#include <tcn_prj.h>


/* ==========================================================================
 *
 *  Include Files
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  TCN Software Architecture
 * --------------------------------------------------------------------------
 */
#include <tcn_def.h>
#include <tcn_bls.h>

/* --------------------------------------------------------------------------
 *  TCN Bus Controller Link Layer - MDFULL
 * --------------------------------------------------------------------------
 */
#include <mdfl_bc.h>
#include <mdfl_ls.h>
#include <mdfl_lp.h>
#ifdef TCN_MD
#   include <mdfl_lm.h>
#endif /* #ifdef TCN_MD */


/* ==========================================================================
 *
 *  MUE Link Layer 'MDFULL'
 *
 * ==========================================================================
 */

/* --------------------------------------------------------------------------
 *  Bus Controller Structure for MUE Link Layer 'MDFULL'
 * --------------------------------------------------------------------------
 */
MDFULL_BUS_CTRL bc_mdfl =
{
  /* ------------------------------------------------------------------
   *  UART (static values)
   *
   *  NOTE:
   *  Values not used. See project specific implementation 'mue_acc'.
   * ------------------------------------------------------------------
   */
  /* address of UART register RBR/THR                                 */
  (WORD32)0,

  /* address of UART register LSR                                     */
  (WORD32)0,

  /* size of a UART register (number of bytes)                        */
  (UNSIGNED32)0,

  /* timeout by loop (~10ms for MDFULL)                               */
  (UNSIGNED32)0,


  /* ------------------------------------------------------------------
   *  LS (static values)
   * ------------------------------------------------------------------
   */
  /* device status capability                                         */
  /* - FALSE - no   DS capability                                     */
  /* - TRUE  - with DS capability                                     */
  FALSE,

  /* bus administrator capability                                     */
  /* - FALSE - no   BA capability                                     */
  /* - TRUE  - with BA capability                                     */
  FALSE,

  /* max. number of entries in the BA list                            */
  8192u,

  /*MUE (dynamic values)                 							  */
  MUE_RESULT_OK,
  0u,

  /*Error Counters (dynamic values)            						  */
  0u,
  0u,


  /*LP (dynamic values)                     						  */
  0u,
  {0},

  /* ------------------------------------------------------------------
   *  dynamic values (ignore)
   *  NOTE:
   *  Dynamic values will be set to 0 by initialisation of the
   *  variable and later modified by the software.
   * ------------------------------------------------------------------
   */
};

/* --------------------------------------------------------------------------
 *  Bus Controller Link Layer Service Descriptor for Supervision (SV)
 *  (MUE Link Layer 'MDFULL')
 * --------------------------------------------------------------------------
 */
#define BLS_DESC_SV_MDFL /* (of type 'BLS_DESC_SV')                     */  \
{                                                                           \
    /* ------------------------------------------------------------------   \
     *  LSBI procedures                                                     \
     * ------------------------------------------------------------------   \
     */                                                                     \
    /* a procedure of type 'LS_INIT'                                    */  \
    mdfull_ls_init,                                                         \
    /* a procedure of type 'LS_SERVICE_HANDLER'                         */  \
    mdfull_ls_service_handler                                               \
}

/* --------------------------------------------------------------------------
 *  Bus Controller Link Layer Service Descriptor for Process Data (PD)
 *  (MUE Link Layer 'MDFULL')
 * --------------------------------------------------------------------------
 */
#define BLS_DESC_PD_MDFL /* (of type 'BLS_DESC_PD')                     */  \
{                                                                           \
    /* ------------------------------------------------------------------   \
     *  LPBI procedures                                                     \
     * ------------------------------------------------------------------   \
     */                                                                     \
    /* a procedure of type 'LP_INIT'                                    */  \
    mdfull_lp_init,                                                         \
    /* a procedure of type 'LP_MANAGE'                                  */  \
    mdfull_lp_manage,                                                       \
    /* a procedure of type 'LP_PUT_DATASET'                             */  \
    mdfull_lp_put_dataset,                                                  \
    /* a procedure of type 'LP_GET_DATASET'                             */  \
    mdfull_lp_get_dataset                                                   \
}

/* --------------------------------------------------------------------------
 *  Bus Controller Link Layer Service Descriptor for Message Data (MD)
 *  (MUE Link Layer 'MDFULL')
 * --------------------------------------------------------------------------
 */
#ifdef TCN_MD
#define BLS_DESC_MD_MDFL /* (of type 'BLS_DESC_MD')                     */  \
{                                                                           \
    /* ------------------------------------------------------------------   \
     *  LMBI procedures                                                     \
     * ------------------------------------------------------------------   \
     */                                                                     \
    /* a procedure of type 'LM_INIT'                                    */  \
    mdfull_lm_init,                                                         \
    /* a procedure of type 'LM_GET_DEV_ADDRESS'                         */  \
    mdfull_lm_get_dev_address,                                              \
    /* a procedure of type 'LM_GET_STATUS'                              */  \
    mdfull_lm_get_status,                                                   \
    /* a procedure of type 'LM_SEND_QUEUE_FLUSH'                        */  \
    mdfull_lm_send_queue_flush,                                             \
    /* a procedure of type 'LM_SEND_REQUEST'                            */  \
    mdfull_lm_send_request,                                                 \
    /* a procedure of type 'LM_RECEIVE_POLL'                            */  \
    mdfull_lm_receive_poll,                                                 \
                                                                            \
    /* ------------------------------------------------------------------   \
     *  subscribed procedures to the LMBI                                   \
     * ------------------------------------------------------------------   \
     */                                                                     \
    /* a procedure of type 'LM_RECEIVE_INDICATE'                        */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_GET_PACK'                                */  \
    NULL,                                                                   \
    /* identifies the packet pool used by the link layer                */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_SEND_CONFIRM'                            */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_STATUS_INDICATE'                         */  \
    NULL                                                                    \
}
#else
#define BLS_DESC_MD_MDFL /* (of type 'BLS_DESC_MD')                     */  \
{                                                                           \
    /* ------------------------------------------------------------------   \
     *  LMBI procedures                                                     \
     * ------------------------------------------------------------------   \
     */                                                                     \
    /* a procedure of type 'LM_INIT'                                    */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_GET_DEV_ADDRESS'                         */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_GET_STATUS'                              */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_SEND_QUEUE_FLUSH'                        */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_SEND_REQUEST'                            */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_RECEIVE_POLL'                            */  \
    NULL,                                                                   \
                                                                            \
    /* ------------------------------------------------------------------   \
     *  subscribed procedures to the LMBI                                   \
     * ------------------------------------------------------------------   \
     */                                                                     \
    /* a procedure of type 'LM_RECEIVE_INDICATE'                        */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_GET_PACK'                                */  \
    NULL,                                                                   \
    /* identifies the packet pool used by the link layer                */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_SEND_CONFIRM'                            */  \
    NULL,                                                                   \
    /* a procedure of type 'LM_STATUS_INDICATE'                         */  \
    NULL                                                                    \
}
#endif /* #ifdef TCN_MD */

/* --------------------------------------------------------------------------
 *  Bus Controller Link Layer Descriptor for MUE Link Layer 'MDFULL'
 * --------------------------------------------------------------------------
 */
BLS_DESC bls_desc_0 =
{
  /* ------------------------------------------------------------------
   *  bus controller description
   * ------------------------------------------------------------------
   */
  /* pointer to bus controller specific values                        */
  &bc_mdfl,

  /* ------------------------------------------------------------------
   *  link description
   * ------------------------------------------------------------------
   */
  /* type of the link (any SV_LINK_TYPE)                              */
  SV_LINK_TYPE_MVB,
  /* name of the link                                                 */
  /* STRING32 (should be null terminated)                             */
  /* <-- 10 --><-- 20 --><-- 30 -->32                                 */
  /* 12345678901234567890123456789012                                 */
  { "Duagon D013-MDFULL (PAR)" },

  /* ------------------------------------------------------------------
   *  service descriptors
   * ------------------------------------------------------------------
   */
  BLS_DESC_SV_MDFL,
  BLS_DESC_PD_MDFL,
  BLS_DESC_MD_MDFL
};

/* ==========================================================================
 *
 *  Public Variables
 *
 * ==========================================================================
 */

const unsigned char LinkName[] = "KingWay MVB Module (PAR)";

void bls_Init(void)
{
  /*****initial bc_mdfl structure********/
  bc_mdfl.acc_reg_rbr_thr = 0;
  bc_mdfl.acc_reg_lsr = 0;
  bc_mdfl.acc_reg_size = 0;
  bc_mdfl.acc_reg_timeout = 0;
  bc_mdfl.ls_ds_capability = TRUE;
  bc_mdfl.ls_ba_capability  = FALSE;
  bc_mdfl.ls_ba_list_entries = 8192;

  /*****initial bls_desc_0 structure********/
  bls_desc_0.p_bus_ctrl = &bc_mdfl;
  bls_desc_0.link_type = SV_LINK_TYPE_MVB;
  memcpy(bls_desc_0.link_name.character, LinkName, sizeof(LinkName));
  bls_desc_0.desc_sv.ls_init = mdfull_ls_init;
  bls_desc_0.desc_sv.ls_service_handler = mdfull_ls_service_handler;
  bls_desc_0.desc_pd.lp_init = mdfull_lp_init;
  bls_desc_0.desc_pd.lp_manage = mdfull_lp_manage;
  bls_desc_0.desc_pd.lp_put_dataset = mdfull_lp_put_dataset;
  bls_desc_0.desc_pd.lp_get_dataset = mdfull_lp_get_dataset;
#ifdef TCN_MD
  bls_desc_0.desc_md.lm_init = mdfull_lm_init;
  bls_desc_0.desc_md.lm_get_dev_address = mdfull_lm_get_dev_address;
  bls_desc_0.desc_md.lm_get_status = mdfull_lm_get_status;
  bls_desc_0.desc_md.lm_send_queue_flush = mdfull_lm_send_queue_flush;
  bls_desc_0.desc_md.lm_send_request = mdfull_lm_send_request;
  bls_desc_0.desc_md.lm_receive_poll = mdfull_lm_receive_poll;
  bls_desc_0.desc_md.lm_receive_indicate = (LM_RECEIVE_INDICATE)NULL;
  bls_desc_0.desc_md.lm_get_pack = (LM_GET_PACK)NULL;
  bls_desc_0.desc_md.lm_packet_pool = (void **)NULL;
  bls_desc_0.desc_md.lm_send_confirm = (LM_SEND_CONFIRM)NULL;
  bls_desc_0.desc_md.lm_status_indicate = (LM_STATUS_INDICATE)NULL;
#else
  bls_desc_0.desc_md.lm_init = (LM_INIT)0;
  bls_desc_0.desc_md.lm_get_dev_address = (LM_GET_DEV_ADDRESS)0;
  bls_desc_0.desc_md.lm_get_status = (LM_GET_STATUS)0;
  bls_desc_0.desc_md.lm_send_queue_flush = (LM_SEND_QUEUE_FLUSH)0;
  bls_desc_0.desc_md.lm_send_request = (LM_SEND_REQUEST)0;
  bls_desc_0.desc_md.lm_receive_poll = (LM_RECEIVE_POLL)0;
  bls_desc_0.desc_md.lm_receive_indicate = (LM_RECEIVE_INDICATE)0;
  bls_desc_0.desc_md.lm_get_pack = (LM_GET_PACK)0;
  bls_desc_0.desc_md.lm_packet_pool = (void **)NULL;
  bls_desc_0.desc_md.lm_send_confirm = (LM_SEND_CONFIRM)0;
  bls_desc_0.desc_md.lm_status_indicate = (LM_STATUS_INDICATE)0;
#endif

}


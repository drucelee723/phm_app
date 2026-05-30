/**
 * @file comm_error_code.h
 * @author liuguangyu@inovance.com
 * @brief error code header
 * @version 0.1
 * @date 2022-09-06
 * 
 */

#ifndef __COMM_ERR_CODE_H_
#define __COMM_ERR_CODE_H_

#ifdef __cplusplus
extern "C" {
#endif

#define MAKE_INFO(_base_, _num_)  ((unsigned int)((_base_) | (_num_)))

/* definition of error code */
#define KWT_OK                  (0)
#define KWT_ERR                 (-1)
#define KWT_ERR_CODE_BASE       (0x20000)                  /*system error*/

/* base error*/
#define KWT_ERR_CODE_EVENT	(KWT_ERR_CODE_BASE + 0x1000)    /*event error*/
#define KWT_ERR_CODE_GLOBAL	(KWT_ERR_CODE_BASE + 0x2000)    /*global error*/
#define KWT_ERR_CODE_INI	(KWT_ERR_CODE_BASE + 0x3000)    /*INI config error*/

/* system error list*/
#define KWT_SYS_NULL_PTR            MAKE_INFO(KWT_ERR_CODE_BASE, 0x2)
#define KWT_SYS_INVALID_PARM        MAKE_INFO(KWT_ERR_CODE_BASE, 0x3)
#define KWT_SYS_MALLOC_FAILED       MAKE_INFO(KWT_ERR_CODE_BASE, 0x4)
#define KWT_SYS_NOT_SUPPORTED       MAKE_INFO(KWT_ERR_CODE_BASE, 0x5)
#define KWT_SYS_NETWORK_ERROR       MAKE_INFO(KWT_ERR_CODE_BASE, 0x6)
#define KWT_SYS_RESRC_NOT_READY  	MAKE_INFO(KWT_ERR_CODE_BASE, 0x7)
#define KWT_SYS_FILE_NOT_FIND       MAKE_INFO(KWT_ERR_CODE_BASE, 0x8)
#define KWT_SYS_BIND_ERROR          MAKE_INFO(KWT_ERR_CODE_BASE, 0x9)
#define KWT_SYS_UNBIND_ERROR        MAKE_INFO(KWT_ERR_CODE_BASE, 0xa)
            
/* global error list */
#define KWT_INIT_MUTEX_ATTR_FAILED         MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x1)
#define KWT_SET_MUTEX_ATTR_FAILED          MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x2)
#define KWT_DESTROY_MUTEX_ATTR_FAILED      MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x3)
#define KWT_INIT_MUTEX_FAILED              MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x4)
#define KWT_MUTEX_LOCK_FAILED              MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x5)
#define KWT_MUTEX_TRYLOCK_FAILED           MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x6)
#define KWT_MUTEX_LOCK_BUSY                MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x7)
#define KWT_MUTEX_UNLOCK_FAILED            MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x8)
#define KWT_MUTEX_RELEASE_FAILED           MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x9)
#define KWT_CR_MUTEX_ERR                   MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0xa)
#define KWT_MEM_PARTITION_EMPTY            MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0xb)
#define KWT_MEM_PARTITION_FULL             MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0xc)
#define KWT_MEM_PARTITION_NOT_FOUND        MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0xd)
#define KWT_DONOT_FOUND_MODULE             MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0xe)
#define KWT_PARM_NULL_PTR                  MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0xf)
#define KWT_OPEN_FILE_ERR                  MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x10)
#define KWT_GET_INI_VALUE_ERR              MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x11)

/* common function error list */
#define KWT_COMM_ZBAR_NOT_FOUND            MAKE_INFO(KWT_ERR_CODE_GLOBAL, 0x20)

/*INI config error list*/
#define KWT_INI_LOAD_FILE_FULL          MAKE_INFO(KWT_ERR_CODE_INI, 0x1)
#define KWT_INI_GET_DIC_ATTR_FAILED     MAKE_INFO(KWT_ERR_CODE_INI, 0x2)
#define KWT_INI_GET_PARAM_FAILED        MAKE_INFO(KWT_ERR_CODE_INI, 0x3)
#define KWT_INI_SET_PARAM_FAILED        MAKE_INFO(KWT_ERR_CODE_INI, 0x4)
#define KWT_INI_OPEN_FILE_FAILED        MAKE_INFO(KWT_ERR_CODE_INI, 0x5)

/* EasyLogger error code */
typedef enum {
    EKWT_OK,
} EKWT_ERR_CODE;

#ifdef __cplusplus
}
#endif
#endif


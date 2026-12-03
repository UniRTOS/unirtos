/**  @file
  lpm.h

  @brief
  lpm common head file

*/

/*================================================================
  Copyright (c) 2020 Quectel Wireless Solution, Co., Ltd.  All Rights Reserved.
  Quectel Wireless Solution Proprietary and Confidential.
=================================================================*/
/*=================================================================

                        EDIT HISTORY FOR MODULE

This section contains comments describing changes made to the module.
Notice that changes are listed in reverse chronological order.

WHEN              WHO         WHAT, WHERE, WHY
------------     -------     -------------------------------------------------------------------------------
2026.03.19       haldon       create file
=================================================================*/
/**
 *          Each platform should copy this file independently. Modification of this header file is prohibited.
 *          Each platform should copy this file independently. Modification of this header file is prohibited.
 *          Each platform should copy this file independently. Modification of this header file is prohibited.
 */
#ifndef _SYSTEM_PUBLIC_LPM_H
#define _SYSTEM_PUBLIC_LPM_H

#include "qosa_def.h"
#include "qosa_sys.h"
#include "qosa_log.h"


// Maximum number of voters allowed (64)
#define QOSA_SLEEP_APPLY_VOTE_MAX_CNT 64
// Maximum name length
#define QOSA_LPM_NAME_CNT             7



/** RRC quickly releases legacy versions to support macros. */
#ifdef CONFIG_QOSA_LPM_RFR_LEGACY_FUNC
#define QOSA_LPM_RFR_LEGACY_SUPPORT 1
#else
#define QOSA_LPM_RFR_LEGACY_SUPPORT 0
#endif
// task priority
#define QOSA_LPM_TASK_PRIO          QOSA_PRIORITY_NORMAL
// net data check period
#define QOSA_LPM_RFR_CHECK_TIME     1000
// Calculate the number of milliseconds corresponding to the tick count
#define GET_TICKS_MS(x)             ((x) * (1000 / CONFIG_QOSA_SYS_TICK_PER_SECOND))

#define LPM_BECOME_EVENT(e)     (1U << e)


typedef struct {
    unsigned char bits[QOSA_SLEEP_APPLY_VOTE_MAX_CNT/8];  // Byte array stores bitmap
} qosa_volt_set_t;

/**
 * @enum qosa_lpm_rfr_t
 * @brief LPM RRC Fast Release Function Contex
 *
 */
typedef struct
{
    qosa_handle   handle_id;       /*!< The RFR application, as an LPM sub-application, uses voting rights to control whether entry into sleep mode is permitted.*/
    qosa_uint32_t idle_start_tick; /*!< Last idle start time, unit ms*/
} qosa_lpm_rfr_t;

/**
 * @enum qosa_lpm_event_cmd_e
 * @brief LPM Message type
 */
typedef enum
{
    QOSA_LPM_EVENT_MIN = 0,
    QOSA_LPM_EVENT_STATE_CHECK_CMD,     /*!< Generic state check command, mainly used to trigger the LPM thread to perform a full state check */
    QOSA_LPM_EVENT_APP_VOTE_UPDATE_CMD, /*!< APP vote information update */
    QOSA_LPM_EVENT_CONFIG_UPDATE_CMD,   /*!< LPM configuration change, e.g., QSCLK configuration change */
    QOSA_LPM_EVENT_WAIT_TIMEOUT_CMD,    /*!< LPM wait sleep timer, the actual place where sleep is entered */

    //ToDo Add other events, such as reserved SMS, Volte

    QOSA_LPM_MSG_MAX                  /*!< Cannot exceed the maximum bit count of the event group (some OS use 0~31, others use 0~30) */
} qosa_lpm_event_cmd_e;

/**
 * @enum qosa_lpm_source_e
 * @brief LPM System-level Voting Sources (L2 Voting Sources)
 * @note  Corresponds to the bit index of sys_vote_mask, used for resources that affect sleep if their state is not changed
 */
typedef enum
{
    QOSA_LPM_SRC_APP_GROUP = 0, /*!< APP voting group aggregation (L1 Aggregation) */
    QOSA_LPM_SRC_USB = 1,       /*!< USB status */
    QOSA_LPM_SRC_DTR = 2,       /*!< DTR status */
    QOSA_LPM_SRC_GPIO = 3,      /*!< GPIO example */
    QOSA_LPM_SRC_UART = 4,      /*!< UART data */
    QOSA_LPM_SRC_MAX
} qosa_lpm_source_e;


/**
 * @enum qosa_lpm_cfg_t
 * @brief LPM hibernation NV data
 * 
 */
typedef struct
{
    qosa_lpm_mode_e lpm_mode;   /*!< sleep mode */
    qosa_uint32_t   delay_time; /*!< Delay sleep time ms */
} qosa_lpm_cfg_t;


typedef enum
{
    QUEC_SLEEP_DEBUG_DISABLE = 0,  // By default, no sleep logs are output
    QUEC_SLEEP_DEBUG_UART = 1,     // Output sleep logs to module DEBUG port
    QUEC_SLEEP_DEBUG_TIMING = 2,   // Enable sleep log debug printing, and periodically print sleep/wake logs to DEBUG port
}QUEC_SLEEP_DEBUG_MODE_E;


/**
 * @enum qosa_lpm_uart_event_e
 * @brief LPM UART events
 */
typedef enum
{
    QOSA_LPM_UART_EVENT_TX = 0, /*!< UART TX event */
    QOSA_LPM_UART_EVENT_RX = 1, /*!< UART RX event */
} qosa_lpm_uart_event_e;

/**
 * @enum qosa_lpm_state_e
 * @brief LPM sleep state
 */
typedef enum
{
    QOSA_LPM_STATE_ENABLE = 0,  /*!< Sleep allowed */
    QOSA_LPM_STATE_DISABLE = 1, /*!< Sleep not allowed */
} qosa_lpm_state_e;
/**
 * @struct qosa_lpm_msg_t
 * @brief LPM message
 */
typedef struct
{
    qosa_lpm_event_cmd_e msgid;  /*! Message identifier */
    qosa_int32_t        param1; /*! Parameter 1 */
    void                *argv;   /*! Message content or parameter */
} qosa_lpm_msg_t;

/**
 * @struct qosa_lpm_vote_t
 * @brief LPM voter information
 */
typedef struct
{
    void        *handle_id;                   /*!< Records the handle corresponding to the app */
    qosa_int32_t num_id;                      /*!< Current position of the handle */
    char         name[QOSA_LPM_NAME_CNT + 1]; /*!< Records the vote name */
} qosa_lpm_vote_t;

/**
 * @struct qosa_lpm_mag_t
 * @brief LPM voting information summary
 */
typedef struct
{
    qosa_lpm_vote_t *vote_info[QOSA_SLEEP_APPLY_VOTE_MAX_CNT]; /*! Voter information */
    qosa_uint8_t     vote_cnt;                                 /*! Total number of created voters */
    qosa_volt_set_t  voting_statistics;                        /*! Vote counting pool, each bit indicates whether a voter voted yes or no */
    qosa_bool_t      state;                                    /*! Final sleep/wake state based on vote pool: sleep allowed/not allowed. Sleep is allowed when all bits in the pool are 0, otherwise sleep is not allowed */
} qosa_lpm_mag_t;

/**
 * @struct qosa_lpm_flag_t
 * @brief LPM sleep configuration
 */
typedef struct
{
    qosa_lpm_config_t       config;           /*! Configuration information */
    qosa_uint8_t            votehdl;          /*! APP total voting handle */
    qosa_timer_t            wait_timerRef;    /*! Timer for waiting to enter sleep */
    qosa_uint32_t           allow_sleep;      /*! Conditions satisfied for entering sleep */
    volatile qosa_uint32_t  sys_vote_mask;    /*!< System-level voting mask (0=sleep allowed, !0=forbidden), compiler optimization not allowed */
    volatile qosa_bool_t    has_enter_sleep;  /*!< Whether currently in sleep state, QOSA_TRUE=already asleep */
} qosa_lpm_flag_t;

qosa_lpm_mag_t *qosa_lpm_get_vote(void);

qosa_lpm_flag_t *qosa_lpm_get_flag(void);

int qosa_lpm_cfg_nv_read(qosa_lpm_cfg_t *lpm_cfg);

int qosa_lpm_cfg_nv_write(qosa_lpm_cfg_t *lpm_cfg);

int qosa_lpm_send_notify(qosa_lpm_event_cmd_e msg_id, qosa_int32_t param1, void *argv);

/**
 * @brief LPM functional power-on initialization, main entry point for LPM module
 */
void qosa_lpm_manage_init(void);


/**
 * @brief USB voting function
 * @details The voting function votes yes/no through the usb_status variable. If a no vote is cast, the system cannot enter sleep.
 * 
 * @param usb_status USB vote type, yes vote (QOSA_TRUE) / no vote (QOSA_FALSE)
 * 
 * 
 * Context: (task/interrupt) (determined by platform)
 */
void qosa_lpm_usb_check(qosa_bool_t usb_status);

/**
 * @brief Wake pin voting function
 * @details Wakeup pin trigger function, does not vote, only reports events
 * 
 * @param wakeup_pin_num Wakeup pin number
 * 
 * Context: (task/interrupt) (determined by platform)
 */
void qosa_lpm_pin_check(qosa_uint8_t wakeup_pin_num);

/**
 * @brief DTR voting function
 * @details DTR trigger function, does not vote directly. First obtains DTR level through qosa_lpm_plat_get_dtr_level, then votes based on DTR level
 * 
 * Context: (task/interrupt) (determined by platform)
 */
void qosa_lpm_dtr_check(void);

/**
 * @brief UART data voting function
 * @details UART data trigger function, first casts a UART no vote to wake the system, then sets a timer based on ATS24 parameter, then votes yes again
 * 
 * @param uart_event Used to distinguish UART TX/RX events
 * 
 * Context: (task/interrupt) (determined by platform)
 */
void qosa_lpm_uart_check(qosa_lpm_uart_event_e uart_event);

/**
 * @brief Passive wakeup reason setting function
 * @details This function does not participate in voting, does not send events, only sets the reason.
 * 
 * @param qosa_lpm_wakeup_reason_e reason Wakeup reason
 * 
 * Context: (task/interrupt) (determined by platform)
 */
void qosa_lpm_passive_check(qosa_lpm_wakeup_reason_e reason);

/**
 * @brief Unlock reason setting function, reason setting will be locked and cannot be set
 * @details This function does not participate in voting, does not send events, only sets the reason.
 *          It is best to call this in the platform's sleep entry callback, otherwise the reason may be inaccurate
 * 
 * Context: (task/interrupt) (determined by platform)
 */
void qosa_lpm_unlock_wakeup_reason(void);

/**
 * @brief On the platform side, the psm network support status is set to control the sleep depth in the psm mode.
 */
void qosa_lpm_plat_set_psm_nw_support(qosa_bool_t supported);

#endif /* _SYSTEM_PUBLIC_LPM_H */

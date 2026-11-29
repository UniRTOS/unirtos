/*****************************************************************//**
* @file qosa_system_nvm_cfg.h
* @brief
* @author larson.li@quectel.com
* @date 2024-09-03
*
* @copyright Copyright (c) 2023 Quectel Wireless Solution, Co., Ltd.
* All Rights Reserved. Quectel Wireless Solution Proprietary and Confidential.
*
* @par EDIT HISTORY FOR MODULE
* <table>
* <tr><th>Date <th>Version <th>Author <th>Description"
* <tr><td>2024-09-03 <td>1.0 <td>Larson.Li <td> Init
* </table>
**********************************************************************/
#ifndef __QOSA_SYSTEM_NVM_CFG_H__
#define __QOSA_SYSTEM_NVM_CFG_H__

#include "qosa_def.h"
#include "qosa_sys.h"

#include "qosa_nvitem.h"

// clang-format off

// QUEC_CONFIG_DIR_ROOT is the directory for internal file
// under QUEC_CONFIG_DIR_ROOT, you should only use quec_vfs_sfile_xxxxx interface to do file access.
#define QOSA_CONFIG_DIR_ROOT                       "/config/"
#define QOSA_CONFIG_DIR_ROOT_LEN                   7

//json nv file
#define QOSA_SYSTEM_CONFIG_JSON_FILE               "system_cfg.json"

//json config root node
#define QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME        QOSA_SYSTEM_CONFIG_JSON_FILE"/quec_config"

// PDP profile config
#define QOSA_SYSTEM_PDP_PROFILE_CFG                QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/pdp_profile"

// PDP profile defined config
#define QOSA_SYSTEM_PDP_PROFILE_DEFINED_CFG        QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/pdp_profile_defined"

// QPPP config
#define QOSA_SYSTEM_PPP_CFG                        QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/qppp"

// usbnet config
#define QOSA_SYSTEM_MS_USBNET_CFG                  QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/ms_usbnet"

// AT&W config
#define QOSA_SYSTEM_AT_GLOBAL_CFG                  QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/global_at_cfg"
//
#define QOSA_SYSTEM_AT_UART_CFG                    QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/uart_cfg"

// RTC config
#define QOSA_SYSTEM_RTC_CFG                        QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/rtc_cfg"

// LPM config
#define QOSA_SYSTEM_LPM_CFG                        QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/lpm_cfg"

// LED config
#define QOSA_SYSTEM_LED_CFG                        QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/led"

// AUDIO config
#define QOSA_SYSTEM_AUDIO_CFG                        QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/audio"

//AUTOAPN config
#define QOSA_SYSTEM_AUTOAPN_CFG                     QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/autoapn_cfg"

// LED config file path, used to store led rules in binary format
#define QOSA_LED_CONFIG_FILE_PATH                  QOSA_CONFIG_DIR_ROOT"/led_config.bin"

// LOG config
//#define QOSA_SYSTEM_LOG_CFG                        QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/log_cfg"
#ifdef QL_FIREWALL_SUPPORT
#define QOSA_FIREWALL_CONFIG_NAME         QOSA_SYSTEM_CFG_JSON_ROOT_NODE_NAME"/firewall_cfg"
#endif /* QL_FIREWALL_SUPPORT */
// clang-format on

#endif /* __QOSA_SYSTEM_NVM_CFG_H__ */

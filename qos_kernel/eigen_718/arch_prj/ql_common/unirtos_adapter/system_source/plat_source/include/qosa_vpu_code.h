/*****************************************************************/ /**
* @file qosa_vpu_code.h
* @brief VPU相关接口定义
* @author
* @date 2025-10-02
*
* @copyright Copyright (c) 2023 Quectel Wireless Solution, Co., Ltd.
* All Rights Reserved. Quectel Wireless Solution Proprietary and Confidential.
*
* @par EDIT HISTORY FOR MODULE
* <table>
* <tr><th>Date <th>Version <th>Author <th>Description
* <tr><td>2026-04-17 <td>1.0 <td>Initial <td> Init
* </table>
**********************************************************************/

#ifndef __QOSA_VPU_CODE_H__
#define __QOSA_VPU_CODE_H__

#include "qosa_def.h"
#include "mp3DecCommon.h"
/**
 * @brief MP3 VPU initialization
 *
 * @param void
 *
 */
void qosa_mp3dec_vpu_init(void);

/**
 * @brief The main function for decoding and transporting MP3 files should be used to 
 *                           replace the `synth_full` function in the original mad library.
 *
 * @param synth,frame,nch,ns:The parameters are directly the same as those of the synth_full function in the mad library.
 *
 */
void qosa_mp3_synth_full_vpu(struct mad_synth *synth, struct mad_frame const *frame, unsigned int nch, unsigned int ns);
#endif


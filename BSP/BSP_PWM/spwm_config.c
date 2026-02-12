/*
 * Copyright (c) 2022, IMMORTA Inc.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * - Redistributions of source code must retain the above copyright notice, this list
 *   of conditions and the following disclaimer.
 *
 * - Redistributions in binary form must reproduce the above copyright notice, this
 *   list of conditions and the following disclaimer in the documentation and/or
 *   other materials provided with the distribution.
 *
 * - Neither the name of IMMORTA Inc. nor the names of its
 *   contributors may be used to endorse or promote products derived from this
 *   software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*!
 * @file spwm_config.c
 * @brief This file defines spwm configure
 */

/*******Includes***************************************************************/
#include "spwm_config.h"

/*******Definitions************************************************************/

/*******Variables**************************************************************/
/*! @brief SPWM independent output channel config structure */
static spwm_independent_ch_config_t g_independentChConfig = {
    .channel = SPWM_CH_0,                           /*!< Independent channel number */
    .chValue = 200-1U,                                /*!< Channel match value ÉèÖÃÕ¼¿Õ±È CPU_Button_B  */
    .levelMode = SPWM_OUTPUT_HIGH_TRUE,             /*!< Output mode */
    .polarity = SPWM_OUTPUT_POLARITY_ACTIVE_HIGH,   /*!< Polarity of the channel output */
    .initLevel = SPWM_LOW_LEVEL,                    /*!< Channel init output level */
    .matchTriggerEn = false,                        /*!< Enable/Disable channel match trigger */
    .eventRatio = SPWM_CH_EVENT_RATIO_1,            /*!< Event prescaler */
    .chIntEn = true,                                /*!< Enable/Disable channel interrupt */
};

/*! @brief SPWM independent output config structure */
spwm_independent_output_config_t g_independentConfig = {
    .counterConfig = {
        .clkPsc = 39U,                      /*!< Clock prescaler */
        .cntEn = true,                      /*!< Enable/Disable counter */
        .initValue = 0U,                    /*!< Initial counter value */
        .modValue = 10000-1U,                   /*!< Maximum counter value */
        .overflowIntEn = true,              /*!< Enable/Disable CNTOF interrupt */
        .underflowIntEn = false,            /*!< Enable/Disable CNTUF interrupt */
        .cntOverflowFreq = 0U,              /*!< CNTOF frequency */
    },
    .countMode = SPWM_UP_COUNT,             /*!< Counting mode */
    .channelNum = 1U,                       /*!< Number of output independent channels (0~7) */
    .independentChConfig = &g_independentChConfig,    /*!< Configuration for output independent channels */
    .initOutputEn = true,                   /*!< Enable/Disable initial channel output */
    .minTriggerEn = false,                  /*!< Enable/Disable min trigger */
    .maxTriggerEn = false,                  /*!< Enable/Disable max trigger */
    .triggerRatio = SPWM_TRIGGER_RATIO_1,   /*!< External trigger ratio */
    .intEn = true,                          /*!< Enable/Disable NVIC */
#if (CONFIG_SPWM_UNIFIED_IRQ_FEATURE == 1U)
    .callBack = NULL,                               /*!< Interrupt callback pointer */
#else
    .channelCallBack = NULL,                        /*!< Channel interrupt callback pointer */
    .overflowCallBack = NULL,                       /*!< Overflow interrupt callback pointer */
#endif
};

/*******Prototypes*************************************************************/

/*******Private Functions******************************************************/

/*******Code*******************************************************************/

/*******EOF********************************************************************/

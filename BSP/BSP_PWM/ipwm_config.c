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
 * @file ipwm_config.c
 * @brief This file defines ipwm configure
 */

/*******Includes***************************************************************/
#include "ipwm_config.h"

/*******Definitions************************************************************/

/*******Variables**************************************************************/
/*! @brief IPWM combine output channel config structure */
static ipwm_combine_ch_config_t g_channelConfig[2] = {
    {
        .channel = IPWM_CH_0,                           /*!< combine channel number */
        .counterConfig = {
            .localClkPsc = 7U,                          /*!< Local clock prescaler  工作时钟 */
            .cntEn = true,                              /*!< Enable/Disable counter */
            .initValue = 0U,                            /*!< Initial counter value */
            .modValue = 10000-1U,                           /*!< Maximum counter value */
            .overflowIntEn = false,                     /*!< Enable/Disable CNTOF interrupt */
            .underflowIntEn = false,                    /*!< Enable/Disable CNTUF interrupt */
            .cntOverflowFreq = 0U,                      /*!< CNTOF frequency */
        },
        .mode = IPWM_COMBINE_OUTPUT_CONTINOUS_MODE,     /*!< Channel work mode */
        .countMode = IPWM_UP_COUNT,                     /*!< Counting mode */
        .cva = 8667-1U,                                    /*!< Channel match value a 设置占空比 CPU_LED_B 水晶球头灯 */
        .cvb = 10000-1U,                                    /*!< Channel match value b */
        .minTriggerEn = false,                          /*!< Enable/Disable min trigger */
        .maxTriggerEn = false,                          /*!< Enable/Disable max trigger */
        .eventaLevelMode = IPWM_OUTPUT_HIGH_TRUE,       /*!< Event a Output mode */
        .cvaMatchDir = IPWM_MATCH_DIR_UP,               /*!< CVa match dir */
        .cvbMatchDir = IPWM_MATCH_DIR_UP,               /*!< CVb match dir */
        .chPolarity = IPWM_OUTPUT_POLARITY_ACTIVE_HIGH, /*!< Channel active polarity */
        .initOutputEn = true,                           /*!< Enable/Disable Initial Output */
        .initLevel = IPWM_LOW_LEVEL,                    /*!< Channel init output level */
        .cvaMatchTriggerEn = false,                     /*!< Enable/Disable CVa match trigger */
        .cvbMatchTriggerEn = false,                     /*!< Enable/Disable CVb match trigger */
        .eventaIntEn = true,                            /*!< Enable/Disable channel event a interrupt */
        .eventaFreq = IPWM_CH_EVENT_RATIO_1,            /*!< CHFa Interrupt ratio */
        .eventbIntEn = true,                            /*!< Enable/Disable channel event b interrupt */
        .eventbFreq = IPWM_CH_EVENT_RATIO_1,            /*!< CHFb Interrupt ratio */
    },
{
        .channel = IPWM_CH_2,                           /*!< combine channel number */
        .counterConfig = {
            .localClkPsc = 7U,                          /*!< Local clock prescaler  工作时钟 */
            .cntEn = true,                              /*!< Enable/Disable counter */
            .initValue = 0U,                            /*!< Initial counter value */
            .modValue = 10000-1U,                       /*!< Maximum counter value */
            .overflowIntEn = false,                     /*!< Enable/Disable CNTOF interrupt */
            .underflowIntEn = false,                    /*!< Enable/Disable CNTUF interrupt */
            .cntOverflowFreq = 0U,                      /*!< CNTOF frequency */
        },
        .mode = IPWM_COMBINE_OUTPUT_CONTINOUS_MODE,     /*!< Channel work mode */
        .countMode = IPWM_UP_COUNT,                     /*!< Counting mode */
        .cva = 2667-1U,                                 /*!< Channel match value a 设置占空比 CPU_LED_I 档位指示灯 */
        .cvb = 10000-1U,                                /*!< Channel match value b */
        .minTriggerEn = false,                          /*!< Enable/Disable min trigger */
        .maxTriggerEn = false,                          /*!< Enable/Disable max trigger */
        .eventaLevelMode = IPWM_OUTPUT_HIGH_TRUE,       /*!< Event a Output mode */
        .cvaMatchDir = IPWM_MATCH_DIR_UP,               /*!< CVa match dir */
        .cvbMatchDir = IPWM_MATCH_DIR_UP,               /*!< CVb match dir */
        .chPolarity = IPWM_OUTPUT_POLARITY_ACTIVE_HIGH, /*!< Channel active polarity */
        .initOutputEn = true,                           /*!< Enable/Disable Initial Output */
        .initLevel = IPWM_LOW_LEVEL,                    /*!< Channel init output level */
        .cvaMatchTriggerEn = false,                     /*!< Enable/Disable CVa match trigger */
        .cvbMatchTriggerEn = false,                     /*!< Enable/Disable CVb match trigger */
        .eventaIntEn = true,                            /*!< Enable/Disable channel event a interrupt */
        .eventaFreq = IPWM_CH_EVENT_RATIO_1,            /*!< CHFa Interrupt ratio */
        .eventbIntEn = true,                            /*!< Enable/Disable channel event b interrupt */
        .eventbFreq = IPWM_CH_EVENT_RATIO_1,            /*!< CHFb Interrupt ratio */
    }      
};

/*! @brief IPWM combine output config structure */
ipwm_combine_output_config_t g_combineConfig = {
    .channelNum = 2U,                               /*!< Number of channels (0~3) */
    .globalPscVal = 4U,                             /*!< Global clk psc value */
    .globalPscEn = true,                            /*!< Global clk psc enable */
    .combineChConfig = g_channelConfig,             /*!< Configuration for combine channels */
    .triggerRatio = IPWM_TRIGGER_RATIO_1,           /*!< External trigger ratio */
    .intEn = true,                                  /*!< Enable/Disable NVIC irq */
#if (CONFIG_IPWM_UNIFIED_IRQ_FEATURE == 1U)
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

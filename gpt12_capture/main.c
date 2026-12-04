/*
 ***********************************************************************************************************************
 *
 * Copyright (c) Infineon Technologies AG
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,are permitted provided that the
 * following conditions are met:
 *
 *   Redistributions of source code must retain the above copyright notice, this list of conditions and the  following
 *   disclaimer.
 *
 *   Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the
 *   following disclaimer in the documentation and/or other materials provided with the distribution.
 *
 *   Neither the name of the copyright holders nor the names of its contributors may be used to endorse or promote
 *   products derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
 * INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE  FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY,OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT  OF THE
 * USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 **********************************************************************************************************************/

/*******************************************************************************
**                                  Abstract                                  **
********************************************************************************
** GPT12 in capture mode                                                      **
********************************************************************************
** Timer6 toggles PB4 with a frequency of 152Hz.                              **
** The core timer 3 of GPT12 is set up as a timer and it counts for every     **
** overflow (gpt12_timer3_handler).                                           **
** The auxiliary timer T2 of GPT12 is configured to capture on both edges     **
** of PB1 (gpt12_timer2_handler).                                             **
** Use a jumper wire to connect PB1 with PB4 so that the timer T2 of GPT12    **
** can count between rising-falling edges.                                    **
** The variable final_counts holds the captured value in ticks.               **
*******************************************************************************/

/*******************************************************************************
**                                  Includes                                  **
*******************************************************************************/
#include "ifx_pdl.h"
#include "ifxcfg.h"

/*******************************************************************************
**                         Private Macro Declarations                         **
*******************************************************************************/


/*******************************************************************************
**                        Private Constant Definitions                        **
*******************************************************************************/

/*******************************************************************************
**                          Private Type Declarations                         **
*******************************************************************************/

/*******************************************************************************
**                        Private Variable Definitions                        **
*******************************************************************************/

/*******************************************************************************
**                        Private Function Declarations                       **
*******************************************************************************/

/*******************************************************************************
**                         Global Function Definitions                        **
*******************************************************************************/

static uint32_t capPer, capDC;
static uint16_t bDC_Per;
static uint16_t duty;
static uint16_t temp;
static uint16_t pwmcnt;
static uint32_t pwmperiod;


/** \brief Entry to main
 */
int main(void)
{
    /* This function will enter permanent safe state until reset.
       BDRV and LIN are disabled. Not for productive use. */
    ifx_wdt_dis(PMU);

    init_ifxcfg_all();
	  LINTRX->CTRL.bit.MODE =0x03;
		bDC_Per=0;
		pwmcnt=0;
	  GPT12->PISEL.bit.IST3IN = 0x02;//INC

    /*Eneble GPT12 Node pointers */
    NVIC_EnableIRQ(GPT12_INP0_IRQn);

    /* start the timer*/
    ifx_gpt12_timer_start(GPT12, IFX_GPT12_TIMER_T5);

    for (;;)
    {
			duty=(capPer)*1000/(capPer+capDC);
			pwmperiod=(capPer+capDC)/10;//us
    }
}


void gpt12_timer5_handler(void)
{
	pwmcnt++;
}


void gpt12_caprel_handler(void)
{
	
    /* Increment the overflow flag to track the number of overflows */
	temp = ifx_gpt12_timer_val_get(GPT12,IFX_GPT12_TIMER_CAPREL);
	switch(bDC_Per)
	{
		case 0:	
			{
				 if(LINTRX->STSLV.bit.BUSSTS==0)
				 {
					  //ifx_gpt12_timer_start(GPT12,IFX_GPT12_TIMER_T2);
					 //GPT12->T5CON.bit.T5R=1;
					 bDC_Per++;
					 pwmcnt=0;
				 }
			}
			break;
		case 1:
		{
			if(LINTRX->STSLV.bit.BUSSTS==1)
			{
			 	//capDC = ifx_gpt12_timer_val_get(GPT12,IFX_GPT12_TIMER_T2);
				capDC =temp+pwmcnt*65535;
				bDC_Per++;
			}
		}
			break;
		case 2:
		{			
			if(LINTRX->STSLV.bit.BUSSTS==0)
			{
				capPer = temp+pwmcnt*65535;
				bDC_Per++;
			}
		}
			break;
		case 3:
		{			
			if(LINTRX->STSLV.bit.BUSSTS==0)
			{
						//ifx_gpt12_timer_stop(GPT12,IFX_GPT12_TIMER_T2);
				//GPT12->T5CON.bit.T5R=0;
				//ifx_gpt12_timer_val_set(GPT12,IFX_GPT12_TIMER_T5,0);
				bDC_Per=0;
			}
		}
			break;
		default: break;
	}
}


#ifndef _CLK_H_    /* Guard against multiple inclusion */
#define _CLK_H_


/* ************************************************************************** */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */
/* This section lists the other files that are included in this file.
 */

/* TODO:  Include other files here if needed. */


/* Provide C++ Compatibility */
#ifdef __cplusplus
extern "C" {
#endif
    
#define _CLK_I2S_ON()                   {   REFO1CONbits.ON = 1; }
#define _CLK_I2S_OFF()                  {   REFO1CONbits.ON = 0; }


// PP - This bit is really important.
// PP - REFO1CON sets up the oscillator for REFCON01 - this needs to be the 22/24MHz
// PP - in my application this needs ALWAYS to be the MASTER CLOCK
// PP - the original code divided down the MCLK, which is not "bad" but if you are using this master clock for
// PP - your DAC/ADC, then it can get really messy as these usually want the clock in a tight range
// PP - Changed this by removing the clock divider (div) from the REF01CON register, and moved this into the SPI1BRG
// PP - SPI1 has a baud Rate Generator divider, which we can program with DIV instead. This keeps MCLK constant
// PP - if you instead need the MCLK to be a constant multiple of the Bit Rate, then swap these back.
    
#define _CLK_I2S_Div_Set(div)           {   while (REFO1CONbits.ACTIVE != REFO1CONbits.ON);\
                                            REFO1CON = 0\
                                                    | (0x08 << _REFO1CON_ROSEL_POSITION)\
                                                    | _REFO1CON_OE_MASK\
                                                    ; \
                                            SPI1BRG = div;}
//                                                    | (div << _REFO1CON_RODIV_POSITION)\


int sysclk_value_get (int pfreq, int sfreq);

    /* Provide C++ Compatibility */
#ifdef __cplusplus
}
#endif

#endif /* _CLK_H_ */


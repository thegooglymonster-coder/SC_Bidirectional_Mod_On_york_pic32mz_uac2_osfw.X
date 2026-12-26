/* York PIC32MZ UAC2.0 Firmware                */
/* Author: Dortonyan (Aliaksei Fisko)     */
/* Author: eclipsevl (Vladislav Knyazkov) */
/* Author: hacking into this Phil Prosser - noting there was little to change at this level */
/* 2026-12-26 Commit V1.0 as it all seems pretty stable on PC and hardware*/


#include "system.h"
#include <stdio.h>


void main (void) 
{      
    // PP - sets sysFreqHz to the input crystal oscillator frequency - 12MHz
    // secondary oscillator = 0
    sysFrequHz = sysclk_value_get(PRIMARY_CRYSTAL_FREQUENCY_Hz, SECONDARY_CRYSTAL_FREQUENCY_Hz);
    
    __builtin_enable_interrupts();
    
    // PP: sets ISR shadow registers and turns off peripherals that we don't use.
    // PP: This is low level initialisation and quite hardware specific
    sys_init(sysFrequHz);

    /*  When enabling the USB PLL, add a three second
        delay before turning on the USB module  */

    // PP: sets up a timer to call the usb connect task at 100ms intervals
    tmr_Task_Delayed_mS_set(SYS_TASK_USB_CONNECT, 100);
    __builtin_enable_interrupts();

    // PP sets up programmable I/O and I/O pins.  
    // PP: Will need update to PIC32MZ card from current
    port_init();    
    
    // PP: initialises sample rate, limits and FIFO's
    // assumes 48k as initialisation default
    usb_PL_init();
    dma_init();
    // PP sets up SPI1 in audio mode with the necessary bunch of config settings, which kind of seem to come from the PIC32MZ header file
    i2s_init();
    
    // Set System Performance and Enable Global Interrupts
    //PP sets PLL and clock multipliers.  Also sets sysFrequHz to final value once PLL is all set up.
    sys_performance_set(eSYSCLK_SPEED_HIGH);
        
       
    
    // Main Loop
    // PP looks at the flags in systemTasks to see if anyting has been set.
    // PP These are set by the function USB_interrupt_handler or similar USB event handling functions.
    // PP if stuff to do, then go deal with it in usb_PL_tasks(), else wait.
    while (true)
    {
        if (_System_Task_Get() == 0)   // If no more system tasks
        {
            GO_TO_IDLE();              // go to idle mode with clocks enabled
        }
        else
        {
            usb_PL_tasks();
        }
    };
}


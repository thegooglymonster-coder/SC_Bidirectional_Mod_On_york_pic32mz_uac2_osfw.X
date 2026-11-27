// York code modified by PP
#include "../../app/system.h"
#include "port.h"

void port_oscillator_select (bool use44)
{
    OSCEN_FS44_SET_LOW();
    OSCEN_FS48_SET_LOW();
    (void)LATF;
    (void)LATD;

    // PP this is some brutal AI generated delay code. I could come back and clean it up.  
    // PP the intent is to ensure both oscillators are temporarily disabled during swap over of clock oscillators to avoid conflict
    /* Allow the disabled output to enter high impedance before enabling the other. */
    uint32_t ticks = ((uint32_t)sysFrequHz + 199999u) / 200000u + 1u;
    uint32_t started = _CP0_GET_COUNT();
    while ((uint32_t)(_CP0_GET_COUNT() - started) < ticks)
        ;

    if (use44) {
        OSCEN_FS44_SET_HIGH();
        OSCSEL_SET_HIGH();
    } else {
        OSCEN_FS48_SET_HIGH();
        OSCSEL_SET_LOW();
    }
}


/*
 port_init() - mcu port power up initialisation
 */
void port_init (void)
{ 
    // PP lets initialise these
    TRISB = 0xFFFFFFFF;
    TRISC = 0xFFFFFFFF;
    TRISD = 0xFFFFFFFF;
    TRISE = 0xFFFFFFFF;
    TRISF = 0xFFFFFFFF;
    OSCEN_FS44_SET_LOW();
    OSCEN_FS48_SET_LOW();
#ifdef DMA_INPUT_DIAGNOSTIC_RD4
    DMA_INPUT_DIAG_LOW();
#endif
    
    /*Configure ports direction. 1 - input, 0 - output*/
    //PP - TRISB Updated   
    TRISBCLR = 0
            | _BIT(2) | _BIT(3)             // FS[1:0] outputs to control ADC sampling frequency
            | _BIT(4) | _BIT(5) // LCD_RS and LCD_CS0
            | _BIT(8) | _BIT(9) | _BIT(10) | _BIT(11) | _BIT(12) | _BIT(13) | _BIT(14) | _BIT(15) // LCD bits 0-7 
            ;

    // PP - Define TRISC for this PCB
    //PP -  TRISCCLR = 0 | _BIT(13) | _BIT(14); // EEPROM_CS_L and EEPROM_HOLD_L
    TRISCCLR = 0 
            | _BIT(13) | _BIT(14) // EEPROM_CS_L and EEPROM_HOLD_L
            ;

    // PP TRISD updated
    TRISDCLR = 0
            | _BIT(0)            //DSDON (for compatibility))
            | _BIT(1) | _BIT(3)  // SPI_SCK1, SPI_REFCKO - I2S output pins
            | _BIT(4)            // MUTE
            | _BIT(5)            // LCD_RW
            | _BIT(9) | _BIT(10) | _BIT(11) // SPI SS1, SPI SDO1, CLK24576M_SEL
            ;

    // PP - TRISE for this implementation
    TRISECLR = 0            
            | _BIT(0)           // Micro driven 3.3V output for switches and similar
            ;

    // PP - TRISF for this implementation
    TRISFCLR = 0            
            | _BIT(0)           // REFCLKO_1 (for second I2S))
            | _BIT(1)           // OSCSEL
            | _BIT(5)           // CLK253792M_SEL
            ;

    // PP - TRISG for this implementation
    TRISGCLR = 0            
            | _BIT(6)           // SCK2 for I2S
            | _BIT(8)           // SPI_SDO2 for I2S
            | _BIT(9)           // SPI_SS2 for I2S
            ;

// PP - internal pulldowns
    CNPDBSET = 0
            | _BIT(6)| _BIT(7); // these are all spares
            ;
    CNPDCSET = 0;
    CNPDDSET = 0
            | _BIT(2)  // D2 is SDI1,
            ;
    CNPDESET = 0
            | _BIT(1)| _BIT(2) | _BIT(3) | _BIT(4)| _BIT(5) | _BIT(6)| _BIT(7) // Mode, Fn, PhaseA, PhaseB, 3xSpare
            ;
    CNPDFSET = 0
            | _BIT(3) | _BIT(4) // 1&3 Spare, REFCLKI pulldown if not used 
            ;
    CNPDGSET = 0
            | _BIT(7) // SDI2 if not used, 
            ;

    // PP I would expect to see ANSELZxCLR for all analogue inputs
    ANSELBCLR = _BIT(0) |_BIT(1) |_BIT(2) |_BIT(3) |_BIT(4) |_BIT(5) |_BIT(6) |_BIT(7) |_BIT(8) | 
                _BIT(9) |_BIT(10) |_BIT(11) |_BIT(12) |_BIT(13) |_BIT(14) |_BIT(15); // i.e turn off all Port B analogue
    ANSELECLR = _BIT(4) |_BIT(5) |_BIT(6) |_BIT(7) ; // i.e turn off all Port E analogue
    ANSELGCLR = _BIT(6) |_BIT(7) |_BIT(8) |_BIT(9) ; // i.e turn off all Port G analogue

    // PP - Remap pins - this takes patience but isn't that hard to do...
    SDI1R = 0x00; // sets SDI1 to be D2
    RPD3R = 0x0F; // REFCLKO1 out on D3
    RPD9R = 0x05; // SS1 (LRCLK1) out on D9
    RPD10R = 0x05; // SPDO1 on D10
    SDI2R = 0x01; // SDI2 is on G7
    RPG8R = 0x06; // SPI_SDO2 is on G8
    RPG9R = 0x06; // SPI2 SS2 (LRCLK) is on G9
    RPF0R = 0x0F; // REFCLKO1_1 is on F0
    REFCLKI1R = 0x02; // REFCLII1 is on F4; 

    // turn on leds
    LATBSET = _BIT(8);

    // PP: These are frequency select output pins for the ADC / DAC if I recall
    FS0_SET_LOW();
    FS1_SET_LOW();

    port_oscillator_select(false);
    
    // PP: will be using a four pin device connector so this doesn't exist 
    // PP - if this is messed up later come back and read more
    /*Configure ports Pull Up. 1 - pull enable*/
    CNPUFSET = _BIT(3); // USBID input Pull-Up
           
    
    
    
        //    do from here.....

    
    
    // PP: not planning to use DSD at all so these can go in the end.
    // I2S3 remappable outputs
//    RPB9R = 0x7;    // 0111 = SDO3
//    RPB15R = 0x7;   // 0111 = SS3
    
    // PP: not planning to use SPI4 at all so these can go in the end.
    // I2S4 remappable outputs
//    RPE3R = 0x8;    // 1000 = SS4
    
    // PP: Wasn't planning on having an external master and this as a slave... but maybe I should reconsider
    // External Interrupt input for I2S2 input channels syncronisation
    INT1R = 0x1;    // 0001 = RPG9 - SS2in
    INTCONbits.INT1EP = 0; // External Interrupt 1 Edge Polarity, 1 = Rising edge, 0 = Falling edge    
    IPC2SET = 0
            | (0x7 << _IPC2_INT1IP_POSITION)    // Set maximum priority level to correct start I2S input
            | (0x3 << _IPC2_INT1IS_POSITION)
            ;    
    IFS0bits.INT1IF = 0;
}

/*
 * EXT1_Interrupt()
*/
void __ISR(_EXTERNAL_1_VECTOR, ipl7SRS) EXT1_Interrupt(void)
{
    _I2S_Input_Transfer_Start();    // Turn ON I2S2 on Falling edge RLCK input
    _DMA_Input_Transfer_Start();
    IEC0CLR = _IEC0_INT1IE_MASK;    // Disable EXTI1 interrupts
    IFS0CLR = _IFS0_INT1IF_MASK;    // Clear interupt flag
}

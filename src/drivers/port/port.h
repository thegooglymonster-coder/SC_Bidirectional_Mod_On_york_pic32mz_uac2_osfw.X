#ifndef _PORT_H_    /* Guard against multiple inclusion */
#define _PORT_H_


/* Provide C++ Compatibility */
#ifdef __cplusplus
extern "C" {
#endif

    
// PP: This maps macros for each of the following defines to physical pins on the microcontroller.
// This is all in the one place (as far as I have found) and neatly abstracts this physical to functional mapping to this place.
// If we change the Micro, or want to add something, then this is where we need to come to do this.
// PP TODO....
// Our usage of pins is as follows, and we need to reconcile the definitions used for this USB interface:
//
//    Microcontroller targeted: PIC32MZ2048EF064H
// B0 - PGED1   - program
// B1 - PGEC1   - program
// B2 - FS0     - routed to (J4 pin 3)
// B3 - FS1     - routed to (J4 pin 7)
// B4 - LCD_RS  - used by LCD (P6 pin 4)
// B5 - LCD_CS0 - Used by LCD (P6 pin 6)
// B6 - spare   - not broken out
// B7 - spare   - not broken out
// B8 - LCD0    - Used by LCD (P6 pin 7)
// B9 - LCD1    - Used by LCD (P6 pin 8)
// B10 - LCD2    - Used by LCD (P6 pin 9)
// B11 - LCD3    - Used by LCD (P6 pin 10)
// B12 - LCD4    - Used by LCD (P6 pin 11)
// B13 - LCD5    - Used by LCD (P6 pin 12)
// B14 - LCD6    - Used by LCD (P6 pin 13)
// B16 - LCD7    - Used by LCD (P6 pin 14)
// C0-11 - not implemented
// C12 - CLKI   -   Crystal 12MHz clock input
// C13 - EEPROM_CS_L    - used if we have an EEPROM on the board (assumes 25AAXXX series standard SPR EEPROM)
// C14 - EEPROM_HOLD_L  - Used if we have an EEPROM on the board (assumes 25AAXXX series standard SPR EEPROM)
// C15 - CLK0   -   Crystal 12MHz clock output    
// D0 - DSDON (J2 pin 3)
// D1 - SPI_SCK1    - SPI 1 interface Serial Clock output (J2 pin 6)
// D2 - SPI_SDI1    - SPI 1 interface Serial data input   (J2 pin 2)
// D3 - SPI_REFCLKO1    - SPI 1 interface Serial Master Clock output  (J2 pin 5)  
// D4 - MUTE   - routed to (J2 pin 4) 
// D5 - LCD_RW    - Used by LCD (P6 pin 5)
// D6-8 - not implemented on 64 pin device
// D9 - SPI_SS1 - SPI 1 interface LRCLK (J2 pin 8)
// D10 - SPI_SDO1 - SPI 1 interface Serial data output (J2 pin 1))
// D11 - EN24_576MHz_Clock Select output  - used to enable 24.576MHz oscillator (net on PCB is 24.576MHz_Sel)
// D12-15 - not implemented on 64 pin device
// E0 - spare   - routed to J7 (J7 pin 1)
// E1 - spare   - routed to J7 (J7 pin 2)
// E2 - spare   - routed to J7 (J7 pin 3)
// E3 - spare   - routed to J7 (J7 pin 4)
// E4 - spare   - routed to J7 (J7 pin 5)
// E5 - spare   - routed to J7 (J7 pin 6)
// E6 - spare   - routed to J7 (J7 pin 7)
// E7 - PLUG_SET   - routed to J7 (J7 pin 8)
// F0 - REFCLOO_1 - SPI 2 MCLK (22/24MHz) clock output for I2S interface (J4 pin 5)
// F1 - OSCSEL   - routed to (J4 pin 4)
// F2 - not implemented on 64 pin device (J3 pin 7)
// F3 - spare - routed to J2
// F4 - REFCLKI1 - SPI (I2S) master clock input from crystal oscillators
// F5 - EN22_5729MHz_Clock Select output  - used to enable 22.5729MHz oscillator (net on PCB is 22.5729MHz_Sel)
// G6 - SPI_SCK2    - SPI 2 interface Serial Clock output (J4 pin 6)
// G7 - SPI_SDI2    - SPI 2 interface Serial data input (J4 pin 2)
// G8 - SPI_SDO2    - SPI 2 interface Serial data output (J4 pin 1)
// G9 - SPI_SS2     - SPI 2 interface LRCLK output (J4 pin 8)
    
// PP we need to look see where the I2S ports etc are set up as this is not here - add in reference to where you find these!

    
#define _BIT(bit_num)                   ((uint32_t)(0x01 << (bit_num)))
    
#define OSCSEL_SET_HIGH()               LATFSET = _BIT(1)          // set oscsel to high
#define OSCSEL_SET_LOW()                LATFCLR = _BIT(1)          // set oscsel to low
    
#define OSCEN_FS48_SET_LOW()            LATDCLR = _BIT(11)         // Clears TRIS input to 24MHz oscillator
#define OSCEN_FS44_SET_LOW()            LATFCLR = _BIT(5)          // Clears TRIS input to 22MHz oscillator
#define OSCEN_FS48_SET_HIGH()           LATDSET = _BIT(11)         // Sets TRIS input to 24MHz oscillator 
#define OSCEN_FS44_SET_HIGH()           LATFSET = _BIT(5)          // Sets TRIS input to 22MHz oscillator
    
// PP - on my implementation this is B2    
#define FS0_SET_HIGH()                  LATBSET = _BIT(2)          // Sets FS0
#define FS0_SET_LOW()                   LATBCLR = _BIT(2)          // Clears FS0
// PP - on my implementation this is B3    
#define FS1_SET_HIGH()                  LATBSET = _BIT(3)          // Sets FS1
#define FS1_SET_LOW()                   LATBCLR = _BIT(3)          // Clears FS1
    
    
//PP for set to work only
#define LED_ON()                        LATBSET = _BIT(8);          //this has the LED on it    
#define LED_OFF()                       LATBCLR = _BIT(8);          //this has the LED on it    
    

// PP - keeping this for legacy support to code for now, remap pins though
// Amanero IF
#define DSDON_SET_HIGH()                LATDSET = _BIT(0)
#define DSDON_SET_LOW()                 LATDCLR = _BIT(0)
    
// PP - keeping this for legacy support to code for now, remap pins though
#ifdef DMA_INPUT_DIAGNOSTIC_RD4
#define MUTE_SET_HIGH()                 ((void)0)
#define MUTE_SET_LOW()                  ((void)0)
#define DMA_INPUT_DIAG_LOW()            LATDCLR = _BIT(4)
#define DMA_INPUT_DIAG_TOGGLE()         LATDINV = _BIT(4)
#else
#define MUTE_SET_HIGH()                 LATDSET = _BIT(4)
#define MUTE_SET_LOW()                  LATDCLR = _BIT(4)
#endif
    
#define PLUG_SET_HIGH()                 LATESET = _BIT(7) // kept for compatibility
#define PLUG_SET_LOW()                  LATECLR = _BIT(7)

//PP I am not convinced that I fully understand this yet....
// Turn On exteral interrupt on LRCK input pin
#define _PORT_Input_Transfer_Sync()     IEC0SET = _IEC0_INT1IE_MASK
    
void port_init (void);
void port_oscillator_select (bool use44);


/* Provide C++ Compatibility */
#ifdef __cplusplus
}
#endif

#endif /* _PORT_H_ */



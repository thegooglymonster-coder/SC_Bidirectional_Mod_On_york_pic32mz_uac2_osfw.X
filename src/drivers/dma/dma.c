
#include "../../app/system.h"
#include "dma.h"


// One sample 8-ch DMA buffer to channels separation
static uint32_t dmabuf[8] __attribute__((coherent));
// One DoP sample buffer to mute data generation
static uint16_t dsdMutebuf __attribute__((coherent));
// Accelerate initialisation addresses
static uint32_t dma_spi1_adr;
static uint32_t dma_buf0_adr;
static uint32_t dma_buf1_adr;
static uint32_t dma_buf4_adr;
static uint32_t dma_dsd_mute_adr;


// data source to fifo clear
static uint32_t dwclr __attribute__((coherent));

volatile uint32_t dma_input_buffer[DMA_INPUT_BUFFER_SIZE / sizeof(uint32_t)]
    __attribute__((coherent, aligned(16)));
volatile bool dma_input_active;
volatile uint32_t dma_input_errors;
volatile uint32_t dma_input_generation;
static volatile uint32_t dma_input_wraps;
#ifdef DMA_INPUT_DIAGNOSTIC_RD4
static uint32_t dma_input_last_ptr;
#endif

/*
 * dma_init()
 */
void dma_init (void)
{
    dsdMutebuf = 0xAAAA;                         // Output bitstream for mute operation
    // Init phisical addresses
    dma_dsd_mute_adr = KVA_TO_PA( &dsdMutebuf );
    dma_spi1_adr = KVA_TO_PA( &SPI1BUF );
    dma_buf0_adr = KVA_TO_PA( &dmabuf[0] );
    dma_buf1_adr = KVA_TO_PA( &dmabuf[1] );
    dma_buf4_adr = KVA_TO_PA( &dmabuf[4] );
    
    DMACONbits.ON = 1;                          // Enable DMA controller
    
    /**************************************************************************/
    /* Channel 0 config - to copy data from EP1 FIFO to dmabuf                */
    /**************************************************************************/
    DCH0CONbits.CHAEN = 1;                      // Channel is continuously enabled, and not automatically disabled after a block transfer is complete
    DCH0ECONbits.SIRQEN = 1;                    // Enable transfer IRQ

    /**************************************************************************/
    /* Channel 1 config - to copy data from dmabuf buffer to I2S1 module      */
    /**************************************************************************/
    DCH1DSA = KVA_TO_PA( &SPI1BUF );            // Destination address (I2S FIFO buffer)
    DCH1DSIZ = 4;                               // Destination size
    DCH1SSA = KVA_TO_PA( &dmabuf[0] );          // Source data start address
    DCH1SSIZ = 8;                               // Source size
    DCH1CSIZ = 8;                               // Cell data size: channel audio data size (4 bytes)
    DCH1CONbits.CHAEN = 1;                      // Channel is continuously enabled, and not automatically disabled after a block transfer is complete
    DCH1CONbits.CHPRI = 0x1;                    // Set channel priority higher than ch0
    DCH1ECONbits.CHSIRQ = _SPI1_TX_VECTOR;      // Channel Transfer Start IRQ
    DCH1ECONbits.SIRQEN = 1;                    // Enable transfer IRQ

    /**************************************************************************/
    /* Channel 7 config - to cleare fifo buf                                  */
    /**************************************************************************/
    dwclr = 0;
    DCH7SSA = KVA_TO_PA( &dwclr );              // Source data start address
    DCH7SSIZ = 4;                               // Source size
    DCH7CONbits.CHAEN = 1;                      // Channel is continuously enabled, and not automatically disabled after a block transfer is complete 
    DCH7ECONbits.SIRQEN = 1;                    // Enable transfer IRQ
}

/*
 * dma_output_2ch_start()
 */
void dma_output_2ch_start (const uint16_t size)
{
    // Config channel to stereo output
    DCH0SSIZ = size;                        // Source size
    DCH0DSA = dma_spi1_adr;                 // Destination address (I2S FIFO buffer)
    DCH0DSIZ = 4;                           // Destination size ( buf data size 4 bytes * 8 channels = 32 bytes )
    DCH0CSIZ = 8;                           // Cell data size: channel audio data size (4 bytes)
    DCH0ECONbits.CHSIRQ = _SPI1_TX_VECTOR;  // Channel Transfer Start IRQ    

    // Config fifo clear
    DCH7DSIZ = size;                        // Destination size ( buf data size 4 bytes * 8 channels = 32 bytes )
    DCH7CSIZ = 8;                          // Cell data size: channel audio data size (4 bytes)
    DCH7ECONbits.CHSIRQ = _SPI1_TX_VECTOR;  // Channel Transfer Start IRQ   

    // Enable DMA channel
    DCH0CONbits.CHEN = 1;
    DCH7CONbits.CHEN = 1;
}

/*
 * dma_output_dsd_start()
 */
void dma_output_dsd_start (const uint16_t size)
{
    // Config channel to copy stereo DoP sample
    DCH0SSIZ = size;                            // Source size
    DCH0DSA = dma_buf0_adr;                     // Destination address (I2S FIFO buffer)
    DCH0DSIZ = 8;                               // Destination size ( buf data size 4 bytes * 8 channels = 32 bytes )
    DCH0CSIZ = 8;                               // Cell data size: channel audio data size (4 bytes)   
    DCH0ECONbits.CHSIRQ = _SPI3_TX_VECTOR;      // Channel Transfer Start IRQ
    
    // Config channel to DSD L output
    DCH1DSIZ = 2;                               // Destination size
    DCH1SSA = dma_buf0_adr + 1;                 // Source data start address
    DCH1SSIZ = 2;                               // Source size
    DCH1CSIZ = 2;                               // Cell data size: channel audio data size (4 bytes)
    
    // Config channel to DSD R output
    DCH3DSIZ = 2;                               // Destination size
    DCH3SSA = dma_buf1_adr + 1;                 // Source data start address
    DCH3SSIZ = 2;                               // Source size
    DCH3CSIZ = 2;                               // Cell data size: channel audio data size (4 bytes)    
    
    // Enable DMA chanels
    DCH0CONbits.CHEN = 1;
    DCH1CONbits.CHEN = 1;
    DCH3CONbits.CHEN = 1;
}

/*
 * dma_output_stop()
 */
void dma_output_stop (void)
{
    if (DCH0CONbits.CHEN)
        DCH0ECONbits.CABORT = 1;

    if (DCH1CONbits.CHEN)
        DCH1ECONbits.CABORT = 1;

    if (DCH2CONbits.CHEN)
        DCH2ECONbits.CABORT = 1;

    if (DCH3CONbits.CHEN)
        DCH3ECONbits.CABORT = 1;

    if (DCH4CONbits.CHEN)
        DCH4ECONbits.CABORT = 1;

    if (DCH7CONbits.CHEN)
        DCH7ECONbits.CABORT = 1;
        
    while (DCH0CONbits.CHBUSY);
    while (DCH1CONbits.CHBUSY);
    while (DCH2CONbits.CHBUSY);
    while (DCH3CONbits.CHBUSY);
    while (DCH4CONbits.CHBUSY);
    while (DCH7CONbits.CHBUSY);
}

/*
 * dma_output_dsd_mute()
 */
void dma_output_dsd_mute (void)
{
    // Break copy samples from FIFO byffer
    DCH0ECONbits.CABORT = 1;
    DCH1ECONbits.CABORT = 1;
    DCH3ECONbits.CABORT = 1;
    while (DCH3CONbits.CHBUSY);
    
    // Switch source addresses to mute data
    DCH1SSA = dma_dsd_mute_adr;      // Source data start address 
    DCH3SSA = dma_dsd_mute_adr;      // Source data start address   
    
    DCH1CONbits.CHEN = 1;
    DCH3CONbits.CHEN = 1;
}

void dma_input_stop(void)
{
    IEC4CLR = _IEC4_DMA5IE_MASK;
    SPI1CONSET = _SPI1CON_DISSDI_MASK;
    DCH5ECONCLR = _DCH5ECON_SIRQEN_MASK;
    DCH5ECONSET = _DCH5ECON_CABORT_MASK;
    while (DCH5CONbits.CHBUSY);
    dma_input_active = false;
#ifdef DMA_INPUT_DIAGNOSTIC_RD4
    DMA_INPUT_DIAG_LOW();
#endif
}

//runs SPI in to USB DMA
void dma_input_start(void)
{
    dma_input_stop();

    while (!SPI1STATbits.SPIRBE)
        (void)SPI1BUF;                      // empties the buffer
    SPI1STATCLR = _SPI1STAT_SPIROV_MASK;    // clear SPI receive overflow flag
    IFS3CLR = _IFS3_SPI1RXIF_MASK;          // clear SPI1 receive interrupt flag

    DCH5CON = _DCH5CON_CHAEN_MASK | (1u << _DCH5CON_CHPRI_POSITION);    // enable channel and set priority
    DCH5ECON = (_SPI1_RX_VECTOR << _DCH5ECON_CHSIRQ_POSITION) |
               _DCH5ECON_SIRQEN_MASK;       // set source IRQ and enable it
    DCH5INTCLR = 0xffu;
    IFS4CLR = _IFS4_DMA5IF_MASK;
    DCH5SSA = KVA_TO_PA(&SPI1BUF);          // source start address
    DCH5SSIZ = sizeof(uint32_t);            // source size
    DCH5DSA = KVA_TO_PA(dma_input_buffer);  // destination start address
    DCH5DSIZ = sizeof(dma_input_buffer);    // destination size
    DCH5CSIZ = sizeof(uint32_t);            // cell size
    SPI1CONCLR = _SPI1CON_SRXISEL_MASK;
    SPI1CONSET = 1u << _SPI1CON_SRXISEL_POSITION;

    dma_input_errors = 0;
    dma_input_wraps = 0;
    dma_input_generation++;                 
#ifdef DMA_INPUT_DIAGNOSTIC_RD4
    dma_input_last_ptr = 0;
#endif
    dma_input_active = true;
    IPC34CLR = _IPC34_DMA5IP_MASK;          // Clears the DMA5 interrupt-priority field 
    IPC34SET = 4u << _IPC34_DMA5IP_POSITION; // Sets the DMA5 interrupt priority to 4
    DCH5INTSET = _DCH5INT_CHBCIE_MASK;      // enable channel block complete interrupt
    IEC4SET = _IEC4_DMA5IE_MASK;
    DCH5CONSET = _DCH5CON_CHEN_MASK;        // enable DMA channel
    SPI1CONCLR = _SPI1CON_DISSDI_MASK;      // enable SPI receive data input
}

uint64_t dma_input_produced_bytes(void)
{
    uint32_t wraps, ptr, pending;
    /* A completed block may be pending before its interrupt updates the count. */
    do {
        wraps = dma_input_wraps;
        ptr = DCH5DPTR;
        pending = DCH5INT & _DCH5INT_CHBCIF_MASK;
        if (pending)
            ptr = DCH5DPTR;
    } while (wraps != dma_input_wraps);

    if (pending) {
        wraps++;
        if (ptr == DMA_INPUT_BUFFER_SIZE)
            ptr = 0;
    }
    return (uint64_t)wraps * DMA_INPUT_BUFFER_SIZE + ptr;
}

void __ISR(_DMA5_VECTOR, ipl4AUTO) DMA5_Interrupt(void)
{
    if (DCH5INT & _DCH5INT_CHBCIF_MASK) {
        dma_input_wraps++;
        DCH5INTCLR = _DCH5INT_CHBCIF_MASK;
    }
    IFS4CLR = _IFS4_DMA5IF_MASK;
}

// checks for errors in the DMA input and SPI status
void dma_input_check_errors(void)
{
    uint32_t errors = 0;
    if (!dma_input_active)
        return;
    if (SPI1STATbits.SPIROV)
        errors |= DMA_INPUT_ERROR_SPI_OVERFLOW;
    if (DCH5INTbits.CHERIF || !DCH5CONbits.CHEN)
        errors |= DMA_INPUT_ERROR_DMA;
    if (errors) {
        dma_input_errors |= errors;
        dma_input_stop();
    }
#ifdef DMA_INPUT_DIAGNOSTIC_RD4
    else {
        uint32_t ptr = DCH5DPTR;
        if (ptr != dma_input_last_ptr)
            DMA_INPUT_DIAG_TOGGLE();
        else
            DMA_INPUT_DIAG_LOW();
        dma_input_last_ptr = ptr;
    }
#endif
}


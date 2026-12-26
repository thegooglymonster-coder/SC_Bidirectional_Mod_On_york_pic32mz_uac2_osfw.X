/* PCM output DMA interface for attenuation added: 2026-12-13. */
#ifndef _DMA_H_    /* Guard against multiple inclusion */
#define _DMA_H_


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

#define _DMA_SUSPEND_ALL()                          {   DMACONbits.SUSPEND = 1;\
                                                        while (DMACONbits.DMABUSY); }
#define _DMA_RESUME_ALL()                               DMACONbits.SUSPEND = 0
    
/******************* Output transfer defines ********************************/
#define _DMA_OutputSourceAddress_Set(adr)               DCH0SSA = adr
#define _DMA_InputDestinationAddress_Set(adr)           DCH5DSA = adr

#define DMA_OUTPUT_TRANSFET_PTR                         DCH0SPTR
    
/******************* Input transfer defines ********************************/    
#define _DMA_Input_Transfer_Start()                     DCH5CONbits.CHEN = 1
#define _DMA_Input_Transfer_Size_Set(len)               DCH5DSIZ = len    
#define _DMA_Input_Transfer_Stop()                  {   if (DCH5CONbits.CHEN) {\
                                                        DCH5ECONbits.CABORT = 1; } }
    
#define DMA_INPUT_TRANSFET_PTR                          DCH5DPTR



// DMA initialization
void dma_init (void);

// DMA control
void dma_output_2ch_start (void);
void dma_output_2ch_block_start (const int32_t *buffer, const uint16_t size);
void dma_output_dsd_start (const uint16_t size);
void dma_output_stop (void);
void dma_output_dsd_mute (void);
extern volatile uint32_t dma_output_errors;

#define DMA_OUTPUT_ERROR_PCM_UNDERRUN       0x01u
#define DMA_OUTPUT_ERROR_PCM_QUEUE_OVERFLOW 0x02u
#define DMA_OUTPUT_ERROR_PCM_PACKET         0x04u

/* SPI1 receive ring; DCH5DPTR is the next byte offset. */
#define DMA_INPUT_BUFFER_SIZE 32768u
extern volatile uint32_t dma_input_buffer[DMA_INPUT_BUFFER_SIZE / sizeof(uint32_t)];
extern volatile bool dma_input_active;
extern volatile uint32_t dma_input_errors;
extern volatile uint32_t dma_input_generation;

#define DMA_INPUT_ERROR_SPI_OVERFLOW 0x01u
#define DMA_INPUT_ERROR_DMA          0x02u
#define DMA_INPUT_ERROR_FORMAT       0x04u
#define DMA_INPUT_ERROR_RING_OVERFLOW 0x08u

void dma_input_start(void);
void dma_input_stop(void);
void dma_input_check_errors(void);
uint64_t dma_input_produced_bytes(void);



    /* Provide C++ Compatibility */
#ifdef __cplusplus
}
#endif

#endif /* _DMA_H_ */



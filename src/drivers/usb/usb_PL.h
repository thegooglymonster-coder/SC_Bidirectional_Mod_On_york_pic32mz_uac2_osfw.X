/* PCM output attenuation helpers added: 2026-12-13. */
#ifndef _USB_PL_H_    /* Guard against multiple inclusion */
#define _USB_PL_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "usb_chapter_9.h"

#define USB_PL_VOLUME_MIN_DB256  (-15360)
#define USB_PL_VOLUME_MAX_DB256  0
#define USB_PL_VOLUME_STEP_DB256 128
#define USB_PL_VOLUME_STEP_COUNT 121u


/* Provide C++ Compatibility */
#ifdef __cplusplus
extern "C" {
#endif


// Define transfers size in bytes. Value must be muliple of 256 bytes (8x16x2 = 256 - 8 bytes frame, x16 - max oversampling, x2 - start divider !)
// (65536 bytes max - DMA incorrect works with max size!!!)
#define OUTPUT_TRANSFER_FIFO_SIZE       32768u      // Max vlue = 65536 - 256 = 65280u // 32768u
#define INPUT_TRANSFER_FIFO_SIZE        32768u      // 

// Output transfer microframes pooling period (mS)
#define EP1RX_PULL_TIME_mS              (0.125)

#define PULL_FREQ_NOM_44k               44.1
#define PULL_FREQ_LOW_44k               44.08236    // -400ppm
#define PULL_FREQ_HI_44k                44.11764    // +400ppm

#define PULL_FREQ_NOM_48k               48
#define PULL_FREQ_LOW_48k               47.9808     // -400ppm
#define PULL_FREQ_HI_48k                48.0192     // +400ppm

#define _ERROR      (-1)    
#define BMBREQ(bmReqType,bReq)              ((uint16_t)( ((uint16_t)(bmReqType) << 8) | ((uint16_t)(bReq) & 0x00FF) ))

    
/*****************************************************************/
/************ Standart USB Requests ******************************/
/*****************************************************************/
#define STDREQ_CLEARE_FEATURE_DEVICE        BMBREQ(USB_REQUEST_CLEAR_FEATURE, USB_SETUP_RECIPIENT_DEVICE)
#define STDREQ_CLEARE_FEATURE_INTERFACE     BMBREQ(USB_REQUEST_CLEAR_FEATURE, USB_SETUP_RECIPIENT_INTERFACE)
#define STDREQ_CLEARE_FEATURE_ENDPOINT      BMBREQ(USB_REQUEST_CLEAR_FEATURE, USB_SETUP_RECIPIENT_ENDPOINT)
#define STDREQ_GET_CONFIGURATION            BMBREQ(USB_REQUEST_GET_CONFIGURATION, (USB_SETUP_DIRN_DEVICE_TO_HOST | USB_SETUP_RECIPIENT_DEVICE))
#define STDREQ_GET_DESCRIPTOR               BMBREQ(USB_REQUEST_GET_DESCRIPTOR, (USB_SETUP_DIRN_DEVICE_TO_HOST | USB_SETUP_RECIPIENT_DEVICE))
#define STDREQ_GET_INTERFACE                BMBREQ(USB_REQUEST_GET_INTERFACE, (USB_SETUP_DIRN_DEVICE_TO_HOST | USB_SETUP_RECIPIENT_INTERFACE))
#define STDREQ_GET_STATUS_DEVICE            BMBREQ(USB_REQUEST_GET_STATUS, (USB_SETUP_DIRN_DEVICE_TO_HOST | USB_SETUP_RECIPIENT_DEVICE))
#define STDREQ_GET_STATUS_INTERFACE         BMBREQ(USB_REQUEST_GET_STATUS, (USB_SETUP_DIRN_DEVICE_TO_HOST | USB_SETUP_RECIPIENT_INTERFACE))
#define STDREQ_GET_STATUS_ENDPOINT          BMBREQ(USB_REQUEST_GET_STATUS, (USB_SETUP_DIRN_DEVICE_TO_HOST | USB_SETUP_RECIPIENT_ENDPOINT))
#define STDREQ_SET_ADDRESS                  BMBREQ(USB_REQUEST_SET_ADDRESS, USB_SETUP_RECIPIENT_DEVICE)
#define STDREQ_SET_CONFIGURATION            BMBREQ(USB_REQUEST_SET_CONFIGURATION, USB_SETUP_RECIPIENT_DEVICE)
#define STDREQ_SET_DESCRIPTOR               BMBREQ(USB_REQUEST_SET_DESCRIPTOR, USB_SETUP_RECIPIENT_DEVICE)
#define STDREQ_SET_FEATURE_DEVICE           BMBREQ(USB_REQUEST_SET_FEATURE, USB_SETUP_RECIPIENT_DEVICE)
#define STDREQ_SET_FEATURE_INTERFACE        BMBREQ(USB_REQUEST_SET_FEATURE, USB_SETUP_RECIPIENT_INTERFACE)
#define STDREQ_SET_FEATURE_ENDPOINT         BMBREQ(USB_REQUEST_SET_FEATURE, USB_SETUP_RECIPIENT_ENDPOINT)
#define STDREQ_SET_INTERFACE                BMBREQ(USB_REQUEST_SET_INTERFACE, USB_SETUP_RECIPIENT_INTERFACE)
#define STDREQ_SYNCH_FRAME                  BMBREQ(USB_REQUEST_SYNCH_FRAME, (USB_SETUP_DIRN_DEVICE_TO_HOST | USB_SETUP_RECIPIENT_ENDPOINT))


/*****************************************************************/
/************ Audio Class Specific Requests **********************/
/*****************************************************************/
#define CSREQ_SET_CURR_INTERFACE            0x0121
#define CSREQ_GET_CURR_INTERFACE            0x01A1
#define CSREQ_GET_CURR_ENDPOINT             0x81A2
#define CSREQ_SET_MIN_INTERFACE             0x0221
#define CSREQ_SET_MIN_ENDPOINT              0x0222
#define CSREQ_GET_MIN_INTERFACE             0x82A1
#define CSREQ_GET_MIN_ENDPOINT              0x82A2
#define CSREQ_SET_MAX_INTERFACE             0x0321
#define CSREQ_SET_MAX_ENDPOINT              0x0322
#define CSREQ_GET_MAX_INTERFACE             0x83A1
#define CSREQ_GET_MAX_ENDPOINT              0x83A2
#define CSREQ_SET_RESOLUTION_INTERFACE      0x0421
#define CSREQ_SET_RESOLUTION_ENDPOINT       0x0422
#define CSREQ_GET_RESOLUTION_INTERFACE      0x84A1
#define CSREQ_GET_RESOLUTION_ENDPOINT       0x84A2
#define CSREQ_SET_MEMORY_INTERFACE          0x0521
#define CSREQ_SET_MEMORY_ENDPOINT           0x0522
#define CSREQ_GET_MEMORY_INTERFACE          0x85A1
#define CSREQ_GET_MEMORY_ENDPOINT           0x85A2
#define CSREQ_GET_STATUS_INTERFACE          0xFFA1
#define CSREQ_GET_STATUS_ENDPOINT           0xFFA2    
#define CSREQ_GET_RANGE_INTERFACE           0x02A1
    
/*****************************************************************/
/************ CDC Class Specific Requests ************************/
/*****************************************************************/
#define CSREQ_SET_LINE_CODING               0x2021
#define CSREQ_GET_LINE_CODING               0x21A1
#define CSREQ_SET_CONTROL_LINE_STATE        0x2221
    

/* Macros to calculate frequency limits to isochronous feedback data
 * sfreq - float point value frequency in KHz
 * ptime - float point value pooling time in uS */
#define _FB_INT_GET(sfreq, ptime)           ( (uint16_t)( (double)sfreq * (double)ptime ) )
#define _FB_FRACT_GET(sfreq, ptime)         ( (uint16_t)( ( ( (double)sfreq * (double)ptime ) - _FB_INT_GET(sfreq, ptime) ) * 65536 ) )
#define _FB_FREQ_VAL_GET(sfreq, ptime)      ( (uint32_t)( (_FB_INT_GET(sfreq, ptime) << 16) | _FB_FRACT_GET(sfreq, ptime) ) )
    
typedef enum{
    eSTREAM_OUTPUT = 0,
    eSTREAM_INPUT,
    eSTREAM_NUM
}eSTREAM_TYPE;
    
typedef enum{
    USB_SFREQ_44k = 0,
    USB_SFREQ_48k,
    USB_SFREQ_88k,
    USB_SFREQ_96k,
    USB_SFREQ_176k,
    USB_SFREQ_192k,
    USB_SFREQ_352k,
    USB_SFREQ_384k,
    USB_SFREQ_705k,
    USB_SFREQ_768k,
    USB_FREQ_NUM
}eUSB_SAMPLING_FREQ;

/* gain_q15 must be between 0 (silence) and 32768 (unity). */
// PP this inline code makes the multiplication of the audio sample by the gain in Q15 format, effectively attenuating or amplifying the sample.
static inline int32_t usb_PL_OutputAttenuateSample(int32_t sample, uint16_t gain_q15)
{
    return (int32_t)(((int64_t)sample * gain_q15) / 32768);
}

static inline bool usb_PL_OutputVolumeChannelIsValid(uint8_t channel)
{
    return channel <= 2u;
}

static inline bool usb_PL_OutputCombineGainsQ15(uint16_t first_gain_q15,
                                                uint16_t second_gain_q15,
                                                uint16_t *combined_gain_q15)
{
    if (first_gain_q15 > 32768u || second_gain_q15 > 32768u ||
        combined_gain_q15 == NULL)
        return false;

    uint32_t product = (uint32_t)first_gain_q15 * second_gain_q15;
    *combined_gain_q15 = (uint16_t)((product + 16384u) / 32768u);
    return true;
}

static inline bool usb_PL_OutputVolumeDb256ToGainQ15(int16_t requested_db256,
                                                     int16_t *applied_db256,
                                                     uint16_t *gain_q15)
{
    static const uint16_t gains_q15[USB_PL_VOLUME_STEP_COUNT] = {
        32768, 30935, 29205, 27571, 26029, 24573, 23198, 21900,
        20675, 19519, 18427, 17396, 16423, 15504, 14637, 13818,
        13045, 12315, 11627, 10976, 10362, 9783, 9235, 8719,
        8231, 7771, 7336, 6925, 6538, 6172, 5827, 5501,
        5193, 4903, 4629, 4370, 4125, 3894, 3677, 3471,
        3277, 3093, 2920, 2757, 2603, 2457, 2320, 2190,
        2068, 1952, 1843, 1740, 1642, 1550, 1464, 1382,
        1305, 1232, 1163, 1098, 1036, 978, 924, 872,
        823, 777, 734, 693, 654, 617, 583, 550,
        519, 490, 463, 437, 413, 389, 368, 347,
        328, 309, 292, 276, 260, 246, 232, 219,
        207, 195, 184, 174, 164, 155, 146, 138,
        130, 123, 116, 110, 104, 98, 92, 87,
        82, 78, 73, 69, 65, 62, 58, 55,
        52, 49, 46, 44, 41, 39, 37, 35,
        33
    };

    if (requested_db256 < USB_PL_VOLUME_MIN_DB256 ||
        requested_db256 > USB_PL_VOLUME_MAX_DB256 ||
        applied_db256 == NULL || gain_q15 == NULL)
        return false;

    uint16_t steps = (uint16_t)((-((int32_t)requested_db256) +
                                 USB_PL_VOLUME_STEP_DB256 / 2) /
                                USB_PL_VOLUME_STEP_DB256);
    if (steps >= USB_PL_VOLUME_STEP_COUNT)
        steps = USB_PL_VOLUME_STEP_COUNT - 1u;

    *applied_db256 = (int16_t)(-(int32_t)steps * USB_PL_VOLUME_STEP_DB256);
    *gain_q15 = gains_q15[steps];
    return true;
}

//PP this code applies the left and right gains to the input stereo PCM samples and writes the attenuated samples to the destination buffer.
static inline bool usb_PL_OutputAttenuateStereoPcm(const int32_t *source,
                                                   int32_t *destination,
                                                   size_t frame_count,
                                                   uint16_t left_gain_q15,
                                                   uint16_t right_gain_q15)
{
    if (left_gain_q15 > 32768u || right_gain_q15 > 32768u ||
        (frame_count != 0u && (source == NULL || destination == NULL)))
        return false;

    for (size_t frame = 0; frame < frame_count; frame++) {
        destination[frame * 2u] =
            usb_PL_OutputAttenuateSample(source[frame * 2u], left_gain_q15);
        destination[frame * 2u + 1u] =
            usb_PL_OutputAttenuateSample(source[frame * 2u + 1u], right_gain_q15);
    }

    return true;
}

static inline bool usb_PL_OutputAttenuateStereoPcmRing(const int32_t *source_ring,
                                                       size_t ring_frame_count,
                                                       size_t start_frame,
                                                       size_t packet_frame_count,
                                                       int32_t *destination,
                                                       uint16_t left_gain_q15,
                                                       uint16_t right_gain_q15)
{
    //PP this code applies the left and right gains to the input stereo PCM samples from a ring buffer and writes the attenuated samples to the destination buffer.
    //PP strarts with a bunch of error and boundary checks to ensure valid input parameters.
    if (left_gain_q15 > 32768u || right_gain_q15 > 32768u ||
        ring_frame_count == 0u || start_frame >= ring_frame_count ||
        packet_frame_count > ring_frame_count ||
        (packet_frame_count != 0u &&
         (source_ring == NULL || destination == NULL)))
        return false;
    if (packet_frame_count == 0u)
        return true;

    size_t first_frame_count = ring_frame_count - start_frame;
    if (first_frame_count > packet_frame_count)
        first_frame_count = packet_frame_count;

        //PP apply the attenuation to the first segment of the ring buffer.
    if (!usb_PL_OutputAttenuateStereoPcm(source_ring + start_frame * 2u,
                                         destination,
                                         first_frame_count,
                                         left_gain_q15,
                                         right_gain_q15))
        return false;

        //PP now handle the wrapped-around segment of the ring buffer if necessary.
    size_t wrapped_frame_count = packet_frame_count - first_frame_count;
    return wrapped_frame_count == 0u ||
           usb_PL_OutputAttenuateStereoPcm(source_ring,
                                           destination + first_frame_count * 2u,
                                           wrapped_frame_count,
                                           left_gain_q15,
                                           right_gain_q15);
}

static inline bool usb_PL_ClearRingBytes(uint8_t *ring,
                                         size_t ring_byte_count,
                                         size_t start_byte,
                                         size_t clear_byte_count)
{
    if (ring_byte_count == 0u || start_byte >= ring_byte_count ||
        clear_byte_count > ring_byte_count ||
        (clear_byte_count != 0u && ring == NULL))
        return false;
    if (clear_byte_count == 0u)
        return true;

    size_t first_byte_count = ring_byte_count - start_byte;
    if (first_byte_count > clear_byte_count)
        first_byte_count = clear_byte_count;
    memset(ring + start_byte, 0, first_byte_count);

    size_t wrapped_byte_count = clear_byte_count - first_byte_count;
    if (wrapped_byte_count != 0u)
        memset(ring, 0, wrapped_byte_count);
    return true;
}

static inline bool usb_PL_SamplingFreqAllowed(uint32_t rate,
                                              eUSB_SAMPLING_FREQ current,
                                              bool outputActive, bool inputActive,
                                              eUSB_SAMPLING_FREQ *requested)
{
    eUSB_SAMPLING_FREQ next;
    switch (rate) {
        case 44100: next = USB_SFREQ_44k; break;
        case 48000: next = USB_SFREQ_48k; break;
        case 88200: next = USB_SFREQ_88k; break;
        case 96000: next = USB_SFREQ_96k; break;
        case 176400: next = USB_SFREQ_176k; break;
        case 192000: next = USB_SFREQ_192k; break;
        default: return false;
    }

    if (next != current && (outputActive || inputActive))
        return false;
    *requested = next;
    return true;
}

/* Stereo, 32-bit PCM, one packet per high-speed USB microframe. */
static inline uint16_t usb_PL_InputPacketBytes(uint32_t *phase, uint32_t rate)
{
    uint32_t samples;

    *phase += rate;
    samples = *phase / 8000u;
    *phase %= 8000u;
    return (uint16_t)(samples * 8u);
}

/* Never expose a partially received stereo frame. */
static inline bool usb_PL_InputPacketFrames(uint64_t produced, uint64_t consumed,
                                            uint32_t rate, uint32_t ring_bytes,
                                            uint32_t *frames)
{
    uint64_t available = ((produced & ~(uint64_t)7u) - consumed) / 8u;
    if (available >= ring_bytes / 8u) {
        *frames = 0;
        return false;
    }
    uint32_t max_frames = (rate + 7999u) / 8000u + 1u;
    *frames = available < max_frames ? (uint32_t)available : max_frames;
    return true;
}

typedef enum{
    USB_IF_STATE_IDLE = 0,
    USB_IF_STATE_SAMPLE_FREQ_SET,
    USB_IF_STATE_RUN
}eUSB_INTERFACE_STATE;

typedef enum{
    eSTREAM_FORMAT_UNREC = 0,
    eSTREAM_FORMAT_PCM,
    eSTREAM_FORMAT_DOP
}eSTREAM_FORMAT;

typedef struct __attribute__ ((packed)) {
    uint32_t min;
    uint32_t max;
    uint32_t stp;
}tRANGE_BLOCK;

typedef struct __attribute__ ((packed)) {
    uint16_t num;
    tRANGE_BLOCK range[USB_SFREQ_768k+1];
}tUSB_AUDIO_REQ_L3_PARAM_BLOCK;

typedef struct {
    uint32_t adr;   // data buffer pointer
    int len;   // data buffer length
    int ptr;   // current data pointer
    int rem;   // remained data if no more free space if buffer
    int min;   // minimal FIFO buffer fill
    int max;   // maximum FIFO buffer fill
}tFIFO_CONTROL;

typedef struct {
    bool format_check;
    bool dsd_detected;
    bool adr_pending;
    uint8_t adr;
    //eUSB_INTERFACE_STATE interfaceState[eSTREAM_NUM];
    eUSB_SAMPLING_FREQ streamSamplingFreq[eSTREAM_NUM];
    uint8_t streamInterfaceAltsetting[eSTREAM_NUM];
    uint8_t configuration;
    uint8_t setFeature[USB_SETUP_REQUEST_RECIPIENT_OTHER];
    uint16_t frameNumber;
}tUSB_CON_STAT;

typedef struct __attribute__ ((packed)) {
    uint32_t dwDTERate;     // Data terminal rate, in bits per second
    uint8_t bCharFormat;    // 0 - 1 Stop bit, 1 - 1.5 Stop bits, 2 - 2 Stop bits
    uint8_t bParityType;    // 0 - None, 1 - Odd, 2 - Even, 3 - Mark, 4 - Space
    uint8_t bDataBits;      // Data bits (5, 6, 7, 8 or 16)
}tUSB_CDC_LINE_CODING;

/*
Carrier control for half duplex modems. This signal corresponds to V.24 signal
105 and RS-232 signal RTS.
0 - Deactivate carrier
1 - Activate carrier
The device ignores the value of this bit when operating in full duplex mode.
 
Indicates to DCE if DTE is present or not. This signal corresponds to V.24
signal 108/2 and RS-232 signal DTR.
0 - Not Present
1 - Present*/
typedef union __attribute__ ((packed)) {
    uint16_t dw;
    struct {
        uint16_t D0         :1;
        uint16_t D1         :1;
        uint16_t reserved   :14;
    }bits;
}tUSB_CDC_LINE_STATE;


/*****************************************************************************
 Global variables
 ****************************************************************************/


/*****************************************************************************
 Global functions declarations
 ****************************************************************************/
void usb_PL_init (void);
void usb_PL_tasks (void);



    /* Provide C++ Compatibility */
#ifdef __cplusplus
}
#endif

#endif /* _USB_PL_H_ */

/* *****************************************************************************
 End of File
 */

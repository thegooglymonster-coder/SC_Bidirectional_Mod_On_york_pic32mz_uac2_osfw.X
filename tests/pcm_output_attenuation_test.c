#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "usb_PL.h"

int main(void)
{
    assert(usb_PL_OutputVolumeChannelIsValid(0));
    assert(usb_PL_OutputVolumeChannelIsValid(1));
    assert(usb_PL_OutputVolumeChannelIsValid(2));
    assert(!usb_PL_OutputVolumeChannelIsValid(3));

    uint16_t combined_gain_q15;
    assert(usb_PL_OutputCombineGainsQ15(32768, 32768, &combined_gain_q15));
    assert(combined_gain_q15 == 32768);
    assert(usb_PL_OutputCombineGainsQ15(16384, 16384, &combined_gain_q15));
    assert(combined_gain_q15 == 8192);
    assert(usb_PL_OutputCombineGainsQ15(0, 32768, &combined_gain_q15));
    assert(combined_gain_q15 == 0);
    assert(!usb_PL_OutputCombineGainsQ15(32769, 32768, &combined_gain_q15));
    assert(!usb_PL_OutputCombineGainsQ15(32768, 32768, NULL));

    int16_t applied_db256;
    uint16_t gain_q15;
    assert(usb_PL_OutputVolumeDb256ToGainQ15(0, &applied_db256, &gain_q15));
    assert(applied_db256 == 0 && gain_q15 == 32768);
    assert(usb_PL_OutputVolumeDb256ToGainQ15(-128, &applied_db256, &gain_q15));
    assert(applied_db256 == -128 && gain_q15 == 30935);
    assert(usb_PL_OutputVolumeDb256ToGainQ15(-64, &applied_db256, &gain_q15));
    assert(applied_db256 == -128 && gain_q15 == 30935);
    assert(usb_PL_OutputVolumeDb256ToGainQ15(-3072, &applied_db256, &gain_q15));
    assert(applied_db256 == -3072 && gain_q15 == 8231);
    assert(usb_PL_OutputVolumeDb256ToGainQ15(-15360, &applied_db256, &gain_q15));
    assert(applied_db256 == -15360 && gain_q15 == 33);
    assert(!usb_PL_OutputVolumeDb256ToGainQ15(1, &applied_db256, &gain_q15));
    assert(!usb_PL_OutputVolumeDb256ToGainQ15(-15361, &applied_db256, &gain_q15));

    const int32_t input[] = {
        1000, -1000,
        -2000, 2000,
        INT32_MAX, INT32_MIN
    };
    int32_t output[sizeof(input) / sizeof(input[0])];

    assert(usb_PL_OutputAttenuateStereoPcm(input, output, 3, 16384, 8192));
    assert(output[0] == 500);
    assert(output[1] == -250);
    assert(output[2] == -1000);
    assert(output[3] == 500);
    assert(output[4] == 1073741823);
    assert(output[5] == -536870912);
    assert(input[0] == 1000 && input[1] == -1000);

    assert(!usb_PL_OutputAttenuateStereoPcm(input, output, 3, 32769, 8192));
    assert(!usb_PL_OutputAttenuateStereoPcm(NULL, output, 1, 16384, 8192));
    assert(!usb_PL_OutputAttenuateStereoPcm(input, NULL, 1, 16384, 8192));
    assert(usb_PL_OutputAttenuateStereoPcm(NULL, NULL, 0, 16384, 8192));

    const int32_t ring[] = {
        100, -100,
        200, -200,
        300, -300,
        400, -400
    };
    int32_t wrapped_output[4];
    assert(usb_PL_OutputAttenuateStereoPcmRing(ring, 4, 3, 2,
                                               wrapped_output, 16384, 8192));
    assert(wrapped_output[0] == 200);
    assert(wrapped_output[1] == -100);
    assert(wrapped_output[2] == 50);
    assert(wrapped_output[3] == -25);
    assert(!usb_PL_OutputAttenuateStereoPcmRing(ring, 4, 4, 1,
                                                wrapped_output, 16384, 8192));
    assert(!usb_PL_OutputAttenuateStereoPcmRing(ring, 4, 3, 5,
                                                wrapped_output, 16384, 8192));

    uint8_t clear_ring[] = {1, 2, 3, 4, 5, 6, 7, 8};
    assert(usb_PL_ClearRingBytes(clear_ring, sizeof(clear_ring), 6, 4));
    assert(clear_ring[0] == 0 && clear_ring[1] == 0);
    assert(clear_ring[2] == 3 && clear_ring[3] == 4 &&
           clear_ring[4] == 5 && clear_ring[5] == 6);
    assert(clear_ring[6] == 0 && clear_ring[7] == 0);
    assert(!usb_PL_ClearRingBytes(clear_ring, sizeof(clear_ring), 8, 1));
    assert(!usb_PL_ClearRingBytes(clear_ring, sizeof(clear_ring), 0,
                                  sizeof(clear_ring) + 1u));

    assert(usb_PL_OutputAttenuateSample(1000, 16384) == 500);
    assert(usb_PL_OutputAttenuateSample(-1000, 16384) == -500);
    assert(usb_PL_OutputAttenuateSample(1000, 8192) == 250);
    assert(usb_PL_OutputAttenuateSample(-1000, 8192) == -250);

    assert(usb_PL_OutputAttenuateSample(INT32_MAX, 32768) == INT32_MAX);
    assert(usb_PL_OutputAttenuateSample(INT32_MIN, 32768) == INT32_MIN);
    assert(usb_PL_OutputAttenuateSample(INT32_MAX, 16384) == 1073741823);
    assert(usb_PL_OutputAttenuateSample(INT32_MIN, 16384) == -1073741824);
    assert(usb_PL_OutputAttenuateSample(INT32_MIN, 0) == 0);

    /* Fractional results round toward zero. */
    assert(usb_PL_OutputAttenuateSample(3, 16384) == 1);
    assert(usb_PL_OutputAttenuateSample(-3, 16384) == -1);
    return 0;
}

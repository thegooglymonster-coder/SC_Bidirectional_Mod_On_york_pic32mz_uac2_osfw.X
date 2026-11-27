#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#include "usb_PL.h"

static void check_rate(uint32_t rate)
{
    uint32_t phase = 0;
    uint32_t total = 0;
    const uint32_t min_bytes = (rate / 8000u) * 8u;
    const uint32_t max_bytes = ((rate + 7999u) / 8000u) * 8u;

    for (unsigned int i = 0; i < 8000; i++) {
        uint16_t bytes = usb_PL_InputPacketBytes(&phase, rate);
        assert(bytes >= min_bytes && bytes <= max_bytes);
        assert(bytes % 8u == 0);
        assert(bytes <= 776u);
        total += bytes / 8u;
    }

    assert(total == rate);
    assert(phase == 0);
}

static void check_capture_rate(uint32_t rate, int32_t ppm)
{
    uint64_t consumed = 0xfffffff8ull;
    uint32_t frames;
    uint64_t produced_frames = 0;
    uint64_t consumed_frames = 0;
    const uint32_t max_frames = (rate + 7999u) / 8000u + 1u;

    for (uint32_t i = 1; i <= 800000u; i++) {
        produced_frames = (uint64_t)i * rate * (1000000 + ppm) / 8000000000ull;
        uint64_t produced = 0xfffffff8ull + produced_frames * 8u;
        if (i & 1u)
            produced += 4u;
        assert(usb_PL_InputPacketFrames(produced, consumed, rate, 32768u, &frames));
        assert(frames <= max_frames);
        consumed += frames * 8u;
        consumed_frames += frames;
    }
    assert(consumed_frames == produced_frames);
}

int main(void)
{
    const uint32_t rates[] = {44100, 48000, 88200, 96000, 176400, 192000};
    for (unsigned int i = 0; i < sizeof(rates) / sizeof(rates[0]); i++) {
        eUSB_SAMPLING_FREQ selected = USB_SFREQ_48k;
        assert(usb_PL_SamplingFreqAllowed(rates[i], USB_SFREQ_48k, false, false, &selected));
        assert(selected == (eUSB_SAMPLING_FREQ)i);
        for (unsigned int active = 1; active <= 3; active++) {
            selected = USB_SFREQ_48k;
            assert(usb_PL_SamplingFreqAllowed(rates[i], (eUSB_SAMPLING_FREQ)i,
                                               active & 1u, active & 2u, &selected));
            assert(selected == (eUSB_SAMPLING_FREQ)i);
            selected = USB_SFREQ_48k;
            assert(!usb_PL_SamplingFreqAllowed(rates[i],
                                                (eUSB_SAMPLING_FREQ)((i + 1u) % 6u),
                                                active & 1u, active & 2u, &selected));
            assert(selected == USB_SFREQ_48k);
        }
        check_rate(rates[i]);
        check_capture_rate(rates[i], -400);
        check_capture_rate(rates[i], 400);
    }
    eUSB_SAMPLING_FREQ selected = USB_SFREQ_48k;
    assert(!usb_PL_SamplingFreqAllowed(0, USB_SFREQ_48k, false, false, &selected));
    assert(!usb_PL_SamplingFreqAllowed(384000, USB_SFREQ_48k, false, false, &selected));
    assert(selected == USB_SFREQ_48k);

    uint32_t frames;
    assert(usb_PL_InputPacketFrames(4, 0, 48000, 32768, &frames) && frames == 0);
    assert(usb_PL_InputPacketFrames(8, 0, 48000, 32768, &frames) && frames == 1);
    assert(usb_PL_InputPacketFrames(80, 0, 48000, 32768, &frames) && frames == 7);
    assert(usb_PL_InputPacketFrames(80, 56, 48000, 32768, &frames) && frames == 3);
    assert(!usb_PL_InputPacketFrames(32768, 0, 48000, 32768, &frames));
    assert(frames == 0);
    assert(!usb_PL_InputPacketFrames(0x100000000ull, 0, 48000, 32768, &frames));

    uint32_t phase = 0;
    assert(usb_PL_InputPacketBytes(&phase, 44100) == 40);
    assert(phase == 4100);
    assert(usb_PL_InputPacketBytes(&phase, 48000) == 48);
    assert(phase == 4100);
    phase = 0;
    assert(usb_PL_InputPacketBytes(&phase, 48000) == 48);
    assert(phase == 0);
    return 0;
}

This design is built upon code published here: https://github.com/eclipsevl/york_pic32mz_uac2_osfw

Repeating from that readme:

	Open-Source Firmware for PIC32MZ UAC2 device.

	Bare minimum version of UAC2 device like York:
	https://www.diyaudio.com/community/threads/audio-transport-module-york.406025/

	Original version published by Dortonyan (Aliaksei Fisko):
	https://forum.vegalab.ru/showthread.php?t=93013

	Tested on Windows, Linux and Android.
	There are known issues on MacOS.

This version and hardware has the following intent:
- Add in I2S read into a host - this section was omitted in the release above
- Absolute minimum additional capability outside I2S in and out
- Ensure operability on WINDOWS, some checks made on LINUX and ANDROID, seems to work OK
- Keep totally open source

If you want more than a bare bones I2S in and out, then I recommend looking to either add a bunch of code, which I do encourage you to do, or look to the commercial offering from https://york-devices.com/

I have used the PIC32MZ for audio DSP, signal generators and driving ADC and DACS in the past, it is fully capable of running some substantial DSP, providing you take advantage of things like the DSP MADD (multiply / Add) instructions and the like. You can do awesome stuff using the 32bit / 64bit accumulator, and working on 24 bit Audio data with a pretty substantial headroom using 32 bit integers. 

NOTES:
- The current compile of the software is built for a PIC32MZ2048EFH064, it wont load properly on the PIC32MZ0512
- This needs to be built for the smaller device and tested once I have one loaded, it should simply work on all the family then though. 
- MACOS seems to play audio, but currently does not enumerate the device in a way that exposes the MACOS volume controls, I am well outside the MACOS ecosystem so this is not likely to be properly addressed by me. I suspect it is a simple fix though.
- There is an inverter on the BCLK line. There was 'exact' alignment of the edge of the BCLK and other signals, which when used with the ES9039DAC it was seen to cause some instability in the way the DAC set the clock ratios, the inverter cerates adequate set up and hold times to avoid this. you could load a buffer instead if this suits your application.
- This board is physically compatible with a preamplifier and sound interface I have built, and plugs onto these boards directly. This means the pinout uses a 2mm pitch header. (if you have used their USB/I2S products you will know they are good, but WTF with 2.0mm?) An alternative layout using 0.1" pitch exists which is much friendlier for parts sourcing.  
- Use good clock oscillators, they matter.

General specs, this provides:
- USB UAC2.0 interface
- Plugs straight into WINDOWS, LINUX and ANDROID
- Provides Audio I2S input and output. Only. 
	- Both locked to the one synchronous clock domain
	- Uses a single I2S interface
	- Both In and Out are FIXED to the same sample rate and are clocked synchronously
	- The USB interface acts as the master
	- Single MCLK output set to 22.5792 or 24.576MHz (you can change the clocks int he code to make these half this super easily)
	- Single LRCLK and Bit Clock outputs
	- Single (stereo) Serial data out and In
	- Standard I2S audio config using the PIC32 device
- Sample rates of:
	- 44.1, 48, 88.2, 96, 176.4 and 192Ks/s 
- 3.3V logic

INTENT of the device
- This is intended to be a low cost drop in for a more expensive but much more capable commercial product in my digital preamplifiers and Audio test kit. I had to build six devices for my lab, workshop and listening room and the cost motivated me to look for a more financially manageable way to do this.
- The design diverges from the approach of the original designers and subsequently York, in that this uses a single I2S and is strictly synchronous and locked in and out. This is simpler and suits my needs, if you need separate clock domains for in and out then this will not work for you without changing back to separate I2S interfaces for in and out. 
- The YORK device was tempting, but my needs are much more modest than that offers, and being a "roll your own" type I had to have a crack at adding in I2S input to the open source firmware. I don't need more than that.  I am also extremely interested in the use of this as a test instrument, and really want a single clock domain for input and output to remove any issues with separate clocks on these.
- This is not intended to be a commercial thing - it is DIY. If you want to build one for yourself then that's awesome, please make any updates freely available. 
- If you want to buy one then there are proper options available as noted above.
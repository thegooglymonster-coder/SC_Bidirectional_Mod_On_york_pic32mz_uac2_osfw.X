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
- Add in I2S read into a host - this section was omitted int he release above
- Absolute minimum additional capability outside I2S in and out
- Ensure operability on WINDOWS, some checks made on LINUX and ANDROID, seems to work OK
- Keep totally open source

If you want more than a bare bones I2S in and out, then I recommend looking to either add a bunch of code, which I do encourage you to do, or look to the commercial offering from https://york-devices.com/

NOTES:
- The current compile of the software is built for a PIC32MZ2048EFH064, it wont load properly on the PIC32MZ0512
- This needs to be built for the smaller device and tested once I have one loaded, it should simply work on all the family then though. 
- MACOS seems to play but currently does not enumerate the device in a way that exposes the MACOS volume controls, I am well outside the MACOS domain so this is not likely to be properly addressed by me, I suspect it is a simple fix though.
- There is an inverter on the BCLK line. There was exact alignment of the edge of the BCLK and other signals, which when used with the ES9039DAC it was seen to cause some instability in the way the DAC set the clock ratios, the inverter cerates adequate set up and hold times to avoid this. you could load a buffer instead if this suits your application.
- This board is physically compatible with a preamplifier and sound interface, and plugs onto these boards directly. This means the pinout uses a 2mm pitch header. An alternative layout using 0.1" pitch exists which is much friendlier for parts sourcing.  
- Use good clock oscillators, they matter.
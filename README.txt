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

 
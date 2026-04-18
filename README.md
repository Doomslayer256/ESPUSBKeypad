My project aims to use an USB keyboard as an keypad you usually attach directly to GPIOs.

You better off getting an Teensy 4.1 (Or even Teensy 4.0 if you are comfortable soldering) if you want to use any USB host peripherals or any very obscure I/O, but Teensy boards can be hard to get.
I personally found Teensy boards easier to use with more obscure stuff, hovewer ESP32 boards still offers good I/O... just not out of the box for the obscure stuff.

I used ESP32-S3 Dev board for my project because of it is least compromise microcontroller, atleast it seems like.

You need to install "EspUsbHost" libary by TANAKA Masayuki (https://github.com/tanakamasayuki/EspUsbHost)

I used an SSD1331 OLED Screen wich can be hard to source, but i wanted something fancy.

My code is not made by "Generative AI" slop, my code involves example codes and my own code.



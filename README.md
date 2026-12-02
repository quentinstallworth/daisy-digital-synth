# daisy-digital-synth
DIY standalone digital synthesizer using the Daisy Seed Rev7 model. Featuring a modulating wavetable, envelope, waveshaper, filter effects, etc. Enclosed in a custom-built wooden chassis.

The synth uses the Daisy Seed rev7 microcontroller, which uses the STM32, and is meant to be built for audio projects; offering straight forward DSP.

![alt text](./images/QORD_rev1_schematic.svg "QORD revision 1 schematic diagram")

I used a 44-key Casio SA-76 keyboard. Note that there is no limit to the keys, other than having to allocate space for physical pins on the MCU. I may resort to using a keyscanner IC if I run out of space.

## Matrix
The Casio SA-76 requires at least 44 individual switch pairs, so with a 14-cable ribbon, it could either be a 7x7, 8x6, or 6x8 matrix.

Here is a simple [program](src/ribbon/ribbonator.cpp) I developed to tell me which pins where connected. Run this with by **_installing the daisy [toolchain](https://docs.daisy.audio/tutorials/Understanding-the-Toolchain)_** and running the makefile with *make program-dfu* if you're using a different keyboard. 

I currently have a physical assembly of the build chassis:

![alt text](./images/FrameAssembly.jpeg)
![alt text](./images/UnderTop.jpeg)

Updates will be made to the project as I progress through! 

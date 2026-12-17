# Rubik-timer-
This repository shows how to implement firmware of a DIY Rubit timer! Check my profile for hardware schematic and layout.

1. How it works?
   The firmware processes 3 tasks at once:
     - Process states of your hands (both realesed, both pressed, one of two hands pressed) - while loop.
     - Multiplexing 7-digit display ~ 0.15ms timer1 interrupt.
     - Update the time count - 1ms timer1 interrupt.
   The "state machine diagram" and the visualiztions of task fucntions are shown below
      <img width="1200" height="675" alt="image" src="https://github.com/user-attachments/assets/2d5d88a1-6e8c-42b1-94b2-c192bc13ba49" />
     <img width="1260" height="701" alt="image" src="https://github.com/user-attachments/assets/22cfbcac-feb9-4ff7-a863-f2f70ce0ce77" />
     <img width="1196" height="632" alt="image" src="https://github.com/user-attachments/assets/417a5a58-9e64-4b65-92e1-0182a148d8bc" />
2. How to flash code into the MCU?
   Follow these steps if you had full assembled PCB
     - Download the AVRDUDESS, GNU Make and AVR-GCC
     - Clone the project: git clone https://github.com/mynamewas4-ai/Rubik-timer-.git
       cd Rubik-timer-
     - Update the installation path for toolchain and Make: AVR_TOOLCHAIN := D:/path/to/avr-toolchain/bin
                                                            MAKE_DIR := D:/path/to/make/bin
     - Compile: Run "make" in project root
     - Open AVRDUDESS, connect and flash to mcu using Debug/RubikTimer.hex file
  *note: check the wires connection before flash despite the design already compatible for IDC 6 usb-asp

3. Demo
   

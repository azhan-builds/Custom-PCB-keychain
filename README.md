# Custom PCB keychain

A small PCB keychain, custom designed using nine addressable RGB Leds placed in the shape of an initial('W' here). A button is used to change the animation, and shaking the keychain makes it sparkle.

![3d render](https://cdn.hackclub.com/01a275de-e784-72ba-92aa-d5ff197d5e44/Screenshot%202026-12-15%20001407.png)

## What it does

- Uses nine addressable RGB Leds to animate the initial 'W'
- Custom 14 animations that move in a loop
- A button to change the animation manually
- A hidden morse message
- 3brightness levels
- Shake to sparkle and title for liquid animation
- A chargin animation, and the initial shows the battery level too
- Rechargable using usb-c

# Controls
- Single press moves to the next animation
- Double press changes the brightness
- triple press shows the battery level
- holding for a second toggles the loop on or off
- shake to sparkle
- double tap for a secret morse message

## Hardware

- ATtiny1614 microcontroller
- SK6812 Mini-e rgb leds x9
- LIS2DH12 accelerometer
- MCP73831 single  cell li-ion charger IC
- MCP1700-3302 regulator 
- TPS61023 boost converter
- 74AHCT1G125 level shifter
- 3 pin UPDI programmer
- USB-c charging port
- tacticle button
- slide switch as power switch
- 100nF and 10uF capacitors for decouplling
- 330ohm resistor
- 502030 li-ion pouch cell.

![Schematics](https://cdn.hackclub.com/01a275e4-ad8f-7e5b-839d-12c0b15360a6/Screenshot%202026-12-15%20002040.png)
![PCB](https://cdn.hackclub.com/01a275e5-447b-791c-80d7-edd632bfa2d1/Screenshot%202026-12-15%20002119.png)

# Firmware

The firmware is written with PlatformIO and megaTinyCore
the main files are:
- `leds` - this file talks to the leds and helps in handling brightness
- `animations` - to control the playlist of animation and switch between them
- `effects` - this file handles what each animation draws on the leds
- `battery` - this to read battery voltage and the state of charging
- `motion` - to read the shake, tap and tilt from the accelerometer
- `settings` - to save the brightness and made to EEPROM even when the keychain is off

## Building
1. Open `Firmware_W` in Platfromio
2. Copy `src/secret.example.h` to `src/secret.h` and put your own message in it
3. Build an uoload usng a UPDI programmer

# FIles
- `pcb/w-keychain/` - Kicad project
- `pcb/w-keychain/production/` - gerbers and components position files
- `Firmware_W/` - firmware
- `BOM.csv` - all the parts list with prices in India
- `JOURNAL.md` - The entire build log
 **This project uses no CAD file**
 
# BOM
the bom file is `BOM.csv`. Total for 5 boards is about Rs. 7,778 or $85.

## Status

The entire designa and firmware is done. Next step is production.

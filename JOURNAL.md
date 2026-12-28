---
title: "Catloaf Music Player"
github: "https://github.com/flyingf15h/catloaf-deck"
created_at: "2026-12-01"
total_time: "53h"
---

## December 1, 2026: project vision

I drew a sketch of my vision for the speaker/ spotify player, researched the parts I'll need and how they'll connect and drew a sketch of how that'll look for my project

![initial Spotify box sketch](images/project_vision_sketch.png)
![initial parts and connections](images/project_vision_diagram.png)

**Total time spent: 2h**

## December 2, 2026: Reconceptualized project idea

After beginning the schematic I realized I'm missing key features like swapping between songs/ playlists and changing volume, and I would need an up and down and a volume knob which, in total, would look really bad on a case. After much brainstorming and redesigning, I decided on a speaker macropad with the following changes:

- I got rid of the shuffle, escape, and loop buttons since they're now redundant
- The board now has 4 arrow keys (+ original play key), a volume knob, an on/off switch, and LEDs
- The board will have two speakers and a chamber between them for audio quality
- The amps will run at 5V instead of 3v3 for audio quality

![revised parts and connections](images/reconceptualized_diagram.png)
![cat-shaped macropad sketch](images/reconceptualized_sketch.png)

**Total time spent: 1h 30m**

## December 3, 2026: Started the schematic

I finished the first version of the schematic for the redesigned board and started a github repo with the parts list and todo list

- usb-c the lipo through a TP4056
- the on/off switch feeds a 3V3 regulator and a 5V boost for the amps
- the amps share the same I2S pins, with resistors to pick left or right
- the ESP32 connects to the microSD card, screen, five keys and volume knob

Next one I need to add ESD protection, battery level, a charge LED and SD pull ups.

![schematic v1](images/schematic_initial.png)

**Total time spent: 3h**

## December 3, 2026: Schematic update

I added ESD protection on USB, battery protection, a power path so USB can run the board, a charge LED, battery level sensing and pull-ups on the SD card lines.

I found out my old power switch was only rated for 300 mA, so I changed it to a slide switch driving an AO3401A MOSFET with a soft start, fixed the FS8205A pinout, changed the charge resistor to 2k and added footprints.

I also cleaned up and organized the schematic to finish it up so I can start on the board!

![schematic v2](images/schematic_v2.png)

**Total time spent: 2h**

## December 4, 2026: Set up PCB and board outline

I imported the schematic parts to the pcb editor to start making the board and set down the main components like the keys, knob, screen header and ESP32 in place. I drew the outline of the board based on pusheen!!

![board v1](images/board.png)

**Total time spent: 1h 30m**

## December 4, 2026: Placed the rest of the board

I added the rest of the board, putting most of the power circuitry and both amps under the screen next to the ESP32. I put the USB protection, SD pull-ups, knob capacitors, charge LED and reset and boot buttons on the front, and moved the battery and speaker plugs to the back. After this I can route the power and signal traces.

![all components placed](images/components_placed.png)

**Total time spent: 1h**

## December 4, 2026: Set routing rules and routed the boost converter

Started routing the board!

I checked the component placements again before starting and then set up routing rules for regular signals, USB, power + high-current power, speaker outputs and the boost converter switching node.

I started routing the boost converter power paths since it has the shortest paths. I routed the load-switch output through the input capacitor and inductor to the converter and connected 5V to its capacitors. Later I'll route rest of the battery, USB and 5V distribution.

![boost converter routing](images/board_routing.png)

**Total time spent: 1h**

## December 6, 2026: Continued routing

I routed the main power paths
- VBUS from the usb C port to the charger
- the battery line from the JST connector to the charger and power path MOSFET
- 5V from the boost converter to both amps
- 3V3 from the LDO to the ESP32, display header and SD card pull-up

I also routed the ESP32 enable and IO0 lines to the reset and boot buttons, the charge status line and the battery voltage sense line. The power section was really crowded so I split the longer runs between the two layers and ran the enable and IO0 lines together on the back.

I still need to route USB data, the SD card, display, audio, keys, encoder, the battery protection and the ground pour.

![main power paths routed](images/power_paths.png)

**Total time spent: 2h**

## December 6, 2026: Continued routing pt 2

I routed the display header, SD card, USB data and audio, and cleared the old DRC errors. There were a bunch of pin order mismatches between the ESP32 and every connector except audio that I untangled with vias and moving parts around. The amps were also boxed in, so I moved them and the left speaker to the bottom edge to run the I2S bus along it as one group.

Keys, encoder, a few power nets and the ground pour are left, which I can probably finish next session.

![continued routing pt 2](images/board_routing_pt2.png)

**Total time spent: 2h 30m**

## December 6, 2026: Added headphone jack functionality

I realized it was missing a critical feature--being able to play in headphones. At first I was editing it to have bluetooth functionality, until I realized if I'm bluetooth connecting to headphones I might as well just use my phone. So I decided to add a jack for wired headphones so I can larp as a performative male.

The board will have a 3.5mm headphone jack and power supply functionality on the usb-c plug (the usb c part doesn't work rn but i'll fix that later)

A few schematic change details:
- New DAC (U11 PCM5102A) on the same I2S bus as the speaker amps + setup pins, XSMT, power and charge pump caps
- Output filters (470 ohms) from the DAC to the jack
    - left to tip, right to ring
- New 3.5 mm jack + plug detection on HPDET
- USB-C connected to the TPS2051 power switch, FUSB302 for usb-c negotiation depending on if its receiving or supplying power

![headphones schematic](images/headphones_schematic.png)

**Total time spent: 3h**

## December 6, 2026: Load switch and USB-C fixes

I thought I would do this when I get back to my dorm but I couldn't help it. I fixed the D4 loop for the usb-c port to actually work powering earbuds. Before, when the board supplied power to earbuds the ESP32 would turn on U10 and send 5V out through D3 onto the port.
That 5V was also on D4's input, which passed it into VBUS and the board couldn't tell the difference between that and a charger so it would turn charging on and try to charge the battery with its own power which would crash the board.

I replaced D4 with a load switch whose enable is pulled up to VBUS, so it's on whenever something is plugged in. I put a MOSFET on the same pin as U10 which pulls enable low so the switch turns off while the board is sending power out. I added the new parts to the board and dropped the control line for the MOSFET to the bottom layer under the VBUS trace.

![load switch schematic](images/load_switch_schematic.png)

**Total time spent: 1h**

## December 7, 2026: Routing headphone jack and power

Routed everything I added for the headphone jack and the usb c power switch

- I2S and I2C from the ESP32 to the DAC
- DAC caps and output filters to the jack, and the plug detect line back to the ESP32
- USB C CC lines, VBUS and the enable line for the power switch
- 3V3 and 5V to the new parts

It was pretty annoying since the jack is on the right of the board next to the DAC but the ESP32 on the far left, so I had to run their trace on the bottom under the buttons, then on the top past power and display, then through the display header pins. The USB-C enable line also needed two vias or it would cross the CHRG and VBAT traces + I had to keep everything out of the ESP32 antenna keepout. I also had to jiggle around a bunch of the capacitors and resistors around the DAC and USB-C switch to make room and add 27 new vias to connect everything. All in all a really annoying route.

![headphone routing](images/headphone_routing.png)

**Total time spent: 3h**

## December 7, 2026: Route the main power switch and battery rail

I routed the power path from the battery through the switch to the regulators. The area around D2, Q2 and Q3 is really crowded, and R10 ended up halfway under D2, where it would never solder, so I moved it below D2 and rerouted its traces. I also realized 0.2mm would be way too thin for the battery rail with the current the boost pulls when the earbuds are on, so I made the rail out of D2 0.35mm. I wanted 0.4mm for the feed into the boost, but that hit the LCD via and C6, so that part is 0.35mm too.

![power routing](images/power_routing.png)

**Total time spent: 1h**

## December 7, 2026: Finished routing! buttons and encoder

I tried to finish routing the keys and the encoder button, but there was no space left between them and the ESP32 since the power trace was on the front and the ESP32's fanout on the back. Eventually I gave up and realized I can just make the board bigger so I increased the height 5mm and width 3mm and put the traces on the extra space. I also routed the charge LED, which was the last open net. All that's left now is decor :)

![finished routing](images/routing_finished.png)

**Total time spent: 2h**

## December 8, 2026: LEDs, silkscreen, and big repositions

After thinking I finished the routing, I moved on to considering how I would decorate this boards silkscreen. This made me realize the cat face with all the components on the front is really ugly and there is no way I can properly decorate with all the electronic parts unnecessarily on the front. I heavily considered if the time to reroute is worth the aesthetic difference and whether having electronics on the front would look cooler. After much delibaration I decided to move every non interactive component to the back of the board taking inspiration from my technova hacker badges which only have the switches and OLED on the front.

I also decided to add LEDs, but I was out of ESP32 pins so I got rid of the screen reset line since lighting up is much better pin value.

![back layout](images/back_layout.png)

![leds schematic](images/leds_schematic.png)

**Total time spent: 1h 30m**

## December 8, 2026: Moved components to the back and re-routed

Moving all the parts to the back broke a whole ton of traces so I had to reroute a lot from the front to back. Long session today but it was still faster than the first time. The ESP32 fanout was the hardest part since the buses kept crossing each other, so I reassigned the GPIOs so each bus comes out of the module in the same order as where they're going (except USB D+/D-, IO0, EN and the strapping pins).

I also removed the pull ups R4 and R14 because they were boxed in by power traces (I'll add them in the firmware later) and I added another LED and routed them around the edge of the board!

![esp32 pin map](images/esp32_pinmap.png)

After the routing I cleaned up the front since the face is exposed copper, moved the power switch line to the back, and poured ground on both layers with stitching vias

![rerouted board](images/rerouted.png)

**Total time spent: 4h**

## December 9, 2026: LED Matrix and better speaker

I saw a cool LED matrix PCB someone posted and realized this would be cool to have with music too. I added an IS31FL3731 to run 144 LEDs. I have absolutely no space to fit all of this along with the cat face so I replaced the face with the matrix. The matrix is on the existing I2C bus, so it doesn't use any new ESP32 pins (I don't have anymore), and it runs off the 5V rail.

I also replaced the up/down arrow key idea with a joystick controller instead as I realized thats much more compact and intuitive (not sure how I didn't think of that before).

![matrix schematic](images/matrix_schematic.png)

I checked 2cm speakers I could plug into the board and realized I wouldn't want to listen to music from any of them, so I replaced the speakers with a Tectonic TEBM28C10 speaker and added 1mm grille holes and moved the microSD slot, reset and boot buttons to the back

![matrix layout](images/matrix_layout.png)

**Total time spent: 2h**

## December 9, 2026: joystick and LED routing

I added an Alps SKRHABE010 5 way switch next to the prev key and got rid of the two extra arrow keys so I didn't need any more ESP32 pins.

The matrix went where the USB power parts were so I had to move those then I charlieplexed the IS31FL3731. Each LED column changes which line it uses partway down, which made it confusing at first but I turned all the LEDs sideways so each rows anode line could run straight across on the front and put via next to every cathode to put the columns on the back. The columns split where they switch lines, so half of it jogs over to the row below.

![matrix routing](images/matrix_routing.png)

**Total time spent: 3h**

## December 9, 2026: upgrade to 4 layer board to finish routing

When I was searching about charlieplexing my LEDs, my untrusty friend google ai overview told me to use a 4-layer board for that many leds. Unfortunately I did not listen because I didn't want to go through the hassle. However, trying to route the remaining parts, I realized google ai overview is infinitely more wise than I am and switched to a 4 layer board to finish the routing.

In1 is a solid ground plane and In2 is a 5V plane that I also run signals through when there isn't room on the outside layers. The SD lines were the hardest part since the card slot ended up boxed in by a loop of traces on the inner layer, so they had to be routed between layers to get across it. The USB-C CC1 pin and the SD pull up were too tight to get out of normally, so I gave them short stubs and a via.

Some of the new traces cut ground pads off from the pour, so I added short stubs and vias to connect them to ground

Components changed:

- Display and microSD: SPI, SD and LCD control lines
- Audio: I2S to the amp and DAC
- Controls: keys, knob and joystick
- USB-C power: moved components, CC, VBUS and D+/D- lines
- Power rails: +3V3 and +5V, VBAT, battery and the power switch
- Matrix driver: I2C and +5V to the IS31FL3731

![4 layer routing](images/4layer_routing.png)

![4 layer routing flipped](images/4layer_routing_flipped.png)

**Total time spent: 3h 30m**

## December 10, 2026: making bom and cutting bom cost

I had been adding things to the BoM while making the schematic but I gave up somewhere on the way so I went back and found the parts for everything that was missing.

Trying to finish the bom made me realize it would be way too expensive, so I made some changes:

- JLC assembly on only back instead of back and front (remove leds surrounding the cat and simplified led matrix to 0603 leds in a 12x7 matrix)
- swapped ESP32 models, found cheaper aliexpress models for screen, lipo, and connectors
- removed FUSB302 USB-PD chip, the TPS2069C and its MOSFET
- moved usb c charger to the back so i could balance out the front parts to look more symmetric

![bom spreadsheet](images/bom_sheet.png)

**Total time spent: 2h 30m**

## December 10, 2026: Case CADding

I wasn't sure whether or not to add a case for this but decided to just make one since it's not much more work. I made a basic open top case for the board to sit on so the components on the back are all contained. I used the board outline, added 4 posts for M2.5 screws, holes for USB-C, power, and the microSD, and notches to remove the board.

![case in FreeCAD](images/case_freecad.png)

**Total time spent: 1h 30m**

## December 25, 2026: Silkscreen decor

A long break for exams and now I'm in China but I've had some time to work on it. The board was looking much to blank so I added some silkscreen decor. I originally wanted an aquatic theme but after a lot of tweaking I went with the current mix of fish / soundwave visualizer / water decor. I had to make the board a bit bigger to have enough thickness in the wave lines.

![silkscreen art](images/silkscreen_art.png)
![board with the silkscreen](images/silkscreen_board.png)

**Total time spent: 3h**

## December 25, 2026: Upsized case and firmware for main features

Sized up the case for the new pcb

![upsized case](images/case_upsized.png)

I also wrote the main features for the player in Arduino so I can upload mp3 files from my laptop, play songs and skip forwards / backwards. I referenced [Espressif's USB upload example](https://github.com/espressif/arduino-esp32/blob/master/libraries/SD_MMC/examples/SD2USBMSC/SD2USBMSC.ino) for the code but rewritten to fit the player

![usb upload code](images/firmware_usb_upload.png)

Once I have the pcb to test on I'll add screen and led graphics but this is all I need for now

**Total time spent: 2h**

## December 28, 2026: Polishing

Last things before submission, I got usb-c headphones so I brought back headphone functionality I got rid of earlier to save costs. I also switched to a cheaper speaker Dayton CE32A-4 and made the case deeper to make space.

I finally wrote up the readme and organized the github repo for submission

![readme](images/readme.png)

**Total time spent: 2h**

## December 28, 2026: Added cap and LED matrix code

I wanted the joystick to be nicer to use (it's an Alps 5 way nav switch so the stick is tiny), so I made a cap for it in FreeCad. It's 9mm wide and 12mm tall and a cross cut into the top for more grip. The stem has a slot in it to slide onto the actual switch.

![joystick cap](images/joystick_cap.png)

I also wrote some code for the LED matrix to have eyes for the cat. I drew the eyes as text, where # is a bright LED, + is a dim one and . is off. Every 4 seconds everything except the middle row turns off to simulate blinking.

![matrix eyes](images/matrix_eyes.png)

**Total time spent: 1h 30m**

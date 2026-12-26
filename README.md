# Water Can Scale

Tells you when to order the next 20 litre can of drinking water. A flat platform weighs the can that stands on it, and a small unit on the wall sends the result by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway. The receiver can pass it on to [Boodskap](https://boodskap.io), an IoT platform.

![A 20 litre can on the platform, with the wall unit beside it](docs/images/in_use.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!IMPORTANT]
> This is a proof of concept that a company can take and [make into a product](#to-make-this-a-product). The program compiles and its calculations are tested on a computer, and the platform's strength has been simulated. Nothing has been printed, wired or run on real boards yet, and the circuit board has not been made. Have someone qualified check the design and the battery wiring before you use it.

## What it does

- **Water left** in percent and litres, and the **days** it will last. It learns how much your home drinks in a day.
- **Time to refill:** a warning on the receiver when less than 4 litres are left. You choose the amount.
- **No false alarms from pouring.** A sudden change is looked at once more, 2 minutes later, before it counts.
- **Changing the can needs no button.** The next reading simply finds a full one.
- **Works with a hand pump, an electric pump or a small dispenser,** if it stands flat on the platform.
- **Long battery life, and easy charging.** The battery pack snaps out and charges from any USB-A charger with a USB-C cable.
- **Home receiver or LoRaWAN,** and you can switch it later without opening it.

There is no solar panel, because a kitchen is too dark for it.

```mermaid
flowchart LR
  A[Platform with four load cells] -- thin cable --> W[Wall unit]
  W -- LoRa --> R[Home receiver]
  W -- LoRaWAN --> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[How it fits together](#how-it-fits-together) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery life](#battery-life) · [Limits and cautions](#limits-and-cautions) · [Other sizes](#other-sizes) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the scale in use: a 20 litre can on the platform, with the wall unit beside it](docs/images/cutaway.png)

The wall unit is drawn without its lid here. The platform from below, taken apart:

![Exploded view of the platform with every part named](docs/images/exploded.png)

And the wall unit with its snap-out battery pack:

![Exploded view of the wall unit with its parts named](docs/images/exploded_wall_unit.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and the cables, screws and magnetic contacts are left out.

## Parts and cost

About **₹2,620** for the electronics and the battery, plus about ₹1,200 for the printed parts and screws, before delivery. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors. These are prices from Indian shops, seen in December 2026 for the [LPG Scale](https://github.com/boodskap/lpg-scale), which uses the same electronics. The ones marked "est." are our estimates. Check price and stock before you order.

| Part | Qty | About ₹ |
|---|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| 50 kg half-bridge load cell, 34 × 34 mm, three wires ([DNA Technology](https://www.dnatechindia.com/50-kg-half-bridge-load-cell-weight-sensor-strain-gauge-india.html), or [Robocraze](https://robocraze.com/products/50kg-load-cell)) | 4 | 384 |
| HX711 load cell amplifier board ([ibots](https://ibots.in/?p=23808)) | 1 | 62 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 1 | 339 |
| TP4056 charger board, USB-C, with protection ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 1 | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 1 | 149 |
| Push button PBS-110, normally open, 7 mm thread ([FlyRobo](https://www.flyrobo.in/pbs-110-push-button-switch-press-through-green)) | 1 | 29 |
| 4-core shielded signal cable, up to 5.5 mm thick, 3 m | 1 | 120 (est.) |
| PETG filament, about 1.1 kg, so two 1 kg spools | | 1,100 (est.) |
| Screws: M2.5 × 8 mm pan head (3), M2.5 × 8 mm countersunk (4), M2.5 × 10 mm pan head (8, for the corner stops) | | 50 (est.) |
| Wall screws with plugs: 4 mm pan head (2), 3.5 mm countersunk (2) | | 20 (est.) |
| Only for the [circuit board](#circuit-board): M2 × 5 mm screws (3). The board and its small parts are not in the total | | 10 (est.) |
| Neutral-cure silicone, cable ties, heat-shrink | | 50 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

You also need a soldering iron and a multimeter.

## Printing

> [!WARNING]
> **Do not print or use a platform file from before 22:45 India time on 25 December 2026.** That platform measures 25.5 mm from top to bottom, and a stricter simulation found it too weak for a can that stands for years in a hot kitchen. The present one measures 34.5 mm.
>
> **Do not print or use a battery pack, pack cover, case or lid from before 23:45 that evening** either, and don't mix old and new ones. The pack's shell had no holes for the cover's screws, its latch was too weak against a pull, and the case could crack on two wall screws. It now has four, and posts for the circuit board. In simulation at 40 °C, a 20 N pull on the pack or the lid gives a factor of 2.1 or more. The feet and corner stops have not changed.

**Measure first.** Print [`00_fit_gauge_print_first.stl`](hardware/stl/00_fit_gauge_print_first.stl): a load cell should drop into the square, and the button's thread into the round hole. Then measure your can. We took 274 mm across for a 20 litre can, which is a guess: the sellers' pages we saw do not state it.

| File | Copies | Settings |
|---|---|---|
| `platform` | 1 | 5 walls, **100% infill**. It fills a 256 mm bed and uses about 960 g, so start with a full 1 kg spool and expect a very long print |
| `foot_print_4` | 4 | solid |
| `corner_stop_print_4_optional` | 4 | solid. Only for a round can that stands on the platform itself |
| `case`, `lid`, `pack_shell`, `pack_cover` | 1 each | 4 walls, 25 to 30% infill |

PETG, 0.4 mm nozzle, 0.2 mm layers, no supports. Do not use PLA or ASA for the platform: under a load that stays for years they keep less of their strength than PETG. The STL files already lie the right way up, the platform with its top on the bed. The two 3MF files hold all parts on plates for a 256 mm bed.

If something differs, change `cell`, `cell_h` or `size` in [`platform.part.txt`](hardware/source/platform.part.txt), or `can_d` in [`stop.part.txt`](hardware/source/stop.part.txt). The source files are in the Partdown language of Claude's 3D Builds. For other CAD programs there is [a STEP file](hardware/water_can_scale.step).

![The platform from below, with the load cells in their pockets](docs/images/platform_from_below.png)

## Wiring

Also as [a PDF](docs/wiring.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Load cell 1 white | Load cell 2 white |
| Load cell 2 black | Load cell 3 black |
| Load cell 3 white | Load cell 4 white |
| Load cell 4 black | Load cell 1 black |
| Load cell 1 red | HX711 E+ |
| Load cell 2 red | HX711 A+ |
| Load cell 4 red | HX711 A− |
| Load cell 3 red | HX711 E− |
| Cable shield | HX711 E−, in the wall unit only |
| HX711 VCC, GND, DT, SCK | XIAO 3V3, GND, D6, D7 |
| Push button | XIAO D0 and GND |
| Cell + and − | TP4056 B+ and B− |
| TP4056 OUT+ and OUT− | Contacts in the pack's cover |
| Contacts in the case | XIAO BAT+ and BAT− pads |

- The load cells are numbered around the platform, not across it.
- **Wire colours differ between makers.** Measure each cell: the pair with the highest resistance is "white" and "black", and the third wire is "red". If the weight does not rise evenly at all four corners, white and black are swapped on one cell.
- On some HX711 boards E− is not joined to GND. Check with a meter, and join them if needed.
- Before you glue the magnetic contacts, check that plus meets plus and that the halves attract each other.
- The BAT pads are under the XIAO. Solder them before the radio board covers them.
- **Cut the XIAO's D0 pin before you join the two boards.** The radio board has its own button and a 10 kΩ resistor on D0. Cut that one pin flush with its black strip, so that it cannot enter the radio board, and solder the button's wire to D0 on the XIAO itself. D0 is the first pin on the left with the USB socket at the top.
- **Check the cut** with a meter, with no battery and no USB connected: there must not be about 10 kΩ between D0 and 3V3. The program turns on the XIAO's own pull-up for the button.

## Circuit board

The pictures of the board are [at the top of this page](#water-can-scale).

The board replaces the wiring inside the case. The radio boards are the same bought ones, and the program does not change. The wiring above still works if you would rather build by hand. The radio boards are simplified in the pictures.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/water_can_scale_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the wiring above**

- The HX711 chip is on the board, so you don't need the bought HX711 board. The board gives the load cells about 3.1 V.
- D0 is not joined to the radio board, so **you don't cut the XIAO's D0 pin.** Never plug the radio board straight onto the XIAO here.
- A transistor protects the XIAO if the battery is connected the wrong way round. Check with a meter all the same.
- The four load cells are still joined to each other under the platform, as in the table above. The battery pack is the same too.

| Plug | Pins |
|---|---|
| J1 BATTERY, JST PH 2-pin | + and − from the contacts in the case |
| J2 LOAD CELLS, JST XH 5-pin | E−, A−, A+, E+ and SH, the cable's shield. Connect the shield at this end only |
| J3 BUTTON, JST XH 2-pin | The push button, either way round |

**Files,** in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, a STEP model, and in [`fabrication`](hardware/pcb/fabrication) the Gerber files for the board maker, the parts list, the placement file, the [schematic](hardware/pcb/fabrication/water_can_scale_schematic.pdf) and the assembly drawing. `board.py` is the short description that the project was made from.

**To order:** upload `water_can_scale_gerbers.zip`. Choose 2 layers, 1.6 mm and a lead-free finish. The shop part numbers in the parts list are empty, because we could not check them. Compare the SS8550's pins with its data sheet (1 base, 2 emitter, 3 collector here), and measure your radio kit first: the height of its sockets, 8.5 mm, is our estimate.

**To build it**

1. Solder the small parts, or have the board maker do it, then the three sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, straight down. Put the XIAO on with the wires through the two inner holes, plus to plus. Solder its 14 pins and then the two wires. Cut everything under the board to 2 mm or less.
3. Solder two rows of 7 pins for the radio board. Plug it on **face down, with its button at the end marked BUTTON.** The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB first, without the battery, and load the program. Then unplug USB, check the battery's polarity with a meter and plug it in.
6. Screw the board onto the three posts in the case with M2 × 5 mm screws. **Longer ones go through the back of the case.** The wall screws go in before the board.

## Loading the firmware

The program loads from the Arduino IDE over USB-C, with the lid off. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/water_can_scale`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

## Assembly

1. Test the electronics on the table first.
2. Turn the platform over. Lead each load cell's three wires through the windows in the ribs to the middle, then set the cell into its pocket with its bump facing you. Put it in the middle of the pocket, which leaves about 1 mm all round. Its rim rests on the flat seat, and its middle must stay free to bend. Hold it with a dab of neutral-cure silicone at the corners.
3. Stick a foot to each bump with a drop of silicone. The foot must not touch the walls of the pocket.
4. Lead the cable in through the window in the edge. Join the wires in the middle and cover every joint with heat-shrink. Pull a cable tie tight around the cable, just inside the first rib, so that a tug does not reach the joints. Fix the wires with dabs of silicone so that nothing hangs down to the floor.
5. For a round can, screw the four corner stops on with the M2.5 × 10 screws.

![The wall unit with its lid off](docs/images/wall_unit_open.png)

6. Build the battery pack: cell, charger board and contacts in the shell, then the cover with three screws.
7. Screw the empty case to the wall or to the side of a cupboard with **all four screws**, and the cable's hole facing down: two 4 mm pan head screws behind the pack, and two 3.5 mm countersunk ones at the ends of the lower bay. Two screws alone are not enough. The push button hides one of them, so do this first. Choose a place above any splashes, not under a tap.
8. Put in the push button. Then fit the circuit board on its three posts, or the hand-wired HX711 board and radio with double-sided foam tape. Lay the antenna along the inside of the outer wall. Lead the cable in from below and tie it inside. Put the lid on, then snap in the pack.

**To take the pack out,** press the button at its end toward the pack and lift that end.

## Setting it up

Set up the [receiver](https://github.com/boodskap/lora-receiver) first. The scale gets its own card on the receiver's web page.

1. **Set the zero.** Leave on the platform what always stays there, such as an empty dispenser, but no can. Hold the button until the light turns green, about 5 seconds, and let go. Two green blinks mean that it worked.
2. **Tell it what a full can weighs.** On the card's settings, *Weight of a full one* starts at 20700 g and *Weight of the empty container* at 700 g. These are rough figures. Weigh yours on a bathroom scale if you can, with the pump if it stays on the can. Then press the button until its light comes on, so that the scale fetches them.
3. **Calibrate.** Lower a **full, new** can gently onto the middle of the platform. Hold the button until the light turns green again, and let go. Four green blinks mean that it worked.
4. If you like, change *Refill when less than this is left*. 4000 g is 4 litres. Choose what your home drinks until the delivery comes.

Five red blinks mean that it did not work: the can moved, a wire is loose, or the can was not full. The light shines through the lid, above the radio. After any press, the light can take 2 seconds to come on.

After that there is nothing to do. A short press of the button makes the scale report at once. To start all over, or if you put another dispenser on it, take the can off and hold the button for 15 seconds until the light turns red.

| Name | Meaning |
|---|---|
| `level_percent` | 100 for a full can |
| `refill` | True when less is left than you set |
| `days_left` | Water left divided by what you use in a day |
| `volume_litres` | Water left, in whole litres |
| `weight_kg` | All that stands on the scale, above its zero |
| `battery_mv`, `battery_low` | Its battery |

The first four are left out while no can stands on it. The scale reports every hour, which you can change (`period_s`). The days left start from 4 litres a day and become your home's own figure over the first week or two.

## Using a LoRaWAN gateway

You need a gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Connect the scale by USB and open the Arduino IDE's Serial Monitor, with line ending "New Line". Type `show` to see its DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4. Then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
   Close the Serial Monitor, and it restarts and joins. `help` lists all commands.
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. Settings can be sent as JSON, such as `{"refill_g": 6000}` or `{"period_minutes": 120}`. `{"link": "receiver"}` moves it back to the home receiver.

## Battery life

Our estimate is **a year or more, and about two years at best** from one charge, with a reading every hour. It is worked out, not measured: about 0.4 mAh a day asleep, 0.4 mAh for the 24 reports, 0.1 mAh for the pack's own electronics, and about 1.2 mAh that the cell loses by itself, from about 1500 usable mAh. A weak radio link uses more. The receiver says when the pack needs charging.

## Limits and cautions

- **Strength.** All of this is simulated, for a solid PETG platform at 40 °C, and nothing has been load tested. We aimed for a factor of at least 2. With 30 kg on it for 10 years the factor is about 2.4. A 21 kg can that lands off centre, counted at twice its weight, gives about 3.4. A 90 kg person stepping on it gives about 2.8, but a poor print could break at once, so **do not stand on it.** The figures for heat and years together are extrapolated by the simulation tool. After years the middle may sag by about 1.5 mm, and the ribs are 2.5 mm above the floor. Look at the plastic now and then, and replace it if you see a crack. Keep it away from a stove and out of the sun.
- **It can tip.** Set the can down in the middle, not on an edge. By our calculation a full can on the platform tips at about 20 degrees, compared with about 31 on the floor. A tall dispenser tips much sooner. Use the platform on a firm, flat floor or a strong low table, against a wall, and out of reach of small children. A full can weighs more than 20 kg and can injure someone.
- **Do not put it under a stand on legs** unless all the legs stand well inside the platform.
- **Lift a full can with two people,** or with your knees bent.
- **Accuracy.** Expect about 0.2 to 0.3 kg, which is a cup or two. These load cells drift with temperature and under a constant load. If an empty platform no longer reads close to 0, set the zero again.
- **Water.** The top is closed, so drips run off outside the load cells. The cells are open below, 2.5 mm above the floor. Do not let water stand there, and keep the wall unit dry.
- **Battery.** Charge the pack where you can see it, on a hard surface, at room temperature and away from water. Do not use a swollen, dented or unprotected cell. Do not carry a loose pack with keys or coins, because its contacts are live. Some of these charger boards do not charge from a USB-C to USB-C cable.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- It says how much water is left, not whether it is clean.

## Other sizes

The same scale can weigh other things.

- **Platform:** change `size` in [`platform.part.txt`](hardware/source/platform.part.txt), from 150 to 250 mm. Pockets, ribs and feet follow. Leave the corner stops off. Check the strength again for heavier loads.
- **Program:** change the settings and the five numbers below them in [`config.h`](firmware/water_can_scale/config.h). `container_math.h` and `load_cells.h` stay as they are.
- **Load cells:** four 50 kg cells suit loads from about 5 to 30 kg. For a bowl or a jar, use cells for a smaller load, because an error of 0.2 kg would be too much.

## Packaging

![The open box from above, with the water can scale and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 405 x 400 x 90 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** everything on real hardware. Start with the load cells' size, the fit of the snap-out pack, the current while asleep, the radio range from a kitchen, and the drift over some weeks with a full can on it.

**What to improve**

- Mould the platform or make it from sheet metal. It is the largest and slowest part to print, and the weakest when printed badly.
- Use load cells with a data sheet, and correct for temperature. Seal them and the joints against water.
- Go from the present carrier board to one board with its own certified radio module, processor and charger, and use a rated connector in place of the magnetic contacts.
- Give each unit its own key at the factory. One shared `LINK_KEY` is only for a prototype.
- Add an update over the radio, and a test jig that sets the zero and calibrates each unit.
- Test with the cans, pumps and dispensers that people really have, for tipping, drops, spills and thousands of can changes.

**Standards and approvals to look at in India.** This is a list to start from, not legal advice.

- Radio: equipment type approval (ETA) from the Wireless Planning and Coordination wing, for the 865 to 868 MHz band.
- Weighing: the [Legal Metrology (Approval of Models) Rules, 2011](https://consumeraffairs.nic.in/organisation-and-units/division/legal-metrology/revised-procedure-for-model-approvals). Ask the department whether a household level indicator counts as a weighing instrument. This one must not be used to sell anything by weight.
- Battery: IS 16046 (IEC 62133) for the cell and pack, and UN 38.3 for sending it.
- Electrical safety, electromagnetic compatibility, protection against water (IP rating), and the rules for electronic and battery waste.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/water_can_scale`](firmware/water_can_scale) | The program. `water_can_scale.ino`, `container_math.h` and `load_cells.h` are about the scale. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF, STEP and source files, and the circuit board in [`pcb`](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.

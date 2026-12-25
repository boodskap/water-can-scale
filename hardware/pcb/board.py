"""Water can scale board for the shared indoor case. x and y are the case's own (as in case.part.txt)."""
import boardkit
from boardkit import Board, kids, bare, run

# KiCad's check can't know that the HX711 makes its own analog supply through Q2, so its AVDD pin counts as passive
kicad_symbol = boardkit.symbol
def symbol(lib_id):
    s = kicad_symbol(lib_id)
    if lib_id == "Analog_ADC:HX711":
        for unit in kids(s, "symbol"):
            for pin in kids(unit, "pin"):
                if bare(kids(pin, "number")[0][1]) == "3": pin[1] = "passive"
    return s
boardkit.symbol = symbol

b = Board("water_can_scale", "Water can scale board",
          outline=[(-32, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 70.7), (-32, 70.7)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          notes=["Pins as in load_cells.h and water_can_scale.ino: D0 button, D6 HX711 data, D7 HX711 clock (HIGH = asleep).",
                 "Load cell supply: 1.25 V x (12 k + 8.2 k) / 8.2 k = 3.1 V."])
# The XIAO is on the right, under the lid's thin window for its light
b.core(xiao=(23.1, 57.0), wio=(4.5, 57.0), rot=180, d0="BUTTON", d6="HX_DATA", d7="HX_CLOCK")
b.battery(plug=(-29.2, 48.0), fet=(0.8, 64.2), res=(5.6, 64.2))
b.radio_caps(c10u=(0.8, 60.4), c100n=(5.6, 60.4))
B = "Load cells and their amplifier"
b.jst("J2", "XH", 5, "LOAD CELLS", {1: "GND", 2: "CELL_A-", 3: "CELL_A+", 4: "CELL_E+", 5: "GND"}, (-29.0, 66.3), 0, {1: "E-", 2: "A-", 3: "A+", 4: "E+", 5: "SH"}, B)
b.add("U3", "Analog_ADC:HX711", "Package_SO:SOIC-16_3.9x9.9mm_P1.27mm", "HX711",
      {1: "+3V3", 2: "HX_BASE", 3: "CELL_E+", 4: "HX_FB", 5: "GND", 6: "HX_VBG", 7: "HX_IN-", 8: "HX_IN+", 9: "GND", 10: "GND",
       11: "HX_CLOCK", 12: "HX_DATA", 13: None, 14: "GND", 15: "GND", 16: "+3V3"}, (-11.4, 55.6), 0, "HX711", "Load cell amplifier, SOP-16", B)
b.add("Q2", "Transistor_BJT:SS8550", "Package_TO_SOT_SMD:SOT-23", "SS8550", {1: "HX_BASE", 2: "+3V3", 3: "CELL_E+"}, (-17.4, 55.2), 0, "SS8550", "PNP transistor, SOT-23, pins 1 B, 2 E, 3 C", B)
b.cap("C3", "10uF", {1: "+3V3", 2: "GND"}, (-10.6, 63.6), 0, "0805", "X5R 10 V", B)
b.cap("C4", "10uF", {1: "CELL_E+", 2: "GND"}, (-22.4, 54.9), 90, "0805", "X5R 10 V", B)
b.res("R2", "12k", {1: "CELL_E+", 2: "HX_FB"}, (-17.8, 52.0), 0, block=B)
b.res("R3", "8.2k", {1: "HX_FB", 2: "GND"}, (-17.8, 49.8), 0, block=B)
b.cap("C5", "100nF", {1: "HX_VBG", 2: "GND"}, (-22.4, 51.0), 90, block=B)
b.res("R4", "100", {1: "CELL_A+", 2: "HX_IN+"}, (-26.0, 58.0), 90, block=B)
b.res("R5", "100", {1: "CELL_A-", 2: "HX_IN-"}, (-28.8, 58.0), 90, block=B)
b.cap("C6", "100nF", {1: "HX_IN-", 2: "HX_IN+"}, (-27.4, 54.2), 0, block=B)
b.cap("C7", "100nF", {1: "+3V3", 2: "GND"}, (-6.7, 62.2), 90, block=B)
B = "Push button"
b.jst("J3", "XH", 2, "BUTTON", {1: "BUTTON_IN", 2: "GND"}, (-14.8, 45.6), 0, None, B)
b.res("R6", "1k", {1: "BUTTON", 2: "BUTTON_IN"}, (-7.0, 46.2), 0, block=B)
run(b)

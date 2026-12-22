# ESP32-WROOM-32 + 1.9" ST7789 (170x320)

Display-only wiring reference for a common SPI ST7789 module.
This example is separate from the main board definitions.

## Common SPI wiring

| Display label | ESP32-WROOM-32 | Purpose |
|---|---:|---|
| VCC | 3V3 | 3.3 V power |
| GND | GND | Ground |
| SCL / SCK / CLK | GPIO18 | SPI clock |
| SDA / MOSI / DIN | GPIO23 | SPI data from ESP32 |
| RES / RST | GPIO5 | Display reset |
| DC / A0 | GPIO16 | Data/command select |
| CS | GPIO17 | Chip select |
| BL / LED | 3V3 | Backlight always on (or GPIO32 through a suitable driver) |

**Important:** ST7789 is normally SPI, not I²C. On this display, labels SCL
and SDA usually mean SPI clock and MOSI data; they are not I²C SCL/SDA.
Do not connect them to GPIO21/GPIO22 unless the module documentation
specifically identifies an I²C interface.

## TFT_eSPI setup

Configure TFT_eSPI for:
- Driver: ST7789
- Width: 170
- Height: 320
- MOSI: 23
- SCLK: 18
- CS: 17
- DC: 16
- RST: 5
- Backlight: 32 (if controlled by GPIO); otherwise connect BL as the module requires.

The exact CS, DC, RST, and backlight pins depend on the actual module.
Some ST7789 boards omit CS or have reset/backlight wired permanently.
Check the labels on your display before wiring.

## Power and connection cautions

- Use 3.3 V logic. Do not feed 5 V logic signals into ESP32 GPIO pins.
- Connect GND and make sure the display and ESP32 share ground.
- Do not assume VCC accepts 5 V; use 3.3 V unless the module documentation says otherwise.
- If the display has a ribbon cable or unpopulated pads, it needs a matching connector
  or adapter. Do not force wires into pads.

## Demo source

See interface.cpp in this folder. It only initializes the display and draws
a simple menu. It is not integrated into the main firmware.

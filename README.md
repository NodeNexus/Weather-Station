# Weather station

Temperature, humidity and air pressure, plus the thing that hints at tomorrow: where the pressure is heading.

**[Try it in your browser](https://nodenexus.github.io/Weather-Station/)**

[![Weather station, shown in its browser demo](https://nodenexus.github.io/Weather-Station/preview.png)](https://nodenexus.github.io/Weather-Station/)

## What it does

- Alternates between temperature with humidity, and pressure with its trend.
- Follows the pressure over three hours: rising means clearing, falling means unrest.
- Converts pressure to sea level, so it matches the forecast.
- Prints CSV over USB.

## Parts

- Arduino Uno
- BME280 module that accepts 5 V
- 16×2 LCD with I²C adapter

## Wiring

| Part | Pin | Board | Note |
|---|---|---|---|
| BME280 | SDA | A4 | shared with the display |
| BME280 | SCL | A5 | shared with the display |
| LCD | SDA | A4 |  |
| LCD | SCL | A5 |  |

Both to 5 V and GND. The bare BME280 is a 3.3 V part, so use a module with its own regulator and level shifter.

## Build it

1. Set `ALTITUDE_M` to your height above sea level.
2. Open `WeatherStation.ino` in the Arduino IDE, choose the board **Arduino Uno** and upload.
3. If the screen stays blank, change its address in the sketch from `0x27` to `0x3F`.

Libraries, from the Arduino Library Manager: Adafruit BME280 Library 2.3.0, Adafruit Unified Sensor 1.2.0, Adafruit BusIO 1.17.4, LiquidCrystal I2C 1.1.2.

## Settings

At the top of `WeatherStation.ino`:

| Setting | Default | What it does |
|---|---|---|
| `ALTITUDE_M` | 310 | Your height above sea level in metres. |
| `PAGE_MS` | 4000 | How long each page is shown. |

## Tested

The sketch compiles for the **Arduino Uno** (arduino:avr 1.8.8), and GitHub compiles it again on every push. The code was rewritten in December 2026 and has not run on a real board since. Check the wiring and try it without a load first.

## Good to know

- The trend needs one hour before it says anything, and three for the full picture.
- It is a hint from one number, not a forecast.

## Licence

[MIT](LICENSE)

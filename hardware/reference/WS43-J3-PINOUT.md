# ws43 — J3, the 40-pin back header

The pinout of the header on the back of the Waveshare
ESP32-P4-WIFI6-Touch-LCD-4.3, which the PoE backbox board plugs onto. It is
fixed by Waveshare. This table was taken from the J3 block of Waveshare's
published schematic
([waveshareteam/ESP32-P4-WIFI6-Touch-LCD-4.3](https://github.com/waveshareteam/ESP32-P4-WIFI6-Touch-LCD-4.3))
and checked against the silkscreen on the board.

The layout is a **mirrored Raspberry Pi header**: power and ground are where a
Pi has them, but the odd and even rows are swapped, so pin 1 is 5 V and pin 2 is
3V3. Pin 1 is at the end of the odd row nearest the RTC cell; the two adjacent
5 V pins (1 and 3) identify it.

| Odd pin | Net | Even pin | Net |
|--:|---|--:|---|
| 1 | **5V** | 2 | **3V3** |
| 3 | **5V** | 4 | GPIO7 (SDA) |
| 5 | GND | 6 | GPIO8 (SCL) |
| 7 | GPIO37 | 8 | GPIO2 |
| 9 | GPIO38 | 10 | GND |
| 11 | GPIO5 | 12 | GPIO3 |
| 13 | GND | 14 | GPIO4 |
| 15 | GPIO21 | 16 | **GPIO28 · RMII CRS_DV** |
| 17 | GPIO22 | 18 | 3V3 |
| 19 | GND | 20 | **GPIO29 · RMII RXD0** |
| 21 | GPIO24 (USB FS D−) | 22 | **GPIO30 · RMII RXD1** |
| 23 | GPIO25 (USB FS D+) | 24 | **GPIO31 · RMII MDC** |
| 25 | USBD_N (P4 HS USB) | 26 | GND |
| 27 | USBD_P (P4 HS USB) | 28 | **GPIO34 · RMII TXD0** |
| 29 | GND | 30 | **GPIO35 · RMII TXD1** |
| 31 | GPIO32 | 32 | **GPIO49 · RMII TX_EN** |
| 33 | GND | 34 | **GPIO50 · RMII REF_CLK (50 MHz, PHY → P4)** |
| 35 | GPIO46 | 36 | **GPIO51 · PHY nRST** |
| 37 | GPIO47 | 38 | **GPIO52 · RMII MDIO** |
| 39 | GPIO48 (halo LED data) | 40 | GND |

## Notes

- Every Ethernet (RMII) signal is on the even row, pins 16 to 38, so the backbox
  board routes one row plus power.
- The header's 5 V pins are a power input: Waveshare fits a TVS diode on that
  rail at J3. The backbox board powers the panel through them.
- Pins 25 and 27 are the ESP32-P4's high-speed USB pair, shared with the panel's
  own USB-C data. Do not use them.
- GPIO24 and GPIO25 double as the full-speed USB-Serial-JTAG channel.
- None of the RMII pins collide with pins the firmware uses on the panel itself;
  see the ws43 block in [`firmware-idf/main/board.h`](../../firmware-idf/main/board.h).

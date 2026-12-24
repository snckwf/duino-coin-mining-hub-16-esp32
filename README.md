# Duino-Coin mining hub with 16 ESP32 boards, TFT display and 3D printed enclosure

> 📖 **Full article with step-by-step explanations (in Italian):**  
> **[Hub Duino-Coin con 16 ESP32 - www.emgi.it](https://www.emgi.it/2026/12/24/hub-duino-coin-16-esp32/)**
>
> More electronics, Arduino, ESP32, Home Assistant and 3D printing projects at **[www.emgi.it](https://www.emgi.it)**

![Duino-Coin mining hub with 16 ESP32](images/cover.png)

An enclosure for **16 ESP32 boards mining Duino-Coin**: one mains cable, two fans, a volt-ammeter and a display with the wallet balance. About 374×120×164 mm, closed by 39 M3 screws and captive nuts, no heat-set inserts.

## What it does

- **16 ESP32 boards** mining on their own, no PC needed
- boards numbered **1 to 16+** on the front, with the same names in the wallet (Hub-01 to Hub-16)
- board **16+** drives a **2.01" TFT** with wallet balance, hashrate, accepted shares, yield, ping and uptime
- **volt-ammeter** for total voltage and current
- **two 80 mm fans** and vents in base and lid
- the 230 V contacts of socket and switch sit under a **mains cover**

![Back view](images/back.png)

## Step-by-step guides

| Guide | English | Italian |
|---|---|---|
| Assembly | [PDF](docs/assembly_guide_en.pdf) · [HTML](docs/assembly_guide_en.html) | [PDF](docs/guida_montaggio_hub.pdf) · [HTML](docs/guida_montaggio_hub.html) |
| Wiring | [PDF](docs/wiring_guide_en.pdf) · [HTML](docs/wiring_guide_en.html) | [PDF](docs/guida_cablaggio_hub.pdf) · [HTML](docs/guida_cablaggio_hub.html) |
| Account, firmware and wallet | [PDF](docs/firmware_wallet_guide_en.pdf) · [HTML](docs/firmware_wallet_guide_en.html) | [PDF](docs/guida_firmware_wallet.pdf) · [HTML](docs/guida_firmware_wallet.html) |

## Hardware

| Part | Qty | Notes |
|---|---|---|
| ESP32, 30 pins, USB-C | 16 | 51×28 mm board, holes 47.4×23.8 mm apart |
| 2.01" IPS TFT, 240×296, SPI | 1 | JD9853 controller, 50.8×35.05 mm board |
| 5 V 10 A power supply | 1 | for example Mean Well LRS-50-5, 99×82×30 mm |
| 100 V 10 A volt-ammeter | 1 | 47.4×27.4 mm cut-out |
| 80×80×10 fan | 2 | powered at 5 V |
| Perfboard 80×20 mm | 1 | 2 rows of 20 pins and 2 terminals |
| 230 V panel socket + T2A fuse | 1 | 29×20 mm cut-out, screws 41 mm apart |
| KCD1-101 switch | 1 | 19×13 mm cut-out, on the live wire |
| M3×12 screws + M3 nuts | 39 | cap or button head, up to 6 mm |
| M3×10 screws + M3 nuts | 34 | 32 for the ESP32 boards, 2 for the socket |
| M4×20 screws + M4 nuts | 8 | fans |
| Other screws | – | 2 M3×8 with nuts and 4 M2×6 self-tapping for the power board |
| TPU filament and glue | a few grams | six feet |

⚠️ **Mind the power supply.** The official Duino-Coin README gives 1.5-2 W per ESP32, so 16 boards need **4.8-6.4 A at 5 V**, fans excluded. A **5 V 5 A supply may not be enough**: use it only with fewer boards. For all 16 use 5 V 10 A. The base fits both.

## Measure before you print

Modules sold under the same name can differ in size. Check yours before printing front, base and power board holder.

| What | Value used in the model | Affected parts |
|---|---|---|
| Display | 50.8×35.05 mm board, 3.56 mm thick, 39.52×32.04 mm active area | `front_panel`, `display_bezel`, `display_clamp` |
| ESP32 | holes 47.4×23.8 mm apart | `front_panel` |
| Volt-ammeter | 47.4×27.4 mm cut-out | `front_panel` |
| Power supply | 95×52×30 mm, or LRS-50-5 | `base` |
| Power board | 80×20 mm, holes 76×16 mm apart | `power_board_holder` |
| Socket and switch | 29×20 mm and 19×13 mm | `right_side` |

## Enclosure

0.2 mm layers, 0.4 mm nozzle, 4 walls, 20 % infill, **no supports**, 5 mm brim on the long panels. About **24 hours and 620 g**, from slicing in PLA with a Kobra 3 Max profile. **A large bed is needed**: front and back are 374 mm long, the profile is for a 420 mm bed. Use **PETG, better V-0 flame retardant**, for `right_side`, `base` and `mains_cover`, which sit near 230 V.

| Part | Size (mm) | Time | Grams |
|---|---|---|---|
| `front_panel` | 374×164×4 | 5 h 03 min | 118 |
| `back_panel` | 374×164×3 | 4 h 22 min | 117 |
| `base` | 370×113×15 | 4 h 21 min | 114 |
| `lid` | 370×113×13 | 4 h 01 min | 109 |
| `left_side` | 164×113×12 | 2 h 09 min | 59 |
| `right_side` | 164×113×12 | 2 h 07 min | 58 |
| `mains_cover` | 64×66×44 | 52 min | 27 |
| `power_board_holder` | 107×25×9 | 23 min | 9 |
| `display_clamp` | 56×50 | 12 min | 4 |
| `display_bezel` | 57×50 | 11 min | 3 |
| `tpu_feet_x6` | Ø 10 to 8, height 6 | – | a few grams of TPU |

![Inside the hub](images/inside.png)

### White lettering

- **Single-colour printer**: use `front_panel.stl` and swap blue for white at **4.0 mm, before layer 21**. The lettering is raised.
- **Multi-colour printer**: use the 3MF files of front and right side, colours already assigned.

## Assembly

1. Fit the M3 nuts in the slots of sides, base and lid.
2. Mount socket, switch and mains cover on the right side.
3. Screw the two sides to the base.
4. Fix power supply and power board, then wire and check the 5 V.
5. Close the back with the fans on it.
6. Screw the 16 flashed boards to the front: top row with USB up, bottom row with USB down. Two M3×10 screws on the diagonal are enough, next to pins 3V3 and EN.
7. Add display and volt-ammeter, then fit the front.
8. Fit the lid and glue the six TPU feet.

![Front with the 16 boards](images/front.png)

## Wiring

⚡ **230 V**: Fuse and switch go on the live wire, earth to the earth terminal of the power supply. The KCD1-101 switch opens **one wire only**: **always unplug before opening**. If you are not familiar with mains voltage, ask an electrician.

![Power wiring](images/wiring_power.png)

- Boards: +5 V → VIN, GND → GND. **Never connect USB and the hub 5 V to the same board together.**
- Fans: red → +5 V, black → GND. 12 V fans run slowly at 5 V: check that they start from standstill.
- Volt-ammeter: the two thick wires go in series on the negative side. Colours change from seller to seller, follow the label of yours.
- Reinforce both rows of the power board with copper wire. Use 1 mm² wire or thicker for 5 V.

![Display wiring](images/wiring_display.png)

| TFT | GND | VCC | SCL | SDA | RST | DC | CS | BL |
|---|---|---|---|---|---|---|---|---|
| ESP32 | GND | 3V3 | D18 | D23 | D17 | D16 | D5 | D4 |

## Create the Duino-Coin account

1. Open [wallet.duinocoin.com](https://wallet.duinocoin.com) and choose to create a new wallet.
2. Answer the 4 opening questions and accept the terms of service.
3. Choose username (also your wallet address) and a strong password, then **Next**.
4. Choose the **Miner key**, enter a real e-mail address, check the two boxes and press **Register**.
5. Verify the account on the [verification page](https://server.duinocoin.com/verify.html): it asks for a photo with your miners, your username on paper and the date. Show all 16 boards, because the miner limit follows the photo. Unverified accounts cannot send DUCO.

Only one account per person is allowed, and VPNs and proxies are prohibited.

## Getting started with the firmware

1. In Arduino IDE install the **esp32** core by Espressif, **ArduinoJson** and **LovyanGFX** (display only).
2. Open `DUCO_HUB_ESP32` and edit these lines in `Settings.h`:

| Line | Placeholder | What to write |
|---|---|---|
| `DUCO_USER` | `IL_TUO_UTENTE` | your Duino-Coin username |
| `MINER_KEY` | `LA_TUA_MINING_KEY` | your mining key, **not** the account password |
| `RIG_IDENTIFIER` | `Hub-01` | board name, different for each one |
| `SSID` | `IL_TUO_WIFI` | your 2.4 GHz WiFi name |
| `PASSWORD` | `LA_TUA_PASSWORD_WIFI` | your WiFi password |

3. Select **ESP32 Dev Module** and upload. If it stops at `Connecting...` hold BOOT.
4. Change `RIG_IDENTIFIER` for each board, up to `Hub-15`.
5. Test the display with `DUCO_HUB_TEST_TFT`, then make the same changes in `DUCO_HUB_DISPLAY` and upload it to board 16+. If the picture is upside down set `TFT201_ROTAZIONE` to 3 in `DisplayTft201.h`.

Once edited, `Settings.h` and the compiled files hold your credentials in plain text: do not publish or share them.

Each board mines on its own as soon as it finds the WiFi. Serial monitor: 500000 baud.

## The wallet page

Log in at [wallet.duinocoin.com](https://wallet.duinocoin.com). **Miners** lists the boards from Hub-01 to Hub-16, **Your balance** shows the DUCO and an estimate of your daily earnings, **Send** and **Get DUCO** move coins, **Settings → Mining key** changes the key (up to 10 minutes to reach all servers).

The official README gives a target of 170-180 kH/s and 10 DUCO a day for one ESP32. The yield per board drops as you add miners, so do not multiply by 16. The hub uses about 0.6-0.8 kWh a day (calculated). It is a project to learn and have fun with, not a way to make money.

## Files

| Folder | Content |
|---|---|
| `firmware/` | boards 1 to 15, board 16+ with display, display test |
| `enclosure/` | STL, two-colour 3MF and STEP files |
| `docs/` | guides in English and Italian |
| `images/` | renders and wiring diagrams |
| `downloads/` | zip packages and a preview STL with all the parts |

Last modified: 24/12/2026

## Credits

The mining code is the official [Duino-Coin](https://github.com/revoxhere/duino-coin) ESP miner, MIT licence, by Robert Piotrowski (revoxhere) and the Duino-Coin Team & Community. Only the display graphics for board 16 are added. The [terms of service](https://duinocoin.com/terms.html) say that modifying official programs may lead to account suspension, so keep that in mind if you change more. This is an independent project, not affiliated with or endorsed by Duino-Coin.

## License

- Code: [MIT](LICENSE). The licence of the original Duino-Coin code is in each firmware folder
- 3D models, diagrams and images: [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/)

---

**Author:** Massimiliano Sandrin - **[eMGi.it](https://www.emgi.it)** · Questions and comments below the article on the website.

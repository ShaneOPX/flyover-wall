![Flyover Wall](branding/FlyoverWall_readme_banner_2560x640.png)

# Flyover Wall

**Website: [flyoverwall.com](https://flyoverwall.com)**

See every screen the sign can show, drawn by the real firmware on 2 and 3 panels: [flyoverwall.com/flyover-wall-screens](https://flyoverwall.com/flyover-wall-screens)

A flight tracker for an LED wall. It shows the planes flying over your house on chained 64 x 64 HUB75 panels, and can also loop sports scores, stock quotes and airport weather. It runs on an ESP32 and updates over Wi-Fi, so you never need a USB cable after the first install.

> **Status: early release.** Builds are published as-is. Please report what works and what does not on your hardware.

## What it does
- **Planes overhead** with airline, aircraft type, route, altitude, speed and distance, plus an emergency layout for squawk 7500, 7600 and 7700.
- **Sign modes:** planes overhead, information board only, board with planes interrupting, or only the flights you track.
- **Choose your flights:** all flights, to or from up to 5 airports, aircraft registered in up to 5 countries, or emergencies only. Narrow by aircraft type or airline.
- **Information board:** your sports teams (live scores), stocks and indices, and airport weather (METAR, TAF, runways, sunrise and sunset).
- **Sizes:** 2 and 3 panels on the ESP32. 4 panels (256 x 64) and 6 panels (192 x 128) need the ESP32-S3 build.
- **Wi-Fi updates:** ArduinoOTA and a web updater at `/update`. A setup wizard and tabbed Settings page run in your browser.

## Hardware
- Controller: ESP32 Dev Module (original ESP32), or ESP32-S3-DevKitC-1 for 4 and 6 panel signs.
- SeenGreat RGB Matrix Adapter Board, V1.x or V2.x.
- Waveshare 64 x 64 P2.5 panels (any HUB75 64 x 64 panel should work).
- 3D-printable parts and wiring files are in [`hardware/`](hardware/).
  - **These 3D-printed parts are made only for Waveshare 2.5 mm (0.098 in) pitch 64 x 64 LED matrix panels.** They will not fit panels from other makers, other pitches (such as 3 mm, 4 mm or 5 mm) or other sizes. Check your panel against the drawings before you print.

## Install (Arduino IDE)
1. Install the ESP32 board package, then the libraries listed in [`docs/THIRD_PARTY_LICENSES.txt`](docs/THIRD_PARTY_LICENSES.txt) (ESP32-HUB75-MatrixPanel-I2S-DMA, Adafruit GFX, ArduinoJson 7).
2. Open `firmware/FlyoverWall_ESP32` (or `FlyoverWall_ESP32S3`). Use that folder's `partitions.csv`; the header of the `.ino` lists the exact board settings.
3. Upload once over USB. After that, use ArduinoOTA or the `/update` page.
4. Join the sign's setup Wi-Fi and follow the wizard.

## Bring your own accounts
The license covers this code only, not the data services. Each owner uses their own accounts and accepts each service's terms on the sign's Terms page: OpenSky Network (aircraft positions), FlightAware AeroAPI (routes, aircraft types and tracking), NOAA Aviation Weather, ESPN and MLB (scores), Twelve Data (stocks) and Open-Meteo (weather). No keys ship with the firmware. Some services limit commercial use, so read their terms before selling a sign.

## Not for flight planning
This is a display for enjoyment. Do not use it for navigation, flight planning or any safety purpose.

## Community
- Questions, setup help, ideas and build photos: [Discussions](https://github.com/ShaneOPX/flyover-wall/discussions)
- Bugs and specific feature requests: [Issues](https://github.com/ShaneOPX/flyover-wall/issues/new/choose)
- Security problems: see [SECURITY.md](SECURITY.md)
- Contributing: see [CONTRIBUTING.md](CONTRIBUTING.md)

## Support the project
Flyover Wall is free. If it brings you joy, you can [donate through PayPal](https://www.paypal.com/donate/?hosted_button_id=AGX9G272DMXKW). Donations are optional and do not buy support or features.

## License
- Firmware: [GPL-3.0-or-later](LICENSE)
- Hardware designs: CERN-OHL-S-2.0
- Documentation and photos: CC BY-SA 4.0
- Name and logo: see [TRADEMARKS.md](TRADEMARKS.md)

Details are in [LICENSING.md](LICENSING.md).

Copyright (c) 2026 Shane Curd, shaneonthemoon.com. Project home: [flyoverwall.com](https://flyoverwall.com)

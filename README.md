![FlyoverWall](branding/FlyoverWall_readme_banner_2560x640.png)

# FlyoverWall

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
- **Hobbyist Bitcoin miner (ESP32-S3 build, off by default):** optional solo mining to a pool of your choice, with progress under the clock and a status screensaver. A lottery ticket, not income. It follows NerdMiner v2 (GPL-3.0); tick the Bitcoin mining pool box on the Terms page first.
- **Wi-Fi updates:** ArduinoOTA and a web updater at `/update`. A setup wizard and tabbed Settings page run in your browser.
- **iPhone app:** [SignHQ](https://signhq.app) finds your sign on your Wi-Fi and changes its settings from your phone. See [SignHQ app](#signhq-app-iphone).

## Screen gallery
Every screen below was drawn by the real firmware on a 3 panel (192 x 64) sign. The same screens are on [flyoverwall.com/flyover-wall-screens](https://flyoverwall.com/flyover-wall-screens), also shown on 2 panels.

<table>
<tr><td align="center"><img src="docs/screens/flyover-wall-flight_climb-3p.jpg" alt="Climbing out of Kansas City, with city names and the journey line" width="100%"><br><sub>Climbing out of Kansas City, with city names and the journey line</sub></td><td align="center"><img src="docs/screens/flyover-wall-flight_arrive-3p.jpg" alt="Descending toward Kansas City (3 panels)" width="100%"><br><sub>Descending toward Kansas City (3 panels)</sub></td></tr>
<tr><td align="center"><img src="docs/screens/flyover-wall-flight_cargo-3p.jpg" alt="A cargo flight, with no city names" width="100%"><br><sub>A cargo flight, with no city names</sub></td><td align="center"><img src="docs/screens/flyover-wall-flight_regional-3p.jpg" alt="A regional flight sold under a bigger airline" width="100%"><br><sub>A regional flight sold under a bigger airline</sub></td></tr>
<tr><td align="center"><img src="docs/screens/flyover-wall-flight_private-3p.jpg" alt="A private aircraft: no route known" width="100%"><br><sub>A private aircraft: no route known</sub></td><td align="center"><img src="docs/screens/flyover-wall-emergency-3p.jpg" alt="The emergency alert layout on a FlyoverWall LED sign: a red bar reading EMERGENCY 7700, the flight number, aircraft type, route, altitude and speed" width="100%"><br><sub>The emergency alert layout on a FlyoverWall LED sign: a red bar reading EMERGENCY 7700, the flight number, aircraft type, route, altitude and speed</sub></td></tr>
<tr><td align="center"><img src="docs/screens/flyover-wall-clock_weather-3p.jpg" alt="Clock with flights today and the weather" width="100%"><br><sub>Clock with flights today and the weather</sub></td><td align="center"><img src="docs/screens/flyover-wall-clock_rain-3p.jpg" alt="The same screen when it is raining" width="100%"><br><sub>The same screen when it is raining</sub></td></tr>
<tr><td align="center"><img src="docs/screens/flyover-wall-sports_nfl_live-3p.jpg" alt="A live football game" width="100%"><br><sub>A live football game</sub></td><td align="center"><img src="docs/screens/flyover-wall-sports_nba_final-3p.jpg" alt="A finished basketball game" width="100%"><br><sub>A finished basketball game</sub></td></tr>
<tr><td align="center"><img src="docs/screens/flyover-wall-sports_mlb_live-3p.jpg" alt="A live baseball game with outs and bases" width="100%"><br><sub>A live baseball game with outs and bases</sub></td><td align="center"><img src="docs/screens/flyover-wall-sports_nhl_upcoming-3p.jpg" alt="An upcoming hockey game" width="100%"><br><sub>An upcoming hockey game</sub></td></tr>
<tr><td align="center"><img src="docs/screens/flyover-wall-stocks-3p.jpg" alt="Stock quotes" width="100%"><br><sub>Stock quotes</sub></td><td align="center"><img src="docs/screens/flyover-wall-metar-3p.jpg" alt="METAR: wind, visibility, sky, temperature and pressure (good weather)" width="100%"><br><sub>METAR: wind, visibility, sky, temperature and pressure (good weather)</sub></td></tr>
<tr><td align="center"><img src="docs/screens/flyover-wall-metar_ifr-3p.jpg" alt="METAR in poor weather: low cloud and reduced visibility (IFR)" width="100%"><br><sub>METAR in poor weather: low cloud and reduced visibility (IFR)</sub></td><td align="center"><img src="docs/screens/flyover-wall-taf-3p.jpg" alt="TAF: the forecast, period by period" width="100%"><br><sub>TAF: the forecast, period by period</sub></td></tr>
<tr><td align="center"><img src="docs/screens/flyover-wall-rwy-3p.jpg" alt="Runway headwind and crosswind" width="100%"><br><sub>Runway headwind and crosswind</sub></td><td align="center"><img src="docs/screens/flyover-wall-sun-3p.jpg" alt="Sunrise, sunset and daylight left" width="100%"><br><sub>Sunrise, sunset and daylight left</sub></td></tr>
<tr><td align="center"><img src="docs/screens/flyover-wall-track_scheduled-3p.jpg" alt="Scheduled: departure time and delay" width="100%"><br><sub>Scheduled: departure time and delay</sub></td><td align="center"><img src="docs/screens/flyover-wall-track_airborne-3p.jpg" alt="In the air: arrival time and position" width="100%"><br><sub>In the air: arrival time and position</sub></td></tr>
<tr><td align="center"><img src="docs/screens/flyover-wall-track_landed-3p.jpg" alt="Landed" width="100%"><br><sub>Landed</sub></td><td align="center"><img src="docs/screens/flyover-wall-startup-3p.jpg" alt="Startup screen with the firmware version" width="100%"><br><sub>Startup screen with the firmware version</sub></td></tr>
</table>

The optional Bitcoin miner screens (ESP32-S3 build) are not in the gallery yet.

## Hardware
- Controller: ESP32 Dev Module (original ESP32), or ESP32-S3-DevKitC-1 for 4 and 6 panel signs.
- SeenGreat RGB Matrix Adapter Board, V1.x or V2.x.
- Waveshare 64 x 64 P2.5 panels (any HUB75 64 x 64 panel should work).
- 3D-printable parts and wiring files are in [`hardware/`](hardware/).
  - **These 3D-printed parts are made only for Waveshare 2.5 mm (0.098 in) pitch 64 x 64 LED matrix panels.** They will not fit panels from other makers, other pitches (such as 3 mm, 4 mm or 5 mm) or other sizes. Check your panel against the drawings before you print.

## Install (Arduino IDE)
1. Install the ESP32 board package **version 3.3.0** (Tools > Board > Boards Manager, "esp32 by Espressif Systems"; the S3 build also works on 4.0.0, the ESP32 build does not fit on 4.x), then the libraries listed in [`docs/THIRD_PARTY_LICENSES.txt`](docs/THIRD_PARTY_LICENSES.txt) (ESP32-HUB75-MatrixPanel-I2S-DMA, Adafruit GFX, ArduinoJson 7).
2. Open `firmware/FlyoverWall_ESP32` (or `FlyoverWall_ESP32S3`). Use that folder's `partitions.csv`; the header of the `.ino` lists the exact board settings.
3. Upload once over USB. After that, use ArduinoOTA or the `/update` page.
4. Join the sign's setup Wi-Fi and follow the wizard.

## SignHQ app (iPhone)
[SignHQ](https://apps.apple.com/us/app/signhq/id6850167449) is a free iPhone app for setting up and managing your sign without typing an IP address. More at [signhq.app](https://signhq.app).

- Find signs on your Wi-Fi, or add one by its IP address.
- Put a brand-new sign on your home Wi-Fi (join its `FlyoverWall-Setup` network first).
- Change the sign mode, brightness, night dimming, display options, colors and screen lists.
- Update the firmware from a `.bin` file in the Files app, and restart the sign.
- Try it without a sign: the app has a built-in demo sign.

The app talks to the sign directly over your home network, uses no accounts and sends nothing to us. It was built for FlyoverWall firmware 20261218b, and the app shows only the settings your sign reports. It needs iOS 17 or later. Sending messages and images, and other kinds of signs, are not supported yet. The app's own support and privacy pages are at [signhq.app/support](https://signhq.app/support) and [signhq.app/privacy](https://signhq.app/privacy).

*iPhone and App Store are trademarks of Apple Inc.*

## Bring your own accounts
The license covers this code only, not the data services. Each owner uses their own accounts and accepts each service's terms on the sign's Terms page: OpenSky Network (aircraft positions), FlightAware AeroAPI (routes, aircraft types and tracking), NOAA Aviation Weather, ESPN and MLB (scores), Twelve Data (stocks) and Open-Meteo (weather). Optional extras: adsbdb.com (free routes) and the Bitcoin mining pool you choose (S3 build only). No keys ship with the firmware. Some services limit commercial use, so read their terms before selling a sign.

## Not for flight planning
This is a display for enjoyment. Do not use it for navigation, flight planning or any safety purpose.

## Community
- Questions, setup help, ideas and build photos: [Discussions](https://github.com/ShaneOPX/flyover-wall/discussions)
- Bugs and specific feature requests: [Issues](https://github.com/ShaneOPX/flyover-wall/issues/new/choose)
- Security problems: see [SECURITY.md](SECURITY.md)
- Contributing: see [CONTRIBUTING.md](CONTRIBUTING.md)

## Support the project
FlyoverWall is free. If it brings you joy, you can [donate through PayPal](https://www.paypal.com/donate/?hosted_button_id=AGX9G272DMXKW). Donations are optional and do not buy support or features.

## License
- Firmware: [GPL-3.0-or-later](LICENSE)
- Hardware designs: CERN-OHL-S-2.0
- Documentation and photos: CC BY-SA 4.0
- Name and logo: see [TRADEMARKS.md](TRADEMARKS.md)

Details are in [LICENSING.md](LICENSING.md).

Copyright (c) 2026 Shane Curd, shaneonthemoon.com. Project home: [flyoverwall.com](https://flyoverwall.com)

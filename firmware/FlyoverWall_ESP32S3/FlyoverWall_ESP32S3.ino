// FlyoverWall firmware - https://flyoverwall.com
// Copyright (c) 2026 Shane Curd, shaneonthemoon.com. Project home: flyoverwall.com
// SPDX-License-Identifier: GPL-3.0-or-later
//
// This program is free software: you can redistribute it and/or modify it under the terms of the
// GNU General Public License as published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version. This program is distributed in the hope that it
// will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
// FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details. You should
// have received a copy of the license along with this program (the LICENSE file), or see
// <https://www.gnu.org/licenses/>. Source: https://github.com/ShaneOPX/flyover-wall
// The FlyoverWall name and logo are not covered by this license (see TRADEMARKS.md in the repository).
// Not for flight planning or any safety use.
//
// (20261228e-S3) STUCK LOOKUPS: CLOSE AND RETRY, AND SAY WHY. The secure-connection handshake could wait up to 120 seconds (the library default) before giving up; it now gives up after 8 seconds. New safety step before any restart: if a request to the internet has waited more than 40 seconds for the server (connect, handshake, answer or body), the sign closes that connection itself; the lookup fails cleanly and tries again at the next poll, and the log says so. The restart after 3 stuck minutes stays as the last resort. The log line for a slow lookup now says which phase it was in (waiting for the server, reading the answer, or waiting for the display lock). Before a stuck-lookup or low-memory restart the sign saves the last part of the log to flash, and the log download (/log.txt and /log) shows it under 'just before the last restart', so the lead-up is no longer pushed out by the new minute lines. The log that survives a restart holds about 4.5 KB instead of 3 KB. Wi-Fi updates (OTA + web) unchanged.
// (20261228d-S3) MINER POOL FAILURES ARE LOGGED (the miner is only in the ESP32-S3 build; this plain ESP32 build changes only its version number): when the miner cannot reach its pool (or loses it) the log now says why, with the pool name and port, the address the name resolved to, how long the try took and the Wi-Fi signal. For example 'name did not resolve', 'refused after 0.2 s' or 'no answer in 6 s'. One line every 5 minutes at most. Nothing else changes.
// (20261228c-S3) NEW OPTIONAL SETTING 'Keep a plane on screen after it leaves' (Settings > Planes, next to Seconds per plane): Off (default), 5, 10, 15, 30, 45 or 60 seconds. A plane that has left the search area (or the drawn fence) stays in the rotation for that long after the last check that saw it, then drops off. Off behaves as before. Saved as 'hld' and included in the settings backup.
// (20261228b-S3) FIX: LOGOS SAVED WITH 32 COLORS LOOKED GRAY. When one color covered more than half of a logo (a white or dark background) the color-reduction step made an empty color group, which left most of the palette black and merged the real colors into grays. Groups are now always split into two non-empty parts, so a 32 color logo keeps its colors. Logos already saved this way must be uploaded again (the colors are lost in the saved file). Same fix for 'Convert saved logos to 32 colors'.
// (20261228a-S3) NEW DEFAULTS: the Logos page now starts with the 32 colors box unticked (tick it to save smaller logos). Boards with no saved colors now start with the city pair color 93E3FD, the clock time color F0F2F5 and the clock time effect 'fade top to bottom' ending in 00AAFF. Boards that already saved these keep what they have; no setting is changed.
// (20261227c-S3) SYSTEM PAGE ORDER: Status and memory first, then Firmware update, Backup and restore, Log and restart, API keys, and last Password, Terms and About.
// (20261227b-S3) WEB PAGES REORGANIZED: Home is now a short start page (links to every page, plus a note about the free SignHQ iPhone app, which is free at home and has a paid subscription for remote access). The firmware update form, the settings backup and restore, the logo backup and restore, the restart button, and links to the log, password, Terms and About pages are now all in one place, the System page. The menu bar is shorter (Home, Settings, Location, Filters, Airlines, Logos, Tracking, System, SignHQ), and /update opens System. The sentence 'The new firmware must include this updater too' is gone. Wi-Fi updates (OTA + web) unchanged.
// (20261227a-S3) RESTART BUG FIX: the minute log line compared the time with the moment the lookup task last checked in. When the lookup task checked in a few milliseconds after the main loop read the clock, the difference went negative and wrapped to 4294967 seconds, and the stuck-task check then restarted the sign for nothing (seen after about 160 minutes of normal running with plenty of free memory). The difference is now read safely and never goes below zero. Wi-Fi updates (OTA + web) unchanged.
// (20261226d-S3) WEB UPDATE CHECKS THE FILE: the updater page (/update) now looks at the first bytes of the uploaded file and refuses it, before anything is written, if it is not a firmware file, is for another chip (ESP32 file on an ESP32-S3 sign or the reverse), or is a full-install file (use the update file over Wi-Fi). After the upload, and before the new firmware is switched on, it also checks that the file carries this board's FlyoverWall marker (so a file from a different sketch, such as another sign's firmware, is thrown away). The sign keeps running its current firmware and shows the reason. Includes 20261226c (memory given back, restart when secure connections cannot get memory, flight screen spacing). Wi-Fi updates (OTA + web) unchanged; the Arduino IDE over-the-air upload is not checked (the IDE only sends what you compiled for the selected board).
// (20261226c-S3) GIVE THE MEMORY BACK: the background lookup task added in 20261225b costs 9 KB of internal memory that the old single-task firmware did not need, which left the ESP32-S3 about 2 KB short of what the OpenSky token connection needs after some hours (log: "SSL - Memory allocation failed"). Now: the lookup task stack is 7 KB (it used at most 5.4 KB), and the flight-route cache holds 50 flights instead of 100 (about 6 KB; the cache only saves repeat FlightAware lookups for a plane seen again within the day). Together about 8 KB back. The minute line in the log now also shows lstack (free stack of the display task), and a failed secure connection logs the sizes of the biggest free memory blocks. Includes 20261226a (flight screen spacing) and 20261226b (restart when secure connections cannot get memory). Wi-Fi updates (OTA + web) unchanged.
// (20261226b-S3) SELF-HEALING FOR SECURE CONNECTIONS: after about 5 hours the ESP32-S3 sign could end up with 68 KB free memory, 2 KB short of what the OpenSky token connection needs (log: "SSL - Memory allocation failed"), so flights stopped until a restart. Now, if the token connection fails for lack of memory 4 times in a row over at least 5 minutes (and the sign has been up at least 2 hours), the sign restarts itself once and logs why; a restart gives it its memory back and flights resume. The low-memory hint in the log now says what to do (color depth 3). Includes the flight screen spacing change from 20261226a. Wi-Fi updates (OTA + web) unchanged.
// (20261226a-S3) FLIGHT SCREEN SPACING WITH CITY NAMES: the airport codes and the plane icon move down 1 pixel (more room under the flight number), and the city names move down 2 pixels (more room under the journey line), so the gaps above the codes, under the codes, under the line and above the aircraft line are 4, 3, 3 and 3 pixels. Only with "Show city names" on; the layout without city names is unchanged. Wi-Fi updates (OTA + web) unchanged.
// (20261225c-S3) BACKGROUND LOOKUPS, A LOG THAT SURVIVES RESTARTS, A WATCHDOG: every online lookup (OpenSky flights, FlightAware and adsbdb routes, tracks, weather, sports, stocks, NOAA aviation, and the SignHQ app link) now runs in its own task on the other processor core, so the panel never stops while the sign waits on the internet. One lock keeps the display and the lookups from changing the same data at once; the lookup task lets go of it while it waits on the network. FIX: the lookup task now uses a 9 KB stack instead of 20 KB; the secure connection to OpenSky needs about 60 KB of free memory and the larger stack left too little. FIX: the SignHQ app link no longer waits for a body on an empty (204) answer, which could stall the sign for 8 seconds on every poll. New: a log of about 3 KB that survives a restart (why it last restarted, a line a minute, each Wi-Fi drop, every slow lookup) on /log and /log.txt, and a 60-second watchdog that restarts the sign if the main loop stops; the sign also restarts if the lookup task is stuck for 3 minutes. No settings, web pages or app messages changed.
// (20261217l) COMPILE FIXES (first build compiled with the real Arduino toolchain): the small helpers planeEmg, signPlanes and signTracks sat above the Info, Track, FRule and Airline types, so Arduino's automatic function prototypes named types that did not exist yet; they now come after the types. The airport-pair gap variable gp was declared inside a block but used after it. One setup-wizard checkbox line added text to a conditional without making it a String. The S3 big-sign view gained the color565 function the color helper needs (the S3 build did not compile without it). The factory default for the idle clock time color is now dark red (185, 14, 14, hex B90E0E); signs that already saved a color keep it. Nothing else changed from 20261217k.
#define FW_BIGSIGNS 1   // S3 only: turns on the 4-panel (256 x 64) and 6-panel (192 x 128) signs
#define FW_MINER 1      // S3 only: the optional Bitcoin miner (left out of the ESP32 build)
// (20261217l-S3) ESP32-S3 BUILD of 20261217l: S3-DevKitC-1 pin maps for both adapter versions, 16 MB flash layout (two 3 MB program slots, about 9.9 MB for logos), light-sensor pin check for the S3. Same features as the ESP32 build, plus 4-panel and 6-panel signs.
// (20261223h-S3) CLOCK COLOR EFFECTS, BLINKING COLON, AM/PM OPTIONS: the idle clock time can fade from the clock color to an end color (left to right or top to bottom) or show a rainbow. Settings: Clock time color effect and Clock time fade end color. Also: a checkbox makes the colon blink once a second (the digits never move), AM/PM can have its own color, and AM/PM can be stacked (A over M) beside the minutes to save width. Works together with the hourly color change.
// (20261223g-S3) PANEL SIGNAL TIMING: the panel test page (/hwtest) has two advanced options, Clock speed (8, 10, 16 or 20 MHz) and Flip clock phase, saved on the board and applied at start-up. They can fix a color that comes out wrong on part of the sign when one data wire arrives late. Factory values: 10 MHz, phase not flipped. After saving, the display restarts and shows the color bars.
// (20261223f-S3) ONE-PANEL SETUP: until the setup wizard (or the panel test page) has confirmed your panel count and adapter version, the display drives a single 64 pixel panel, so the first panel in the chain always shows a readable setup screen whether your sign has 1, 2, 3 or more panels. The setup screen has a compact layout for it. Saving the hardware step restarts the display with your real panel count.
// (20261223e-S3) WI-FI PICKER: the setup wizard and Settings now show a list of the Wi-Fi networks the display can see (strongest first, with signal strength), plus Scan again and Other (type the name) for hidden networks, instead of a box you had to type in.
// (20261223e-S3) SETUP SCREEN WORDS: step 2 on the panels now says Web or app, so the web address (or the SignHQ app) is clearly the way in.
// (20261223e-S3) COLOR BARS TEST: the panel test page (/hwtest) has a new button, Show color bars. For 45 seconds the whole sign shows eight bars (red, green, blue, yellow, cyan, magenta, white, gray) on the upper half and again on the lower half, so a missing or weak color wire shows up at once.
// (20261223d) ESP32 CORE 4.x: the remote access encryption now uses the PSA crypto calls when the classic mbedtls headers are missing, so the build compiles on ESP32 Arduino core 4.x as well as 3.x. (The ESP32 build still only fits on 3.x.)
// (20261223d) SMALLER SCREEN COUNTER: the 1/2, 2/2 counter at the top right (and on the airport weather screen) now uses the smallest font, like the one under the logo.
// (20261223d-S3) LOGOS AT 32 COLORS: new logos are saved with at most 32 colors (a 64 byte palette plus one byte per pixel, 2368 bytes) instead of 4608 bytes, so each logo takes one flash block instead of two and the board holds about twice as many. The Logos page has a checkbox for it (on by default) and a button that converts the logos already saved. Old full color logos still work.
// (20261223d-S3) REMOTE ACCESS (OPTIONAL): the SignHQ iPhone app can now change settings and show messages when you are away from home Wi-Fi, through signhq.app. Same behavior as the ESP32 build of this version (pair at /remote/pair, turn off at /remote/unpair, check /remote/status); end-to-end encrypted, and it never carries Wi-Fi or account secrets, firmware or logos.
// (20261222g-S3) OPTIONAL BITCOIN MINER (ESP32-S3 only, off by default): Stratum v1 client and SHA-256 core taken from SocialSign 20261221d, which follows NerdMiner v2 (GPL-3.0, github.com/BitMaker-hub/NerdMiner_v2). Settings, tab 4: pool, port, your public Bitcoin address, share difficulty, mining duty (CPU), processor core, redraws per second while mining, pause while planes are shown (default on), and mining progress under the clock. Screensaver choice "Bitcoin miner status". New Terms page box (bit 256). It was tested on a PC against a fake pool; it has not been tried on a live pool or on a sign. Wi-Fi updates (OTA + web) unchanged.
// (20261221b) FREE ROUTES (OPTIONAL): new opt-in service adsbdb.com (api.adsbdb.com), terms bit 128, off until the owner ticks it on the Terms page. It looks up one callsign at a time (7 s apart) when FlightAware is off, has no key, or has used its daily lookups, and once more for a flight FlightAware found no route for. Private N-number aircraft are skipped as before. Answers are kept only in the 100-flight memory. The Terms page credits the route data (David Taylor, Jim Mason) and repeats the service's notice that route data may not be copied, published or put into other databases without permission. Wi-Fi updates (OTA + web) unchanged.
// (20261221a) FEWER FLIGHTAWARE LOOKUPS: (1) Private N-number aircraft are no longer looked up by default (they rarely have a route, and in a busy area they used most of the day's lookups); new Settings checkbox "Also look up private (N-number) aircraft" turns it back on. (2) The sign remembers the last 100 looked-up flights instead of 32, so a plane that comes back is not looked up again. (3) A lookup uses a credit only when FlightAware answered, and a failed lookup is tried again only after a network error or a server error (429, 5xx), not after a rejected request. (4) Flyovers today also counts aircraft whose route lookup finished with no route, or was skipped. Wi-Fi updates (OTA + web) unchanged.
// (20261218b) CITY PAIR FONT: the default city pair font is now Sans bold, small (it was Sans bold, large). The large Sans bold choice is still there and now reads "grows to fit the line": large letters when the two codes fit, smaller ones when they do not. New choice "Sans regular, small": plain letters a little taller than the flight number font (9 pixel capitals against 7). Signs that already saved a city pair font keep it. Wi-Fi updates (OTA + web) unchanged.
// (20261218a) FLYOVER COUNT: the "Flyovers today" count now starts over at local midnight by itself (before, it only started over when the next plane was counted, so a quiet night kept showing the day before). Aircraft are also counted when the FlightAware lookup limit is used up and their route cannot be looked up, so the count no longer stalls at the limit. Wi-Fi updates (OTA + web) unchanged.
// (20261217m) NAME: the product name is now FlyoverWall (one word) everywhere this firmware shows or writes it. Wi-Fi updates (OTA + web) unchanged.
// (20261217k) STARTUP SPLASH: for the first 15 seconds after power-on the panels show the FlyoverWall logo (a 45 degree MD-11 with violet engines and a contrail), the name in large type, flyoverwall.com and the firmware version in small gray text, while the sign joins Wi-Fi. Wi-Fi, the web pages and Wi-Fi updates keep running underneath. 2 panels get a smaller plane and type; 3 or more panels get the full layout. The setup-instructions screen, the plane screens and the border wait until it ends. flyoverwall.com is now the primary web address in this file's header and log banner, on every web page footer and menu bar, and on the About page. Nothing else changed from 20261217j.
// (20261217j) CITY PAIR SIZE: the airport pair keeps the big letters far more often. Before, if the two codes plus the plane icon did not fit in the text width minus 2 pixels, the pair dropped straight to the small bold font. Now it first closes the gaps around the plane icon from 5 to 3 pixels and uses the full text width, then (for the Sans bold choice) tries the narrower regular-weight 12 point font, and only then the small bold font. On a 3-panel sign about 15% of airport pairs kept the big letters before and about 54% do now (measured from the font tables on 57 common airport codes; not yet seen on a real sign). Nothing else changed from 20261217i.
// (20261217i) OPEN SOURCE: the firmware is now licensed GPL-3.0-or-later (was All rights reserved). Notices updated in this header, the log banner, the web page footer, the About page and the LICENSES file. No change to how the sign works.
// (20261217h) SETTINGS CLARITY: what your sign will do (a live plain-English summary on tabs 1 and 2), warnings for missing keys and conflicting choices, and fields that only appear when they matter (airports, countries, types or airlines, board screens, 6-panel wiring order).
// (20261217g) FLIGHT CHOICES: Settings, tab 2, Which flights (all, to or from up to 5 airports, registered in up to 5 countries, emergency aircraft only; narrow by aircraft type or airline); an emergency alert layout; sign mode 4 Tracked flights only, and a switch for tracked flights in the other modes.
// (20261217f) BIG SIGN LAYOUTS (ESP32-S3 builds only): airport weather has its own wide (4 panels) and tall (6 panels) screens; the plane screen keeps the top-left 192 x 64 and the rest of the sign shows a compass (4 panels) or altitude, speed, climb rate, distance, type and route (6 panels); the clock, logo, IP address and log use the whole sign.
// (20261217e) BIG SIGNS (ESP32-S3 builds only): 4 panels in a row (256 x 64) and 6 panels, 3 across and 2 down (192 x 128). Planes, clock and log screens sit centered in a 192 x 64 window; the information screens show two at once, side by side on 4 panels and stacked on 6. The 6-panel wiring order is a setting. The ESP32 build is unchanged (the code is compiled out).
// (20261217d) SETTINGS TABS AND SETUP: Settings is now five tabs (Start, Planes, Display, Screens, Network and keys) with a Show advanced switch and a Save bar that is always visible; the setup wizard has 9 steps (new: sign mode, extra screens); the Terms page groups services by use with plain notes; About lists what each feature needs. Layout fixes for 2 panels and thick borders on the airport weather, sports and stock screens. Builds a and b were delivered earlier today; this build c carries both.
// (20261217b) SIGN MODE (three choices, third one: "Information board, planes interrupt": the screens loop and a plane takes over the display while it is overhead): Settings > What the sign shows. "Planes overhead" (the default) works as before, with the optional sports, stock and aviation screens on their timers. "Information board only" shows no planes and does not poll for flights: the sports, stock and aviation screens you have set up run all the time in turn, each refreshing every 15 minutes (or on the timer you set; live games every 5 minutes).
// (20261217a) AVIATION WEATHER SCREENS (optional, off by default): METAR, TAF, runway headwind and crosswind, and sunrise, sunset and civil twilight for up to 3 airports you type in (ICAO codes), from NOAA's Aviation Weather Center public data API. One timer (off, or every 15, 30, 60, 90 or 120 minutes); you tick which of the four screens to include; seconds per screen and "show over planes" are shared with the sports and stock screens; units follow the Units setting. Stays off until the NOAA box is ticked on the Terms page. Not for flight planning or any safety-critical use.
// (20261216r) SETTINGS PAGE FIX: the Settings page is now sent in pieces as it is built instead of as one big block, because with the new sports section the single block no longer fit in free memory and the page came up blank.
// (20261216q) SPORTS AND STOCK SCREENS (all optional, all off by default): the sign can interrupt the planes or the clock to show the live, last or next game of up to 4 teams you pick (MLB, NFL, NBA, NHL, college football and basketball, and eight soccer leagues), and quotes for up to 5 stock symbols. Each kind has its own timer (off, or every 15, 30, 60, 90 or 120 minutes), live games can come up every 5 minutes or only on the clock screensaver, and each screen stays up for a time you set. Scores come from ESPN's and MLB's public feeds and quotes from Twelve Data (your own free key); all use plain HTTP, read in small pieces so the sign needs no extra memory. Each source stays off until you accept its terms on the Terms page.
// (20261216p) BIGGER PROGRAM SLOTS (ESP32, one-time USB flash with the new partitions.csv): each of the two program slots grows from 1.50 MB to 1.625 MB (0x1A0000), and logo storage shrinks from 960 KB to 704 KB. The logo storage moves, so the first start after that USB flash formats it once (logos are lost, settings and keys are kept); later updates never erase logos. Over Wi-Fi nothing changes. The Arduino IDE still prints the Maximum of the Partition Scheme menu; the real limit is 1,703,936 bytes.
// (20261216o) COMPILE FIX: a name in the city-name code clashed with the Arduino LOW constant; renamed. Nothing else changed.
// (20261216n) WEATHER ON 2 PANELS: with weather on, the 2-panel clock screensaver drops the radar to make room for a narrow weather column (icon, high, low, chance of precipitation stacked). If the clock is still too wide for the column, one small text line (condition, high, low, chance) replaces the Scanning line instead. 3 panels are unchanged.
// (20261216m) WEATHER ON THE CLOCK SCREENSAVER (optional): today's weather icon (sun, partly cloudy, cloud, rain, snow, storm), high, low and chance of precipitation, shown beside the clock when the screensaver is the clock. Data from Open-Meteo.com (free for non-commercial use, over plain HTTP, about once an hour, only while the clock is showing). It stays OFF until the owner ticks the Open-Meteo box on the Terms page, which records that they accepted Open-Meteo's terms, then Settings > Show today's weather turns it on or off. Uses the home location from the Location page. Needs room beside the clock: shows on 3 panels, and on 2 panels only when the clock block is narrow enough.
// (20261216l) SMART CITY ABBREVIATIONS: Fort Lauderdale shows as Ft. Lauderdale, Saint Louis as St. Louis, Mount as Mt., Port as Pt., Heights as Hts, Springs as Spgs, and so on; city names now keep up to 15 characters (was 11).
// (20261216k) CITY NAMES AND JOURNEY LINE: (1) Settings > "Show city names under the airport codes" (off by default) prints each city in the smallest readable print (3 x 5 pixels) under its code, taken from FlightAware. With it on, the two bottom lines move down 1-3 pixels. (2) "Show the journey line" (on by default) draws a dotted line under the airport pair for the whole trip; the dots turn into a green line as the flight progresses (FlightAware progress, kept moving between lookups from the filed trip time). A flight whose progress is unknown shows only dots.
// (20261216j) AUTO-FLIP ADAPTER VERSION: a new board that nobody has set up yet shows its setup screen with the V2.x map, then every 45 seconds restarts with the other map (V1.x), until someone joins the setup Wi-Fi or opens a page. Setup step 1 then asks \"Can you read the setup screen?\" (Yes keeps that version, No switches). Boards that were already set up, or that have a saved adapter version, never flip. The System page shows the adapter version and whether it is confirmed. The setup Wi-Fi is offered after 5 seconds while flipping.
// (20261216i) COLOR DEPTH 1 TO 8: Settings and the wizard now offer 1 to 8 bits. The display library's lowest setting is 2 bits, so 1 runs the panels at 2 bits and snaps text and shapes to 8 colors (each color channel fully on or off); logos then show 4 levels per color. Lower depths free about 12 KB of memory per bit on 3 panels.
// (20261216h) A Reboot board button on the home page (settings are kept), and the default color depth is now 4 bits for 2 and 3 panels (boards that already saved a depth keep theirs; erasing the board or the 5-quick-presses reset returns to 4).
// (20261216g) MEMORY: gave back about 6 KB of RAM (the all-logos answer no longer keeps a 4.6 KB buffer, and the flyover counter keeps 4-byte fingerprints instead of text).
// (20261216f) FLYOVER LOG: the daily Flyovers today count is saved (every 5 minutes, and before any Wi-Fi update) with the list of aircraft already counted, so a restart carries on instead of starting from zero. A 14-day log (one slot per day, oldest overwritten) is shown on the System page. Erasing the board clears it.
// (20261216e) LOGO PAGE, FEWER REQUESTS: the board answers one web request at a time and the panels wait while it does, so the page now asks for all logo thumbnails in one request (/logos/all), keeps the new logo's picture locally after a save instead of asking again, and sends its requests one after another.
// (20261216d) LOGO PAGE SPEED: a slow logo website no longer leaves the page spinning (each source gives up after 5 seconds, saving after 8), logo thumbnails are kept instead of re-fetched after every change and load three at a time, and the page shows Saving... and Checking... while it works.
// (20261216c) TEST THE PANELS (/hwtest, linked from wizard step 1 and Settings): shows a numbered, colored frame with an up arrow on every 64-pixel panel for 45 seconds, so you can count how many panels light up and see if they are in order and right way up. Choose 2 or 3 panels and the adapter version on that page; the board restarts and shows the pattern.
// (20261216b) SETUP SCREEN: with no Wi-Fi (a new board, or the network is gone) the panels show how to set up: join the Wi-Fi FlyoverWall-Setup, then open 192.168.4.1. A new board offers that Wi-Fi after 25 seconds instead of 75. After it joins your Wi-Fi, the panels show the web address to open until setup is finished.
// (20261216b) TIME SERVER: pick the NTP time servers on Settings (type any name, or choose from the list). Default is unchanged: pool.ntp.org with time.nist.gov as backup. The System page shows the server and whether the clock is set.
// (20261216b) MISSING LOGOS: the board remembers every airline it has shown without a logo (code, name, how many flights, last seen). The Logos page lists them, most-seen first. Tap one, then search online sources, upload your own file, or ignore it. A saved logo removes it from the list.
// (20261216b) LIGHT SENSOR (optional): VEML7700 or BH1750 on two I2C pins (default GPIO 13 SDA and 14 SCL, free on both shield versions) makes panel brightness follow the room. Set the sensor, pins, dimmest and brightest level and the lux range on Settings. The overnight dim schedule still wins at night. System page shows the reading.
// (20261216a) SYSTEM PAGE (/system, in the menu bar): program space used and left for new code, free memory (now, lowest since start, largest free block), logo storage, chip, uptime and restart reason, Wi-Fi signal.
// (20261216a) WI-FI DATA COUNTER: counts what the board sends and receives for each online service (OpenSky, FlightAware): today, this month and since the last reset. Page data is counted exactly; request headers and the secure-connection handshake are estimates. Saved to flash at most every 15 minutes.
// (20261216a) API KEYS AND TOKENS: every key (OpenSky client ID and secret, FlightAware key) and the temporary OpenSky access token are listed on the System page, hidden until you press Show. Change or remove keys there; the Settings page and the setup wizard keep working too.
// (20261213ai) FIX: with a smooth clock font, the time was measured with word wrap on, so on the 3-panel screen it looked two lines tall and pushed the date and Scanning lines off the bottom. Measuring now has wrap off.
// (20261213ah) CLOCK TIME FONT is a setting (Settings page): sans bold by default, or sans, small sans, mono, serif, or the old blocky font. Fonts too wide for the panel fall back to a smaller one.
// (20261213ah) CITY PAIR COLOR fix: the smooth city-pair fonts ignored the chosen color and used whatever color was drawn last (gray or yellow). They now use the City pair color setting.
// (20261213ah) METRIC RADIUS: with kilometers selected, the search radius is entered and shown in kilometers on Settings, the location page and wizard step 5 (the board still stores miles).
// (20261213ag) CLOCK SCREEN: the "Scanning" / status line and the "N Flyovers today" line now use a smaller font (drawn for this product), with the lines closer together.
// (20261213ag) FONTS: the five city-name fonts that came from Adafruit_GFX (GNU FreeFont, GPL with a font exception) are replaced by bitmap fonts converted from Liberation Sans, Mono and Serif (SIL Open Font License 1.1). Same sizes and spacing. Adafruit's built-in blocky font is unchanged.
// (20261213af) Menu bar wraps onto a second line and stretches to the full width, so nothing has to be scrolled sideways.
// (20261213ae) COLOR DEPTH DEFAULT is now 5 bits on 3 panels (6 on 2 panels): 6 bits left too little memory for secure connections on 3 panels (found on a real board). Warning now starts above 5 on 3 panels. A failed token request with little free memory shows "Low memory" on the clock screen.
// (20261213ad) RESPONSIVENESS: a failing online connection no longer freezes the clock and web pages for long. Connection attempts give up after 5 seconds, and the web pages keep answering during the short wait before a retry.
// (20261213ac) MENU BAR: every web page (not the setup wizard) now has a menu bar that stays at the top while the page scrolls, with a Home button (the main page) and links to Settings, Location, Filters, Airlines, Logos, Tracking, Terms, Password, Log and About.
// (20261213ab) RESTART BUTTON on the Settings page (and /restart, password protected) reboots the board remotely; settings are kept.
// (20261213aa) Clock screen status line (such as the terms reminder) now fits the clock block, so it no longer spills past the area that gets erased.
// (20261213aa) Terms reminder shortened to "Accept terms" (the IP address is shown below it).
// (20261213z) Time zone (US zones or a typed UTC offset) is now also on the Settings page.
// (20261213z) TIME ZONE: US zones in a short list, or "Other: enter a UTC offset" for anywhere else (fixed offset, no daylight saving). The long world list is gone, which frees program space.
// (20261213z) COMPILE FIXES found with a real ESP32 build: type declarations moved above the first function, map-page JavaScript no longer confuses the Arduino prototype step, one wizard string fixed. This build compiles.
// (20261213z) Bottom-line option: compact altitude (9.4k), estimated Mach and climb or descent rate together.
// (20261213z) Third-line option: aircraft type + registration + distance instead of type + distance + direction (registration comes from FlightAware).
// (20261213z) Warning shown when a color depth above 6 is chosen with 3 panels.
// (20261213z) COLOR DEPTH (4 to 8 bits, default 6) is now a display hardware setting in Settings and wizard step 1; five quick power cycles reset it to 6.
// (20261213z) FLIGHT SCREEN OPTIONS: flight counter position (upper right by default, or under the logo), airline line style (auto / name and number / number only), optional 2-letter code, optional scrolling of long lines.
// (20261213z) US spellings throughout (color, meters, canceled).
// (20261213z) Counter wording is now "N Flyovers today".
// (20261213z) Setup wizard starts with the display hardware (board version, panel count).
// (20261213z) BORDER: optional frame around the whole sign (0 to 3 px, any color, off by default). Content keeps clear of it.
// (20261213z) FLYOVER COUNTER: counts the different aircraft the sign has shown today (resets at local midnight), shown on the clock screensaver above the IP address. On by default.
// (20261213z) SCREENSAVERS: 12/24-hour clock, five date styles, blank screen, bouncing airline logo (pick one, several in turn, or random), optional dim IP address on any of them.
// (20261213j) World time zones (pick any city, default US Central), a recommended-next-steps page when setup finishes, and a "Redo Setup Wizard" button on Settings.
// (20261213i) SETUP WIZARD: /setup walks a new owner through password, Wi-Fi, accounts and terms, location and time zone, display; run it again any time from Settings.
// (20261213h) TERMS GATE: each service stays off until the owner accepts its terms on /terms (recorded on the board).
// (20261213g) COMMERCIAL PREP: no API keys in the code (each owner enters their own on /settings), web/OTA password is stored on the board
// (ships as "password", change it on /password), reset = /reset or 5 quick power cycles, Wi-Fi setup access point, /about page with licenses.
// (20261213f) TRACKED FLIGHTS: /track page; project renamed FlyoverWall. Wi-Fi updates (OTA + web) unchanged.
// FlyoverWall stage 1c (data + screens, burn-in-safe idle) - SeenGreat shield rev 1.1 + 3 x Waveshare 64x64 = 192x64
// Version 20261212ba
//
// NEW in 20261212ba: city pair font choice + city pair and airplane icon colors on /settings.
// (older)  idle clock can JUMP every N seconds instead of gliding (settings: hop seconds / pixels),
// and its time / date / "Scanning" colors are settable on /settings (IP address stays gray). Plus logo fetch (/logos).
// (older) only flights with BOTH a known origin and destination are shown (setting
// "Only show flights with a known origin and destination", on by default). A plane appears once
// its FlightAware lookup comes back with both airports; planes without them are ignored.
// (20261212t) default search radius is now 20 miles (32 km). A radius already saved on the
// settings page overrides this default.
// (20261212s) the text line shows the name AND the 2-letter flight number, e.g. "Delta DL2170".
// (20261212r) airline NAMES. A built-in table (about 70 airlines) turns the callsign prefix
// (DAL -> Delta, ASA -> Alaska, SWA -> Southwest ...) into the name: "Delta 2170" on the text line
// and a name in the logo box. Unknown airlines keep the code. Add your own in AIRLINES[] below.
// (20261212q) less flicker. The screen is only redrawn when something actually changes
// (the idle clock erases just its own small box; plane and log screens redraw only on new data).
// (20261212p) FlightAware lookups were cut off ("IncompleteInput"). Now asks only for flights
// from 6 h ago to 2 h ahead (small answer), reads it whole, logs its size, retries once, and
// shows --- instead of ? when a route is unknown.
// (20261212o) fixes the compile error in n (log-on-panel function was missing).
// (20261212n) SETTINGS OVER WI-FI. Open http://flyoverwall.local/settings (same login as the
// updater) to change location, radius, polling, filters, brightness, clock/log/radar options,
// the three API keys and the Wi-Fi name/password. Saved in the board's flash; they survive
// updates. The #defines below are only the FIRST-BOOT DEFAULTS. The clock is back (log on the
// panels is now a setting, off by default) and a tiny IP address sits in the clock block.
// (20261212m) panel color depth 8 -> 6 bits (COLOR_DEPTH_BITS) to free ~30 KB of RAM so
// secure connections to OpenSky/FlightAware can start. Needs a recent display library; if the
// compile says "no member named setPixelColorDepthBits", update the library in Library Manager.
// (20261212l) fights "http -1" (cannot connect): Wi-Fi power-save off, token request
// retries once, and every failure logs the TLS reason, free memory, Wi-Fi signal and DNS.
// (20261212k) no USB needed to see what is happening. The log is shown (1) on the panels
// whenever no plane is in range (set LOG_ON_PANEL false to get the clock back) and (2) in a
// browser at http://flyoverwall.local/log (same login as the updater; refreshes every 5 s),
// with a Download button (http://flyoverwall.local/log.txt).
// (20261212j) if OpenSky/AeroAPI can't connect (http -1) it now prints the TLS error and
// free memory to the Serial Monitor, and retries once.
// (20261212i) the idle clock block is small and bounces around all three panels so no
// LED stays lit in one spot (burn-in protection). Radar is OFF by default (IDLE_SHOW_RADAR).
// (20261212h) two screens. IDLE (no planes): radar sweep on panel A, clock/date on B+C.
// PLANE: airline-code box on A (real logos come in stage 2), flight, route with plane icon,
// type, altitude/speed/distance on B+C. Several planes cycle every 8 s, closest first.
// Clock comes from the internet (Central time). Imperial units on the panels.
//
// (from 20261212g) every 30 s it asks OpenSky for aircraft within 10 miles (16 km) of
// Blue Springs MO, looks up each new flight once on FlightAware AeroAPI (airline, route,
// aircraft type), prints everything to the Serial Monitor (115200 baud), and shows the
// closest flight on the panels. Logos and the final layout come in later stages.
//
// What it does: drives the panels, joins your Wi-Fi, shows its IP on the panels,
// and accepts new firmware over Wi-Fi two ways:
//   1) Arduino IDE: Tools > Port > "flyoverwall at <ip>" (network port), then Upload
//   2) Browser: http://flyoverwall.local/  (log in, upload a compiled .bin)
// EVERY future firmware must keep this Wi-Fi/OTA code, or you need USB to recover.
//
// Libraries: "ESP32 HUB75 LED MATRIX PANEL DMA Display", "Adafruit GFX Library",
//            and NEW: "ArduinoJson" by Benoit Blanchon (version 7.x)
// Board: ESP32S3 Dev Module (ESP32-S3-DevKitC-1, 16 MB flash). Wi-Fi must be 2.4 GHz.
//   Tools menu: Flash Size 16MB; PSRAM Disabled (or OPI/QSPI to match your module, see the notes in the .docx);
//   Partition Scheme: leave on Default (the partitions.csv in this folder is used); USB CDC On Boot: Enabled if you want Serial over the USB port.
//   S3 BUILD: the V1.x map uses GPIO 35, 36 and 37, which the 8 MB PSRAM (R8) modules use internally. Use an R2 or no-PSRAM module with a V1.x adapter.

#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Update.h>
#include <ESPmDNS.h>
#include <ArduinoOTA.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <math.h>
#include <stdarg.h>
#include <Preferences.h>
#include <esp_ota_ops.h>
#include <esp_partition.h>
#include <esp_system.h>
#include <esp_freertos_hooks.h>   // idle hooks: how busy each processor core is
#include <Wire.h>                 // I2C for the optional light sensor
#include <esp_task_wdt.h>
// ---- background lookups: one lock for the settings and screen data ----
// The display loop holds the lock while it runs and lets go of it only while it rests; the lookup task holds it while it works
// and lets go of it while it waits on the network (NetFree). So the display never waits on the internet.
static SemaphoreHandle_t dataMux = nullptr;
static volatile uint32_t netBeat = 0;                       // when the lookup task last checked in
#include <lwip/sockets.h>
static volatile int netIo = 0;                              // 1 while the lookup task waits on a socket
static volatile uint32_t netPhaseAt = 0;                  // when that wait began
static NetworkClient *volatile netCl = nullptr;           // the connection it waits on, so the main loop can close it
static portMUX_TYPE netClMux = portMUX_INITIALIZER_UNLOCKED;
static const char *volatile netPhase = "";                  // the network phase inside a step, for the log when a lookup sticks
static const char *volatile netWhat = "idle";               // what the lookup task is doing, for the log
static TaskHandle_t netTaskH = nullptr;
#define dLock() do { if (dataMux) xSemaphoreTakeRecursive(dataMux, portMAX_DELAY); } while (0)
#define dUnlock() do { if (dataMux) xSemaphoreGiveRecursive(dataMux); } while (0)
struct NetFree { NetFree() { dUnlock(); } ~NetFree() { dLock(); } };      // wrap a blocking network call in one of these
#define NETIO(expr) ([&]() { NetFree nf_; return (expr); }())
struct RmKeys { bool ok; char id[33]; char auth[44]; uint8_t enc[32]; };   // remote access keys (see "remote access through signhq.app" below)
// type declared up here: the Arduino IDE puts function prototypes above the first function, and spDrawGame needs it
struct SpGame {
  uint8_t lg, state, outs, bases, tracked, team;           // state 0 upcoming, 1 live, 2 final; tracked 0 = my team is the away side, 1 = home; bases bit0 first, bit1 second, bit2 third
  char ab[2][8]; char rec[2][10];                          // [0] away, [1] home
  int sc[2]; uint32_t col[2];
  char st[14]; char clk[12];                               // live: "Q3" and "4:12" ("T7" in baseball); final: "FINAL" or "FINAL/OT"
  time_t start;
};
struct AvTaf { time_t from, to; int wdir, wspd, wgst, base; float vis; char cov[4]; bool vrb, visPlus; };
struct AvRwy { char a[4], b[4]; int ha, hb, len; };
struct AvApt {                                              // one airport: its METAR, the next TAF periods, its runways
  char id[5]; bool ok, vrb, visPlus, rwOk; char cat[5];
  int wdir, wspd, wgst, nCloud, cloudBase[3]; char cloud[3][4];
  float visib, temp, dewp, altim, lat, lon; time_t obs, rwAt;
  int tn; AvTaf tf[4];
  int rn; AvRwy rw[4];
};
// ---- tiny clock-screen font: hand drawn for FlyoverWall (caps 4x6, lowercase x-height 4), copyright (c) 2026 Shane Curd, same license as this firmware ----
const uint8_t FWTinyBitmaps[] PROGMEM = {
  0xF4,0xC0,0xC0,0xE0,0x80,0x12,0x24,0x48,0x69,0xBD,0x96,0x4C,0x44,0x4E,0x69,0x12,
  0x4F,0xE1,0x61,0x96,0x26,0xAF,0x22,0xF8,0xE1,0x96,0x68,0xE9,0x96,0xF1,0x24,0x44,
  0x69,0x69,0x96,0x69,0x71,0x24,0x90,0xE1,0x60,0x40,0x69,0x9F,0x99,0xE9,0xE9,0x9E,
  0x78,0x88,0x87,0xE9,0x99,0x9E,0xF8,0xE8,0x8F,0xF8,0xE8,0x88,0x78,0xB9,0x97,0x99,
  0xF9,0x99,0xE4,0x44,0x4E,0x31,0x11,0x96,0x9A,0xCA,0x99,0x88,0x88,0x8F,0x9F,0xF9,
  0x99,0x9D,0xFB,0x99,0x69,0x99,0x96,0xE9,0xE8,0x88,0x69,0x99,0xB7,0xE9,0xEA,0x99,
  0x78,0x61,0x1E,0xF6,0x66,0x66,0x99,0x99,0x96,0x99,0x99,0x66,0x99,0x9F,0xF9,0x99,
  0x66,0x99,0x99,0x64,0x44,0xF1,0x24,0x8F,0xF0,0x61,0x77,0x88,0xE9,0x9E,0x78,0x87,
  0x11,0x79,0x97,0x6F,0x87,0x68,0xE8,0x88,0x79,0x97,0x1E,0x88,0xE9,0x99,0x40,0xC4,
  0x4E,0x20,0x22,0x22,0x2C,0x88,0xAC,0xA9,0x44,0x44,0x46,0xD5,0x6B,0x50,0xE9,0x99,
  0x69,0x96,0xE9,0x9E,0x88,0x79,0x97,0x11,0xBC,0x88,0x7C,0x3E,0x4E,0x44,0x60,0x99,
  0x97,0x99,0x96,0x8D,0x6A,0xA0,0x96,0x69,0x99,0x71,0x1E,0xF2,0x4F,
};
const GFXglyph FWTinyGlyphs[] PROGMEM = {
  {0,0,0,3,0,0},
  {0,1,6,2,0,-5},
  {1,0,0,5,0,0},
  {1,0,0,5,0,0},
  {1,0,0,5,0,0},
  {1,0,0,5,0,0},
  {1,0,0,5,0,0},
  {1,1,2,2,0,-5},
  {2,0,0,5,0,0},
  {2,0,0,5,0,0},
  {2,0,0,5,0,0},
  {2,0,0,5,0,0},
  {2,1,2,2,0,0},
  {3,3,1,4,0,-2},
  {4,1,1,2,0,0},
  {5,4,6,5,0,-5},
  {8,4,6,5,0,-5},
  {11,4,6,5,0,-5},
  {14,4,6,5,0,-5},
  {17,4,6,5,0,-5},
  {20,4,6,5,0,-5},
  {23,4,6,5,0,-5},
  {26,4,6,5,0,-5},
  {29,4,6,5,0,-5},
  {32,4,6,5,0,-5},
  {35,4,6,5,0,-5},
  {38,1,4,2,0,-3},
  {39,0,0,5,0,0},
  {39,0,0,5,0,0},
  {39,0,0,5,0,0},
  {39,0,0,5,0,0},
  {39,4,5,5,0,-5},
  {42,0,0,5,0,0},
  {42,4,6,5,0,-5},
  {45,4,6,5,0,-5},
  {48,4,6,5,0,-5},
  {51,4,6,5,0,-5},
  {54,4,6,5,0,-5},
  {57,4,6,5,0,-5},
  {60,4,6,5,0,-5},
  {63,4,6,5,0,-5},
  {66,4,6,4,0,-5},
  {69,4,6,5,0,-5},
  {72,4,6,5,0,-5},
  {75,4,6,5,0,-5},
  {78,4,6,5,0,-5},
  {81,4,6,5,0,-5},
  {84,4,6,5,0,-5},
  {87,4,6,5,0,-5},
  {90,4,6,5,0,-5},
  {93,4,6,5,0,-5},
  {96,4,6,5,0,-5},
  {99,4,6,5,0,-5},
  {102,4,6,5,0,-5},
  {105,4,6,5,0,-5},
  {108,4,6,5,0,-5},
  {111,4,6,5,0,-5},
  {114,4,6,5,0,-5},
  {117,4,6,5,0,-5},
  {120,0,0,5,0,0},
  {120,0,0,5,0,0},
  {120,0,0,5,0,0},
  {120,0,0,5,0,0},
  {120,4,1,5,0,1},
  {121,0,0,5,0,0},
  {121,4,4,5,0,-3},
  {123,4,6,5,0,-5},
  {126,4,4,5,0,-3},
  {128,4,6,5,0,-5},
  {131,4,4,5,0,-3},
  {133,4,6,5,0,-5},
  {136,4,6,5,0,-3},
  {139,4,6,5,0,-5},
  {142,4,6,4,0,-5},
  {145,4,8,4,0,-5},
  {149,4,6,5,0,-5},
  {152,4,6,4,0,-5},
  {155,5,4,6,0,-3},
  {158,4,4,5,0,-3},
  {160,4,4,5,0,-3},
  {162,4,6,5,0,-3},
  {165,4,6,5,0,-3},
  {168,4,4,5,0,-3},
  {170,4,4,5,0,-3},
  {172,4,5,4,0,-4},
  {175,4,4,5,0,-3},
  {177,4,4,5,0,-3},
  {179,5,4,6,0,-3},
  {182,4,4,5,0,-3},
  {184,4,6,5,0,-3},
  {187,4,4,5,0,-3},
  {189,0,0,5,0,0},
  {189,0,0,5,0,0},
  {189,0,0,5,0,0},
  {189,0,0,5,0,0},
};
const GFXfont FWTiny PROGMEM = {(uint8_t *)FWTinyBitmaps, (GFXglyph *)FWTinyGlyphs, 0x20, 0x7E, 8};

// ---- FlyoverWall city fonts: bitmap fonts generated from Liberation Sans, Mono and Serif (SIL Open Font License 1.1, see LICENSES file) ----
// Glyph data format is Adafruit_GFX's GFXfont. These replace the GNU FreeFont based fonts that shipped with Adafruit_GFX.

const uint8_t FWSansBold12Bitmaps[] PROGMEM = {
  0x3C,0x1E,0x0F,0x07,0x83,0xC1,0xE0,0x70,0x38,0x1C,0x0E,0x07,0x03,0x80,0x00,0x00,
  0xF0,0x78,0x3C,0x1E,0x00,0x39,0xE3,0x9E,0x39,0xE3,0x9E,0x39,0xC3,0x9C,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x06,0x18,0x0C,0x30,0x38,0xE0,0x71,0x80,0xC3,0x0F,0xFF,0x9F,0xFF,0x0E,0x38,0x1C,
  0x60,0x30,0xC0,0x61,0x87,0xFF,0xEF,0xFF,0xC6,0x18,0x0C,0x30,0x18,0x60,0x31,0xC0,
  0xE3,0x80,0x01,0x00,0x06,0x00,0x7F,0x81,0xFF,0x87,0xFF,0x8F,0x67,0x1C,0xCE,0x3D,
  0x80,0x7F,0x00,0x7F,0x80,0xFF,0xC0,0x7F,0xC0,0x3F,0xC0,0x67,0x9C,0xC7,0x79,0x8E,
  0x7B,0x3C,0xFF,0xF8,0xFF,0xE0,0x7F,0x00,0x30,0x00,0x60,0x00,0x00,0x00,0x1F,0x00,
  0xE0,0xFF,0x03,0x81,0xCE,0x0E,0x03,0x8E,0x1C,0x07,0x1C,0x70,0x1E,0x39,0xC0,0x1C,
  0x73,0x80,0x38,0xEE,0xFC,0x73,0xBB,0xFC,0x7F,0x77,0x38,0x7D,0xDE,0x70,0x07,0x38,
  0xF0,0x0E,0x70,0xE0,0x38,0xE3,0xC0,0xE1,0xE7,0x01,0xC1,0xCE,0x07,0x03,0xF8,0x0E,
  0x03,0xE0,0x03,0xF0,0x00,0xFF,0x00,0x1C,0xF0,0x07,0x8E,0x00,0xE1,0xC0,0x0E,0x70,
  0x01,0xFE,0x00,0x3F,0x00,0x0F,0x83,0x07,0xF8,0xF0,0xF7,0x1C,0x3C,0xF7,0x87,0x8F,
  0xE0,0xF0,0xFC,0x1E,0x0F,0x81,0xFF,0xFE,0x3F,0xFF,0xC1,0xF8,0x78,0x79,0xE7,0x9E,
  0x78,0xE0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x07,0x07,0x87,0x83,0xC3,
  0xC1,0xE0,0xF0,0x70,0x78,0x3C,0x1E,0x0F,0x07,0x83,0xC1,0xE0,0xF0,0x38,0x1E,0x0F,
  0x07,0x81,0xE0,0xF0,0x3C,0x0E,0xF0,0x3C,0x1E,0x07,0x83,0xC0,0xF0,0x78,0x3C,0x1E,
  0x0F,0x03,0x81,0xC0,0xE0,0x70,0x38,0x3C,0x1E,0x0F,0x07,0x87,0x83,0xC3,0xC1,0xE1,
  0xE0,0x0E,0x01,0xC1,0x32,0x7F,0xEF,0xFC,0x7E,0x0F,0xC3,0xFC,0x73,0x86,0x60,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x07,0x00,0x0E,0x00,
  0x1C,0x00,0x38,0x00,0x70,0x1F,0xFF,0x3F,0xFE,0x7F,0xFC,0x07,0x00,0x0E,0x00,0x1C,
  0x00,0x38,0x00,0x70,0x00,0x00,0x00,0x00,0x3C,0x78,0xF1,0xE1,0xC3,0x06,0x1C,0x7F,
  0x3F,0x9F,0xC0,0x00,0x00,0x00,0x00,0x00,0x3C,0x78,0xF1,0xE0,0x0E,0x1C,0x78,0xF1,
  0xC3,0x87,0x1E,0x3C,0x70,0xE1,0xC7,0x8F,0x1E,0x38,0x70,0xE3,0xC7,0x80,0x0F,0xC0,
  0x7F,0x83,0xFF,0x0F,0x1E,0x78,0x79,0xE1,0xE7,0x83,0x9E,0x0E,0x78,0x3D,0xE0,0xF7,
  0x83,0x9E,0x0E,0x78,0x79,0xE1,0xE3,0xC7,0x8F,0xFC,0x1F,0xE0,0x3F,0x00,0x07,0xC0,
  0x3F,0x01,0xFC,0x0F,0xF0,0x33,0xC0,0x8F,0x00,0x3C,0x00,0xF0,0x03,0xC0,0x0F,0x00,
  0x3C,0x00,0xF0,0x03,0xC0,0x0F,0x00,0x3C,0x0F,0xFF,0x7F,0xFD,0xFF,0xF0,0x0F,0xE0,
  0xFF,0xC3,0xFF,0x9F,0x1E,0x78,0x78,0x01,0xE0,0x07,0x80,0x3E,0x01,0xF0,0x0F,0x80,
  0x7C,0x03,0xE0,0x1F,0x00,0xF0,0x07,0xC0,0x1F,0xFF,0x7F,0xFD,0xFF,0xF0,0x0F,0xE0,
  0xFF,0xC3,0xFF,0x9E,0x1E,0x78,0x78,0x01,0xE0,0x0F,0x81,0xFC,0x07,0xC0,0x1F,0xC0,
  0x07,0x80,0x1F,0x00,0x3D,0xE1,0xF7,0x87,0x9F,0xFE,0x3F,0xF0,0x3F,0x80,0x01,0xF0,
  0x03,0xE0,0x0F,0xC0,0x1F,0x80,0x7F,0x01,0xFE,0x03,0xBC,0x0E,0x78,0x3C,0xF0,0x71,
  0xE1,0xC3,0xC3,0x87,0x8F,0xFF,0xDF,0xFF,0xBF,0xFF,0x00,0x78,0x00,0xF0,0x01,0xE0,
  0x3F,0xF8,0xFF,0xE3,0xFF,0x8E,0x00,0x78,0x01,0xE0,0x07,0xBE,0x1F,0xFC,0x7F,0xF9,
  0xF1,0xF0,0x03,0xC0,0x0F,0x00,0x3D,0xE0,0xF7,0x87,0x9F,0xFE,0x3F,0xF0,0x3F,0x00,
  0x07,0xC0,0x7F,0xC3,0xFF,0x0F,0x1E,0x78,0x79,0xE0,0x07,0xBE,0x1F,0xFC,0x7F,0xF9,
  0xF1,0xE7,0x83,0xDE,0x0F,0x78,0x3D,0xE1,0xE3,0xC7,0x8F,0xFE,0x1F,0xF0,0x1F,0x80,
  0x7F,0xF9,0xFF,0xE7,0xFF,0x80,0x1E,0x00,0x70,0x03,0xC0,0x1E,0x00,0x78,0x03,0xC0,
  0x0F,0x00,0x78,0x01,0xE0,0x07,0x00,0x3C,0x00,0xF0,0x03,0xC0,0x0F,0x00,0x3C,0x00,
  0x0F,0xE0,0xFF,0xC3,0xFF,0x9E,0x1E,0x78,0x79,0xE1,0xE3,0xC7,0x87,0xFC,0x1F,0xE0,
  0xFF,0xE7,0x87,0x9E,0x0F,0x78,0x3D,0xE0,0xF7,0x87,0xDF,0xFE,0x3F,0xF0,0x3F,0x80,
  0x0F,0xC0,0xFF,0x83,0xFF,0x1F,0x3E,0x78,0x79,0xE1,0xE7,0x83,0xDE,0x1F,0x78,0x7C,
  0xFF,0xF3,0xFF,0xC7,0xEE,0x00,0x39,0xE1,0xE7,0xCF,0x8F,0xFC,0x1F,0xE0,0x3F,0x00,
  0x3C,0x1E,0x0F,0x07,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0x07,0x83,0xC1,0xE0,
  0x3C,0x1E,0x0F,0x07,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0x07,0x83,0xC1,0xE0,
  0x30,0x18,0x1C,0x0C,0x00,0x00,0x0C,0x00,0x78,0x07,0xF0,0x7F,0xC3,0xFC,0x0F,0xE0,
  0x1E,0x00,0x3C,0x00,0x7F,0x00,0x7F,0x80,0x3F,0xE0,0x0F,0xE0,0x03,0xC0,0x01,0x80,
  0x00,0x00,0x00,0x7F,0xFC,0xFF,0xF9,0xFF,0xF0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x3F,0xFE,0x7F,0xFC,0xFF,0xF8,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x60,0x00,
  0xF0,0x01,0xFC,0x01,0xFF,0x00,0x7F,0x80,0x3F,0x80,0x0F,0x00,0x1E,0x01,0xFC,0x0F,
  0xF0,0xFF,0x83,0xF8,0x07,0x80,0x0C,0x00,0x00,0x00,0x00,0x00,0x07,0xF0,0x1F,0xF8,
  0x3F,0xFC,0x3C,0x3C,0x78,0x1E,0x78,0x1C,0x00,0x3C,0x00,0x7C,0x01,0xF0,0x01,0xE0,
  0x03,0xC0,0x03,0x80,0x00,0x00,0x00,0x00,0x07,0x80,0x07,0x80,0x07,0x80,0x07,0x80,
  0x00,0x3F,0xC0,0x00,0xFF,0xF8,0x00,0xF0,0x1E,0x00,0xE0,0x03,0x80,0xE0,0x00,0xE0,
  0xE1,0xF3,0x30,0x61,0xFF,0x9C,0x71,0xC3,0x86,0x31,0xC1,0xC3,0x18,0xE0,0xE1,0x9C,
  0x60,0x70,0xCE,0x30,0x38,0xE7,0x18,0x18,0x63,0x8C,0x1C,0x70,0xC7,0x1E,0x30,0x63,
  0xFB,0xF0,0x38,0xF8,0xF0,0x0C,0x00,0x00,0x07,0x80,0x0C,0x01,0xF0,0x3E,0x00,0x3F,
  0xFE,0x00,0x07,0xF8,0x00,0x01,0xF0,0x00,0x7E,0x00,0x0F,0xE0,0x01,0xFC,0x00,0x7B,
  0x80,0x0F,0x78,0x01,0xCF,0x00,0x78,0xE0,0x0F,0x1E,0x01,0xC3,0xC0,0x78,0x3C,0x0F,
  0xFF,0x83,0xFF,0xF0,0x7F,0xFF,0x0F,0x01,0xE3,0xE0,0x3C,0x78,0x03,0xCF,0x00,0x78,
  0x3F,0xFC,0x07,0xFF,0xE0,0xFF,0xFC,0x1E,0x07,0xC3,0xC0,0x78,0x78,0x1F,0x0F,0x03,
  0xC1,0xFF,0xF0,0x3F,0xFE,0x07,0xFF,0xE0,0xF0,0x1E,0x1E,0x03,0xE3,0xC0,0x3C,0x78,
  0x0F,0x8F,0x01,0xE1,0xFF,0xFC,0x3F,0xFF,0x07,0xFF,0x80,0x03,0xFC,0x01,0xFF,0xE0,
  0x7F,0xFE,0x1F,0x87,0xC3,0xC0,0x7C,0xF8,0x07,0x1E,0x00,0x03,0xC0,0x00,0x78,0x00,
  0x0F,0x00,0x01,0xE0,0x00,0x3C,0x00,0x07,0xC0,0x38,0x78,0x07,0x8F,0xC3,0xE0,0xFF,
  0xFC,0x0F,0xFF,0x00,0x7F,0x80,0x3F,0xF0,0x07,0xFF,0x80,0xFF,0xFC,0x1E,0x0F,0x83,
  0xC0,0xF8,0x78,0x0F,0x0F,0x01,0xF1,0xE0,0x1E,0x3C,0x03,0xC7,0x80,0x78,0xF0,0x0F,
  0x1E,0x03,0xE3,0xC0,0x78,0x78,0x1F,0x0F,0x07,0xC1,0xFF,0xF0,0x3F,0xFC,0x07,0xFF,
  0x00,0x3F,0xFF,0x1F,0xFF,0x8F,0xFF,0xC7,0x80,0x03,0xC0,0x01,0xE0,0x00,0xF0,0x00,
  0x7F,0xFC,0x3F,0xFE,0x1F,0xFF,0x0F,0x00,0x07,0x80,0x03,0xC0,0x01,0xE0,0x00,0xF0,
  0x00,0x7F,0xFE,0x3F,0xFF,0x1F,0xFF,0x80,0x3F,0xFE,0x3F,0xFE,0x3F,0xFE,0x3C,0x00,
  0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3F,0xFE,0x3F,0xFE,0x3F,0xFE,0x3C,0x00,0x3C,0x00,
  0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x03,0xFC,0x00,0xFF,
  0xF0,0x1F,0xFF,0x83,0xF0,0xFC,0x3C,0x03,0xC7,0xC0,0x38,0x78,0x00,0x07,0x80,0x00,
  0x78,0x00,0x07,0x81,0xFE,0x78,0x1F,0xE7,0x81,0xFE,0x7C,0x01,0xE3,0xE0,0x1E,0x3F,
  0x07,0xE1,0xFF,0xFC,0x0F,0xFF,0x80,0x3F,0xE0,0x3C,0x07,0x87,0x80,0xF0,0xF0,0x1E,
  0x1E,0x03,0xC3,0xC0,0x78,0x78,0x0F,0x0F,0x01,0xE1,0xFF,0xFC,0x3F,0xFF,0x87,0xFF,
  0xF0,0xF0,0x1E,0x1E,0x03,0xC3,0xC0,0x78,0x78,0x0F,0x0F,0x01,0xE1,0xE0,0x3C,0x3C,
  0x07,0x87,0x80,0xF0,0x3C,0x78,0xF1,0xE3,0xC7,0x8F,0x1E,0x3C,0x78,0xF1,0xE3,0xC7,
  0x8F,0x1E,0x3C,0x78,0x07,0xF8,0x1F,0xE0,0x7F,0x80,0x1E,0x00,0x78,0x01,0xE0,0x07,
  0x80,0x1E,0x00,0x78,0x01,0xE0,0x07,0x80,0x1E,0x70,0x7B,0xE1,0xE7,0x8F,0x1F,0xFC,
  0x3F,0xE0,0x7F,0x00,0x3C,0x07,0xC7,0x81,0xF0,0xF0,0x7C,0x1E,0x1F,0x03,0xC7,0xC0,
  0x79,0xF0,0x0F,0x7C,0x01,0xFF,0x00,0x3F,0xE0,0x07,0xFE,0x00,0xFB,0xE0,0x1E,0x3E,
  0x03,0xC3,0xC0,0x78,0x7C,0x0F,0x07,0xC1,0xE0,0x7C,0x3C,0x07,0xC7,0x80,0x78,0x3C,
  0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,
  0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3F,0xFE,0x3F,
  0xFE,0x3F,0xFE,0x3E,0x01,0xF0,0xF8,0x0F,0xC3,0xF0,0x3F,0x0F,0xC0,0xFC,0x3F,0x07,
  0xF0,0xFE,0x1F,0xC3,0xB8,0x7F,0x0E,0xE3,0xFC,0x3B,0xCE,0xF0,0xE7,0x3B,0xC3,0x9D,
  0xEF,0x0E,0x7F,0x3C,0x38,0xFC,0xF0,0xE3,0xF3,0xC3,0x8F,0x8F,0x0E,0x1E,0x3C,0x38,
  0x78,0xF0,0xE1,0xC3,0xC0,0x3C,0x03,0x87,0xC0,0x70,0xFC,0x0E,0x1F,0x81,0xC3,0xF8,
  0x38,0x7F,0x07,0x0E,0xF0,0xE1,0xCE,0x1C,0x39,0xE3,0x87,0x1E,0x70,0xE3,0xCE,0x1C,
  0x3D,0xC3,0x87,0xF8,0x70,0x7F,0x0E,0x0F,0xE1,0xC0,0xFC,0x38,0x0F,0x87,0x01,0xF0,
  0x03,0xFC,0x00,0xFF,0xF0,0x1F,0xFF,0x83,0xF0,0xFC,0x3C,0x03,0xC7,0xC0,0x3E,0x78,
  0x01,0xE7,0x80,0x1E,0x78,0x01,0xE7,0x80,0x1E,0x78,0x01,0xE7,0x80,0x1E,0x7C,0x03,
  0xE3,0xE0,0x3C,0x3F,0x0F,0xC1,0xFF,0xF8,0x0F,0xFF,0x00,0x3F,0xC0,0x3F,0xF8,0x1F,
  0xFF,0x0F,0xFF,0xC7,0x83,0xE3,0xC0,0xF1,0xE0,0x7C,0xF0,0x3E,0x78,0x1E,0x3C,0x1F,
  0x1F,0xFF,0x0F,0xFF,0x87,0xFF,0x03,0xC0,0x01,0xE0,0x00,0xF0,0x00,0x78,0x00,0x3C,
  0x00,0x1E,0x00,0x00,0x03,0xFC,0x00,0xFF,0xF0,0x1F,0xFF,0x83,0xF0,0xFC,0x3C,0x03,
  0xC7,0xC0,0x3E,0x78,0x01,0xE7,0x80,0x1E,0x78,0x01,0xE7,0x80,0x1E,0x78,0x01,0xE7,
  0x80,0x1E,0x7C,0x03,0xE3,0xC0,0x3C,0x3F,0x0F,0xC1,0xFF,0xF8,0x0F,0xFF,0x00,0x3F,
  0xC0,0x00,0x78,0x00,0x07,0xC0,0x00,0x3F,0xC0,0x03,0xFC,0x00,0x0F,0x80,0x3F,0xFC,
  0x07,0xFF,0xE0,0xFF,0xFE,0x1E,0x07,0xC3,0xC0,0x78,0x78,0x0F,0x8F,0x01,0xE1,0xE0,
  0x7C,0x3F,0xFF,0x07,0xFF,0xC0,0xFF,0xF0,0x1E,0x1E,0x03,0xC1,0xE0,0x78,0x3E,0x0F,
  0x03,0xC1,0xE0,0x7C,0x3C,0x07,0x87,0x80,0x78,0x07,0xF8,0x0F,0xFE,0x0F,0xFF,0x87,
  0x83,0xE7,0x80,0xF1,0xE0,0x00,0xF8,0x00,0x7F,0xC0,0x1F,0xFC,0x03,0xFF,0x00,0x1F,
  0xC0,0x01,0xE0,0x00,0xF3,0xC0,0x79,0xF0,0x7C,0x7F,0xFE,0x3F,0xFE,0x07,0xFC,0x00,
  0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,
  0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,
  0x03,0xC0,0x03,0xC0,0x78,0x07,0x8F,0x00,0xF1,0xE0,0x1E,0x3C,0x03,0xC7,0x80,0x78,
  0xF0,0x0F,0x1E,0x01,0xE3,0xC0,0x3C,0x78,0x07,0x8F,0x00,0xF1,0xE0,0x1E,0x3E,0x03,
  0xC3,0xC0,0x78,0x78,0x1F,0x0F,0x87,0xE0,0xFF,0xF8,0x0F,0xFE,0x00,0xFF,0x00,0xF0,
  0x07,0x9E,0x01,0xE7,0x80,0xF1,0xE0,0x3C,0x3C,0x0F,0x0F,0x07,0x83,0xC1,0xE0,0x78,
  0x78,0x1E,0x3C,0x07,0x8F,0x00,0xF3,0xC0,0x3D,0xE0,0x07,0x78,0x01,0xDC,0x00,0x7F,
  0x00,0x0F,0xC0,0x03,0xE0,0x00,0xF8,0x00,0xF0,0x3E,0x0F,0xF8,0x1F,0x07,0x9E,0x1F,
  0x83,0xCF,0x0F,0xC1,0xE7,0x87,0xF0,0xF3,0xC3,0xF8,0xF0,0xE1,0xDC,0x78,0x79,0xEE,
  0x3C,0x3C,0xE7,0x9C,0x1E,0x73,0xCE,0x07,0x38,0xEF,0x03,0xFC,0x77,0x81,0xFE,0x3B,
  0x80,0xFE,0x1F,0xC0,0x3F,0x0F,0xE0,0x1F,0x83,0xF0,0x0F,0xC1,0xF0,0x07,0xC0,0xF8,
  0x00,0x78,0x0F,0x0F,0x03,0xC3,0xC1,0xE0,0x78,0xF8,0x0F,0x3C,0x03,0xDE,0x00,0x7F,
  0x80,0x0F,0xC0,0x03,0xE0,0x00,0xFC,0x00,0x7F,0x80,0x3D,0xE0,0x0F,0x3C,0x07,0x8F,
  0x03,0xE1,0xE0,0xF0,0x7C,0x78,0x0F,0x3E,0x01,0xE0,0x78,0x07,0xBC,0x07,0x8F,0x07,
  0xC7,0x83,0xC1,0xE3,0xC0,0xF1,0xE0,0x3D,0xE0,0x0F,0xF0,0x07,0xF0,0x01,0xF8,0x00,
  0xF8,0x00,0x3C,0x00,0x1E,0x00,0x0F,0x00,0x07,0x80,0x03,0xC0,0x01,0xE0,0x00,0xF0,
  0x00,0x3F,0xFE,0x3F,0xFE,0x3F,0xFE,0x00,0x3C,0x00,0x78,0x00,0xF8,0x00,0xF0,0x01,
  0xE0,0x03,0xC0,0x07,0x80,0x0F,0x80,0x0F,0x00,0x1E,0x00,0x3C,0x00,0x7C,0x00,0x7F,
  0xFE,0x7F,0xFE,0x7F,0xFE,0x7F,0xBF,0xDF,0xCF,0x07,0x83,0xC1,0xE0,0xF0,0x78,0x3C,
  0x1E,0x0F,0x07,0x83,0xC1,0xE0,0xF0,0x78,0x3C,0x1E,0x0F,0x07,0x83,0xF9,0xFE,0xFF,
  0xF1,0xE1,0xC3,0x87,0x0E,0x1E,0x3C,0x38,0x70,0xE1,0xE3,0xC3,0x87,0x0E,0x1E,0x3C,
  0x78,0x70,0xFE,0x7F,0x1F,0x81,0xC0,0xE0,0x70,0x38,0x1C,0x0E,0x07,0x03,0x81,0xC0,
  0xE0,0x70,0x38,0x1C,0x0E,0x07,0x03,0x81,0xC0,0xE3,0xF3,0xF9,0xFC,0x07,0xC0,0x0F,
  0x80,0x3F,0x80,0x77,0x01,0xE7,0x03,0x8E,0x0F,0x0E,0x1C,0x1C,0x38,0x3C,0xE0,0x39,
  0xC0,0x78,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x7F,0xFF,0x78,0x1E,0x07,0x01,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0xC0,0x3F,0xE0,0xFF,
  0xC3,0xC3,0xC0,0x07,0x80,0x0F,0x07,0xFE,0x1F,0xFC,0x78,0x78,0xF0,0xF1,0xE3,0xE3,
  0xFF,0xE7,0xFB,0xE7,0xE3,0xC0,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,
  0x3D,0xF0,0x3F,0xF8,0x3F,0xFC,0x3C,0x3C,0x3C,0x1E,0x3C,0x1E,0x3C,0x1E,0x3C,0x1E,
  0x3C,0x1E,0x3C,0x1E,0x3C,0x3C,0x3F,0xFC,0x3F,0xF8,0x39,0xF0,0x0F,0xE0,0x7F,0xC3,
  0xFF,0x8F,0x1E,0x78,0x3D,0xE0,0x07,0x80,0x1E,0x00,0x78,0x01,0xE0,0xF3,0xC7,0x8F,
  0xFE,0x1F,0xF0,0x3F,0x80,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x0F,
  0xBC,0x1F,0xFC,0x3F,0xFC,0x7C,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,
  0x3C,0x78,0x3C,0x7C,0x7C,0x3F,0xFC,0x1F,0xFC,0x0F,0xBC,0x0F,0xC0,0x7F,0xC3,0xEF,
  0x9E,0x1E,0x78,0x39,0xFF,0xF7,0xFF,0xDE,0x00,0x78,0x01,0xE0,0x07,0xC3,0x8F,0xFE,
  0x1F,0xF0,0x3F,0x80,0x0F,0x8F,0xCF,0xC7,0x83,0xC7,0xFF,0xFE,0xFE,0x3C,0x1E,0x0F,
  0x07,0x83,0xC1,0xE0,0xF0,0x78,0x3C,0x1E,0x0F,0x00,0x0F,0x9C,0x1F,0xFC,0x3F,0xFC,
  0x7C,0x7C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x7C,0x7C,
  0x3F,0xFC,0x3F,0xFC,0x0F,0xBC,0x00,0x3C,0x3C,0x3C,0x3F,0xF8,0x1F,0xF8,0x0F,0xE0,
  0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3D,0xF0,0x3F,0xF8,0x3F,0xFC,
  0x3E,0x3C,0x3C,0x3C,0x3C,0x3C,0x3C,0x1C,0x3C,0x1C,0x3C,0x1C,0x3C,0x1C,0x3C,0x1C,
  0x3C,0x1C,0x3C,0x1C,0x3C,0x1C,0x3C,0x78,0xE0,0x00,0x07,0x8F,0x1E,0x3C,0x78,0xF1,
  0xE3,0xC7,0x8F,0x1E,0x3C,0x78,0xF0,0x1E,0x1E,0x1C,0x00,0x00,0x1E,0x1E,0x1E,0x1E,
  0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x1E,0x7C,0xFC,0xF8,0x3C,
  0x00,0x78,0x00,0xF0,0x01,0xE0,0x03,0xC0,0x07,0x87,0x8F,0x1E,0x1E,0x78,0x3D,0xE0,
  0x7F,0x80,0xFF,0x01,0xFE,0x03,0xFE,0x07,0xBC,0x0F,0x3C,0x1E,0x7C,0x3C,0x78,0x78,
  0x78,0xF0,0xF0,0x3C,0x78,0xF1,0xE3,0xC7,0x8F,0x1E,0x3C,0x78,0xF1,0xE3,0xC7,0x8F,
  0x1E,0x3C,0x78,0xF0,0x39,0xF1,0xF0,0x77,0xF7,0xF0,0xFF,0xFF,0xE1,0xE3,0xF3,0xC3,
  0xC3,0xC3,0xC7,0x87,0x87,0x8F,0x0F,0x0F,0x1E,0x1E,0x1E,0x3C,0x3C,0x3C,0x78,0x78,
  0x78,0xF0,0xF0,0xF1,0xE1,0xE1,0xE3,0xC3,0xC3,0xC7,0x87,0x87,0x80,0x39,0xF0,0x3B,
  0xF8,0x3F,0xFC,0x3E,0x3C,0x3C,0x3C,0x3C,0x3C,0x3C,0x1C,0x3C,0x1C,0x3C,0x1C,0x3C,
  0x1C,0x3C,0x1C,0x3C,0x1C,0x3C,0x1C,0x3C,0x1C,0x07,0xE0,0x1F,0xF8,0x3F,0xFC,0x3C,
  0x3C,0x78,0x1E,0x78,0x1E,0x78,0x1E,0x78,0x1E,0x78,0x1E,0x78,0x1E,0x3C,0x3C,0x3F,
  0xFC,0x1F,0xF8,0x07,0xE0,0x39,0xF0,0x3F,0xF8,0x3F,0xFC,0x3C,0x3C,0x3C,0x1E,0x3C,
  0x1E,0x3C,0x1E,0x3C,0x1E,0x3C,0x1E,0x3C,0x1E,0x3C,0x3C,0x3F,0xFC,0x3F,0xF8,0x3D,
  0xF0,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x0F,0xBC,0x1F,0xFC,0x3F,
  0xFC,0x7C,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x7C,
  0x7C,0x3F,0xFC,0x3F,0xFC,0x0F,0xBC,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,
  0x3C,0x39,0xCE,0xF3,0xFC,0xF8,0x3C,0x0F,0x03,0xC0,0xF0,0x3C,0x0F,0x03,0xC0,0xF0,
  0x3C,0x0F,0x00,0x0F,0xE0,0xFF,0xC3,0xFF,0x9E,0x0E,0x78,0x00,0xFE,0x03,0xFF,0x03,
  0xFE,0x01,0xF8,0x00,0xF7,0x03,0x9F,0xFE,0x3F,0xF0,0x7F,0x80,0x1C,0x0E,0x0F,0x1F,
  0xEF,0xF3,0xF8,0xF0,0x78,0x3C,0x1E,0x0F,0x07,0x83,0xC1,0xE0,0xFC,0x7F,0x1F,0x00,
  0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,0x78,0x3C,
  0x78,0x3C,0x7C,0x3C,0x3C,0x7C,0x3F,0xFC,0x1F,0xFC,0x0F,0x9C,0xF0,0x3D,0xE0,0x79,
  0xE0,0xF3,0xC3,0xC3,0x87,0x87,0x8F,0x0F,0x3C,0x0E,0x78,0x1E,0xE0,0x3F,0xC0,0x3F,
  0x80,0x7E,0x00,0xFC,0x00,0xF8,0x00,0x78,0x78,0x39,0xE1,0xF1,0xE7,0x8F,0xC7,0x8E,
  0x3F,0x1E,0x38,0xFC,0x70,0xF3,0xB9,0xC3,0xDC,0xEF,0x07,0x73,0xBC,0x1D,0xCE,0xE0,
  0x7F,0x1F,0x81,0xF8,0x7E,0x03,0xE1,0xF0,0x0F,0x87,0xC0,0x3E,0x0F,0x00,0x78,0x3C,
  0xF0,0xF0,0xF3,0xC0,0xF7,0x81,0xFE,0x01,0xF8,0x01,0xF0,0x03,0xE0,0x0F,0xE0,0x3F,
  0xC0,0xF3,0xC1,0xE3,0xC7,0x87,0x9E,0x07,0x80,0xF0,0x3C,0xF0,0x79,0xE0,0xF3,0xC3,
  0xC3,0xC7,0x87,0x8E,0x07,0x3C,0x0F,0x78,0x1E,0xE0,0x1D,0xC0,0x3F,0x80,0x7E,0x00,
  0x7C,0x00,0xF8,0x01,0xE0,0x03,0xC0,0x7F,0x00,0xFC,0x01,0xF0,0x00,0x7F,0xF3,0xFF,
  0x8F,0xFC,0x03,0xC0,0x3C,0x03,0xC0,0x3E,0x01,0xE0,0x1E,0x01,0xF0,0x0F,0x00,0xFF,
  0xE7,0xFF,0x3F,0xF8,0x07,0xC3,0xF1,0xF8,0x78,0x1E,0x07,0x81,0xE0,0x78,0x1E,0x07,
  0x83,0xC3,0xF0,0xF8,0x1F,0x01,0xE0,0x78,0x1E,0x07,0x81,0xE0,0x78,0x1E,0x07,0xE0,
  0xFC,0x1F,0x38,0x70,0xE1,0xC3,0x87,0x0E,0x1C,0x38,0x70,0xE1,0xC3,0x87,0x0E,0x1C,
  0x38,0x70,0xE1,0xC3,0x87,0x0E,0x1C,0x38,0xF8,0x3F,0x07,0xE0,0x78,0x1E,0x07,0x81,
  0xE0,0x78,0x1E,0x07,0x80,0xF0,0x3F,0x07,0xC3,0xF1,0xF0,0x78,0x1E,0x07,0x81,0xE0,
  0x78,0x1E,0x1F,0x8F,0xC3,0xE0,0x3E,0x00,0xFF,0x09,0xFF,0xF2,0x1F,0xE0,0x0F,0x80,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};
const GFXglyph FWSansBold12Glyphs[] PROGMEM = {
  {0,0,0,7,0,0},
  {0,9,18,9,0,-18},
  {21,12,18,12,0,-18},
  {48,15,18,14,0,-18},
  {82,15,23,14,0,-20},
  {126,23,18,23,0,-18},
  {178,19,18,19,0,-18},
  {221,6,18,6,0,-18},
  {235,9,24,9,0,-19},
  {262,9,24,9,0,-19},
  {289,11,18,10,0,-18},
  {314,15,16,15,0,-16},
  {344,7,8,7,0,-4},
  {351,9,8,9,0,-8},
  {360,7,4,7,0,-4},
  {364,7,20,7,0,-19},
  {382,14,18,14,0,-18},
  {414,14,18,14,0,-18},
  {446,14,18,14,0,-18},
  {478,14,18,14,0,-18},
  {510,15,18,14,0,-18},
  {544,14,18,14,0,-18},
  {576,14,18,14,0,-18},
  {608,14,18,14,0,-18},
  {640,14,18,14,0,-18},
  {672,14,18,14,0,-18},
  {704,9,14,9,0,-14},
  {720,9,18,9,0,-14},
  {741,15,16,15,0,-16},
  {771,15,14,15,0,-14},
  {798,15,16,15,0,-16},
  {828,16,18,16,0,-18},
  {864,25,22,25,0,-18},
  {933,19,18,19,0,-18},
  {976,19,18,19,0,-18},
  {1019,19,18,19,0,-18},
  {1062,19,18,19,0,-18},
  {1105,17,18,17,0,-18},
  {1144,16,18,16,0,-18},
  {1180,20,18,20,0,-18},
  {1225,19,18,19,0,-18},
  {1268,7,18,7,0,-18},
  {1284,14,18,14,0,-18},
  {1316,19,18,19,0,-18},
  {1359,16,18,16,0,-18},
  {1395,22,18,22,0,-18},
  {1445,19,18,19,0,-18},
  {1488,20,18,20,0,-18},
  {1533,17,18,17,0,-18},
  {1572,20,23,20,0,-18},
  {1630,19,18,19,0,-18},
  {1673,17,18,17,0,-18},
  {1712,16,18,16,0,-18},
  {1748,19,18,19,0,-18},
  {1791,18,18,17,0,-18},
  {1832,25,18,25,0,-18},
  {1889,18,18,17,0,-18},
  {1930,17,18,17,0,-18},
  {1969,16,18,16,0,-18},
  {2005,9,24,9,0,-19},
  {2032,7,20,7,0,-19},
  {2050,9,24,9,0,-19},
  {2077,15,18,15,0,-18},
  {2111,16,3,14,-1,0},
  {2117,9,19,9,0,-19},
  {2139,15,14,14,0,-14},
  {2166,16,19,16,0,-19},
  {2204,14,14,14,0,-14},
  {2229,16,19,16,0,-19},
  {2267,14,14,14,0,-14},
  {2292,9,19,9,0,-19},
  {2314,16,19,16,0,-14},
  {2352,16,19,16,0,-19},
  {2390,7,19,7,0,-19},
  {2407,8,24,7,-1,-19},
  {2431,15,19,14,0,-19},
  {2467,7,19,7,0,-19},
  {2484,23,14,23,0,-14},
  {2525,16,14,16,0,-14},
  {2553,16,14,16,0,-14},
  {2581,16,19,16,0,-14},
  {2619,16,19,16,0,-14},
  {2657,10,14,10,0,-14},
  {2675,14,14,14,0,-14},
  {2700,9,17,9,0,-17},
  {2720,16,14,16,0,-14},
  {2748,15,14,14,0,-14},
  {2775,22,14,20,-1,-14},
  {2814,15,14,14,0,-14},
  {2841,15,19,14,0,-14},
  {2877,13,14,13,0,-14},
  {2900,10,24,10,0,-19},
  {2930,7,25,7,0,-19},
  {2952,10,24,10,0,-19},
  {2982,15,12,15,0,-12},
};
const GFXfont FWSansBold12 PROGMEM = {(uint8_t *)FWSansBold12Bitmaps, (GFXglyph *)FWSansBold12Glyphs, 0x20, 0x7E, 29};

const uint8_t FWSans12Bitmaps[] PROGMEM = {
  0x38,0x70,0xE1,0xC3,0x87,0x0E,0x1C,0x38,0x30,0x60,0xC1,0x80,0x00,0x1C,0x38,0x70,
  0x63,0x31,0x98,0xCC,0x66,0x33,0x18,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x06,0x18,0x0C,0x30,0x10,0x40,0x20,0x80,0xC3,0x0F,0xFF,
  0x82,0x08,0x04,0x10,0x18,0x60,0x30,0xC0,0x61,0x80,0xC3,0x0F,0xFF,0xC6,0x18,0x0C,
  0x30,0x18,0x60,0x20,0x80,0x41,0x00,0x01,0x00,0x02,0x00,0x3F,0x81,0xFF,0x87,0x13,
  0x8E,0x23,0x98,0x40,0x38,0x80,0x71,0x00,0x7E,0x00,0x7F,0x80,0x1F,0xC0,0x13,0x80,
  0x23,0x80,0x43,0x30,0x86,0x61,0x1C,0xE2,0x70,0xFF,0xE0,0x7F,0x00,0x10,0x00,0x20,
  0x00,0x1E,0x00,0xC0,0x7E,0x03,0x81,0x86,0x06,0x03,0x0C,0x18,0x06,0x18,0x70,0x0C,
  0x30,0xC0,0x18,0x63,0x00,0x30,0xCE,0x00,0x3F,0x18,0xF0,0x3C,0x63,0xF0,0x00,0xCC,
  0x30,0x03,0x18,0x60,0x0C,0x30,0xC0,0x18,0x61,0x80,0x60,0xC3,0x01,0x81,0xC6,0x03,
  0x01,0xF8,0x0C,0x01,0xE0,0x03,0xE0,0x03,0xF8,0x03,0x86,0x01,0x83,0x00,0xC1,0x80,
  0x71,0x80,0x1B,0xC0,0x0F,0x80,0x0F,0x06,0x1F,0xC3,0x0C,0x61,0x8E,0x39,0xC6,0x0E,
  0xC3,0x03,0xE1,0x80,0xE0,0xE0,0xF8,0x3F,0xFF,0x87,0xC3,0xC0,0x73,0x9C,0xE7,0x30,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x03,0x03,0x03,0x81,0x81,0xC0,0xC0,0xE0,
  0x70,0x30,0x18,0x0C,0x06,0x03,0x01,0x80,0xC0,0x60,0x30,0x1C,0x06,0x03,0x80,0xC0,
  0x70,0x18,0x06,0xE0,0x38,0x0C,0x03,0x01,0xC0,0x60,0x30,0x1C,0x0E,0x03,0x01,0x80,
  0xC0,0x60,0x30,0x18,0x1C,0x0E,0x06,0x03,0x03,0x81,0x81,0x81,0xC0,0xC0,0x0C,0x03,
  0x00,0xC1,0xFF,0x3F,0x07,0x81,0xE0,0xCC,0x21,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x03,0x00,0x06,0x00,0x0C,0x00,0x18,0x00,0x30,
  0x1F,0xFF,0x3F,0xFE,0x01,0x80,0x03,0x00,0x06,0x00,0x0C,0x00,0x18,0x00,0x00,0x00,
  0x00,0x00,0x00,0x38,0x70,0xE0,0xC1,0x82,0x00,0x7F,0x3F,0x80,0x00,0x00,0x00,0x00,
  0x00,0x00,0x38,0x70,0xE0,0x06,0x06,0x0E,0x0C,0x0C,0x0C,0x1C,0x18,0x18,0x18,0x30,
  0x30,0x30,0x70,0x60,0x60,0x60,0xE0,0xC0,0x07,0xC0,0x7F,0x83,0x87,0x0C,0x0E,0x70,
  0x19,0xC0,0x67,0x01,0x98,0x06,0x60,0x19,0x80,0x66,0x01,0x9C,0x06,0x70,0x18,0xC0,
  0xE3,0x03,0x8E,0x1C,0x1F,0xE0,0x1F,0x00,0x03,0x80,0x3E,0x01,0xF8,0x0E,0xE0,0x03,
  0x80,0x0E,0x00,0x38,0x00,0xE0,0x03,0x80,0x0E,0x00,0x38,0x00,0xE0,0x03,0x80,0x0E,
  0x00,0x38,0x00,0xE0,0x3F,0xF8,0xFF,0xE0,0x0F,0xC0,0x7F,0xC3,0x87,0x0C,0x0E,0x30,
  0x38,0x00,0xE0,0x03,0x80,0x0C,0x00,0x60,0x07,0x80,0x38,0x01,0xC0,0x0E,0x00,0x70,
  0x03,0x80,0x0C,0x00,0x7F,0xF9,0xFF,0xE0,0x0F,0xC0,0x7F,0xC3,0x87,0x0C,0x0E,0x70,
  0x38,0x00,0xE0,0x03,0x00,0x1C,0x07,0xC0,0x1F,0x80,0x07,0x00,0x0E,0x00,0x19,0xC0,
  0x67,0x03,0x8E,0x1E,0x1F,0xF0,0x3F,0x00,0x00,0xE0,0x03,0x80,0x1E,0x00,0xF8,0x03,
  0x60,0x19,0x80,0xE6,0x03,0x18,0x18,0x60,0xE1,0x83,0x06,0x18,0x18,0x7F,0xFD,0xFF,
  0xF0,0x06,0x00,0x18,0x00,0x60,0x01,0x80,0x3F,0xF0,0xFF,0xC3,0x00,0x0C,0x00,0x30,
  0x00,0xC0,0x03,0x7C,0x0F,0xFC,0x38,0x78,0x00,0xE0,0x01,0x80,0x06,0x00,0x18,0x00,
  0x67,0x03,0x8E,0x1C,0x3F,0xF0,0x3F,0x00,0x07,0xC0,0x3F,0xC1,0xC3,0x0E,0x0E,0x30,
  0x00,0xC0,0x07,0x3C,0x1F,0xFC,0x78,0x39,0xC0,0xE7,0x01,0x9C,0x06,0x30,0x18,0xC0,
  0x63,0x83,0x87,0x1C,0x1F,0xF0,0x1F,0x00,0x7F,0xF9,0xFF,0xE0,0x03,0x80,0x0C,0x00,
  0x70,0x01,0x80,0x0C,0x00,0x30,0x01,0x80,0x06,0x00,0x30,0x00,0xC0,0x07,0x00,0x1C,
  0x00,0x60,0x01,0x80,0x06,0x00,0x18,0x00,0x0F,0xC0,0x7F,0xC3,0x83,0x0C,0x0E,0x30,
  0x38,0xC0,0xE3,0x03,0x8E,0x1C,0x0F,0xE0,0x7F,0x83,0x83,0x9C,0x06,0x70,0x19,0xC0,
  0x67,0x01,0x8E,0x0E,0x3F,0xF0,0x3F,0x00,0x0F,0xC0,0x7F,0x83,0x87,0x0C,0x0C,0x70,
  0x39,0xC0,0x67,0x01,0x9C,0x06,0x30,0x38,0xE1,0xE1,0xFD,0x83,0xE6,0x00,0x18,0x00,
  0xE3,0x03,0x0E,0x1C,0x1F,0xE0,0x3E,0x00,0x38,0x70,0xE0,0x00,0x00,0x00,0x00,0x00,
  0x00,0x01,0xC3,0x87,0x00,0x38,0x70,0xE0,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0xC3,
  0x87,0x06,0x0C,0x10,0x00,0x04,0x00,0x78,0x03,0xE0,0x3E,0x01,0xF0,0x0F,0x80,0x1C,
  0x00,0x3E,0x00,0x1F,0x00,0x0F,0x80,0x03,0xE0,0x01,0xE0,0x00,0x40,0x00,0x00,0x00,
  0x00,0x7F,0xFC,0xFF,0xF8,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0xFE,
  0x7F,0xFC,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x60,0x00,0xF0,0x00,0xFC,0x00,
  0x3E,0x00,0x1F,0x00,0x07,0x80,0x07,0x00,0x1E,0x01,0xF0,0x0F,0x80,0xFC,0x03,0xC0,
  0x06,0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0xE0,0x7F,0xC3,0xC7,0x9C,0x06,0x70,0x1C,
  0x00,0x70,0x01,0x80,0x0E,0x00,0x70,0x07,0x80,0x38,0x00,0xC0,0x03,0x00,0x00,0x00,
  0x00,0x01,0xC0,0x07,0x00,0x1C,0x00,0x00,0x1F,0xC0,0x00,0x3F,0xFC,0x00,0x1C,0x03,
  0x80,0x0C,0x00,0x30,0x06,0x00,0x06,0x03,0x07,0x89,0x81,0xC7,0xFE,0x30,0x61,0x87,
  0x8C,0x18,0xC0,0xE3,0x0C,0x70,0x38,0xC3,0x18,0x0E,0x30,0xC6,0x03,0x0C,0x31,0x80,
  0xC3,0x0C,0x60,0x70,0xC3,0x18,0x1C,0x60,0xC7,0x0F,0x38,0x38,0xFE,0xFC,0x06,0x1E,
  0x1E,0x01,0xC0,0x00,0x00,0x38,0x00,0x40,0x07,0x00,0x70,0x00,0xFF,0xF8,0x00,0x0F,
  0xF0,0x00,0x01,0xC0,0x00,0x78,0x00,0x3E,0x00,0x0D,0xC0,0x07,0x30,0x01,0xCC,0x00,
  0x63,0x80,0x38,0x60,0x0C,0x1C,0x07,0x07,0x01,0xC0,0xC0,0x7F,0xF8,0x3F,0xFE,0x0C,
  0x01,0xC7,0x00,0x71,0xC0,0x0C,0x60,0x03,0xB8,0x00,0x60,0x3F,0xF0,0x1F,0xFE,0x0E,
  0x07,0x87,0x01,0xC3,0x80,0xE1,0xC0,0x70,0xE0,0x38,0x70,0x38,0x3F,0xF8,0x1F,0xFE,
  0x0E,0x03,0x87,0x00,0xE3,0x80,0x71,0xC0,0x38,0xE0,0x1C,0x70,0x1C,0x3F,0xFE,0x1F,
  0xFC,0x00,0x01,0xFC,0x00,0xFF,0xE0,0x7C,0x3E,0x0E,0x01,0xC3,0x80,0x18,0x60,0x00,
  0x0C,0x00,0x03,0x80,0x00,0x70,0x00,0x0E,0x00,0x01,0xC0,0x00,0x18,0x00,0x03,0x80,
  0x00,0x70,0x03,0x07,0x00,0xE0,0x78,0x3C,0x07,0xFE,0x00,0x3F,0x80,0x3F,0xF0,0x07,
  0xFF,0x80,0xE0,0x78,0x1C,0x03,0x83,0x80,0x38,0x70,0x07,0x0E,0x00,0x61,0xC0,0x0C,
  0x38,0x01,0xC7,0x00,0x38,0xE0,0x06,0x1C,0x00,0xC3,0x80,0x38,0x70,0x07,0x0E,0x01,
  0xC1,0xC0,0xF0,0x3F,0xFC,0x07,0xFE,0x00,0x3F,0xFF,0x1F,0xFF,0x8E,0x00,0x07,0x00,
  0x03,0x80,0x01,0xC0,0x00,0xE0,0x00,0x70,0x00,0x3F,0xFE,0x1F,0xFF,0x0E,0x00,0x07,
  0x00,0x03,0x80,0x01,0xC0,0x00,0xE0,0x00,0x70,0x00,0x3F,0xFF,0x1F,0xFF,0x80,0x3F,
  0xFE,0x3F,0xFE,0x38,0x00,0x38,0x00,0x38,0x00,0x38,0x00,0x38,0x00,0x38,0x00,0x38,
  0x00,0x3F,0xFE,0x3F,0xFE,0x38,0x00,0x38,0x00,0x38,0x00,0x38,0x00,0x38,0x00,0x38,
  0x00,0x38,0x00,0x01,0xFC,0x00,0x7F,0xF0,0x1F,0x07,0x81,0xC0,0x3C,0x38,0x01,0x83,
  0x00,0x00,0x70,0x00,0x07,0x00,0x00,0x70,0x00,0x07,0x01,0xFC,0x70,0x1F,0xC3,0x00,
  0x0C,0x38,0x00,0xC3,0x80,0x0C,0x1C,0x01,0xC0,0xF0,0x7C,0x07,0xFF,0x00,0x1F,0xC0,
  0x38,0x03,0x87,0x00,0x70,0xE0,0x0E,0x1C,0x01,0xC3,0x80,0x38,0x70,0x07,0x0E,0x00,
  0xE1,0xC0,0x1C,0x3F,0xFF,0x87,0xFF,0xF0,0xE0,0x0E,0x1C,0x01,0xC3,0x80,0x38,0x70,
  0x07,0x0E,0x00,0xE1,0xC0,0x1C,0x38,0x03,0x87,0x00,0x70,0x38,0x70,0xE1,0xC3,0x87,
  0x0E,0x1C,0x38,0x70,0xE1,0xC3,0x87,0x0E,0x1C,0x38,0x70,0x07,0xE0,0x3F,0x00,0x18,
  0x00,0xC0,0x06,0x00,0x30,0x01,0x80,0x0C,0x00,0x60,0x03,0x00,0x18,0x00,0xC0,0x06,
  0x30,0x71,0x83,0x8E,0x38,0x3F,0xC0,0xF8,0x00,0x38,0x07,0x0E,0x03,0x83,0x81,0xC0,
  0xE0,0xE0,0x38,0x70,0x0E,0x38,0x03,0x9C,0x00,0xEE,0x00,0x3F,0x80,0x0F,0xF0,0x03,
  0x8E,0x00,0xE1,0xC0,0x38,0x70,0x0E,0x0E,0x03,0x81,0xC0,0xE0,0x38,0x38,0x07,0x0E,
  0x00,0xE0,0x38,0x00,0xE0,0x03,0x80,0x0E,0x00,0x38,0x00,0xE0,0x03,0x80,0x0E,0x00,
  0x38,0x00,0xE0,0x03,0x80,0x0E,0x00,0x38,0x00,0xE0,0x03,0x80,0x0E,0x00,0x3F,0xFC,
  0xFF,0xF0,0x3C,0x00,0xF0,0xF0,0x03,0xC3,0xC0,0x1F,0x0F,0x80,0x7C,0x36,0x01,0xF0,
  0xD8,0x0D,0xC3,0x30,0x37,0x0C,0xC0,0xDC,0x33,0x86,0x70,0xC6,0x19,0xC3,0x18,0xE7,
  0x0C,0x73,0x1C,0x30,0xCC,0x70,0xC3,0x61,0xC3,0x07,0x87,0x0C,0x1E,0x1C,0x30,0x70,
  0x70,0xC0,0xC1,0xC0,0x38,0x03,0x87,0x80,0x70,0xF8,0x0E,0x1F,0x01,0xC3,0x70,0x38,
  0x66,0x07,0x0C,0xE0,0xE1,0x8E,0x1C,0x30,0xC3,0x86,0x1C,0x70,0xC1,0xCE,0x18,0x19,
  0xC3,0x03,0xB8,0x60,0x37,0x0C,0x07,0xE1,0x80,0x7C,0x30,0x07,0x86,0x00,0xF0,0x01,
  0xFC,0x00,0x7F,0xF0,0x1F,0x07,0x81,0xC0,0x3C,0x38,0x01,0xC3,0x00,0x0E,0x70,0x00,
  0xE7,0x00,0x0E,0x70,0x00,0xE7,0x00,0x0E,0x70,0x00,0xE7,0x00,0x0E,0x30,0x00,0xC3,
  0x80,0x1C,0x1C,0x03,0x80,0xF0,0x78,0x07,0xFE,0x00,0x1F,0xC0,0x3F,0xF8,0x1F,0xFE,
  0x0E,0x03,0x87,0x00,0xE3,0x80,0x71,0xC0,0x38,0xE0,0x1C,0x70,0x0E,0x38,0x0E,0x1F,
  0xFE,0x0F,0xFE,0x07,0x00,0x03,0x80,0x01,0xC0,0x00,0xE0,0x00,0x70,0x00,0x38,0x00,
  0x1C,0x00,0x00,0x01,0xFC,0x00,0x7F,0xF0,0x1F,0x07,0x81,0xC0,0x3C,0x38,0x01,0xC3,
  0x00,0x0E,0x70,0x00,0xE7,0x00,0x0E,0x70,0x00,0xE7,0x00,0x0E,0x70,0x00,0xE7,0x00,
  0x0E,0x30,0x00,0xC3,0x80,0x1C,0x1C,0x03,0xC1,0xE0,0x78,0x07,0xFF,0x00,0x1F,0xC0,
  0x00,0x70,0x00,0x03,0x80,0x00,0x38,0x00,0x01,0xF8,0x00,0x0F,0x80,0x3F,0xFC,0x07,
  0xFF,0xC0,0xE0,0x1C,0x1C,0x01,0xC3,0x80,0x38,0x70,0x07,0x0E,0x00,0xE1,0xC0,0x1C,
  0x38,0x0F,0x07,0xFF,0xC0,0xFF,0xE0,0x1C,0x1C,0x03,0x81,0xC0,0x70,0x1C,0x0E,0x03,
  0x81,0xC0,0x38,0x38,0x03,0x87,0x00,0x70,0x07,0xF8,0x0F,0xFE,0x07,0x03,0x87,0x00,
  0xE3,0x00,0x01,0xC0,0x00,0xF0,0x00,0x3F,0x00,0x0F,0xF8,0x00,0xFF,0x00,0x07,0x80,
  0x00,0xE0,0x00,0x33,0x80,0x19,0xC0,0x1C,0x78,0x1C,0x1F,0xFC,0x03,0xFC,0x00,0x7F,
  0xFE,0x7F,0xFE,0x01,0x80,0x01,0x80,0x01,0x80,0x01,0x80,0x01,0x80,0x01,0x80,0x01,
  0x80,0x01,0x80,0x01,0x80,0x01,0x80,0x01,0x80,0x01,0x80,0x01,0x80,0x01,0x80,0x01,
  0x80,0x01,0x80,0x38,0x03,0x87,0x00,0x70,0xE0,0x0E,0x1C,0x01,0xC3,0x80,0x38,0x70,
  0x07,0x0E,0x00,0xE1,0xC0,0x1C,0x38,0x03,0x87,0x00,0x70,0xE0,0x0E,0x1C,0x01,0xC3,
  0x80,0x38,0x70,0x06,0x07,0x01,0xC0,0xF0,0x70,0x0F,0xFC,0x00,0x7E,0x00,0xE0,0x03,
  0x98,0x00,0xE7,0x00,0x31,0xC0,0x1C,0x38,0x06,0x0E,0x03,0x81,0x80,0xE0,0x70,0x30,
  0x1C,0x1C,0x03,0x06,0x00,0xE1,0x80,0x18,0xE0,0x07,0x30,0x00,0xDC,0x00,0x36,0x00,
  0x0F,0x80,0x01,0xE0,0x00,0x70,0x00,0xE0,0x1C,0x03,0x70,0x0E,0x03,0x98,0x0F,0x01,
  0xCE,0x07,0x80,0xC7,0x03,0x60,0x61,0x81,0xB0,0x70,0xE1,0x98,0x38,0x70,0xCE,0x18,
  0x18,0x63,0x0C,0x0C,0x71,0x8E,0x07,0x30,0xC6,0x03,0x98,0x73,0x00,0xCC,0x1B,0x80,
  0x6E,0x0D,0xC0,0x3E,0x06,0xC0,0x0F,0x01,0xE0,0x07,0x80,0xF0,0x03,0x80,0x70,0x00,
  0x70,0x07,0x1C,0x07,0x07,0x03,0x81,0x83,0x80,0xE3,0x80,0x39,0x80,0x0D,0xC0,0x07,
  0xC0,0x01,0xC0,0x00,0xF0,0x00,0xFC,0x00,0xE6,0x00,0x63,0x80,0x60,0xE0,0x70,0x30,
  0x70,0x1C,0x30,0x07,0x38,0x01,0xC0,0x70,0x03,0xB8,0x03,0x8E,0x03,0x83,0x81,0xC1,
  0xC1,0xC0,0x70,0xC0,0x18,0xE0,0x0E,0xE0,0x03,0xE0,0x00,0xF0,0x00,0x70,0x00,0x38,
  0x00,0x1C,0x00,0x0E,0x00,0x07,0x00,0x03,0x80,0x01,0xC0,0x00,0xE0,0x00,0x3F,0xFE,
  0x3F,0xFE,0x00,0x1C,0x00,0x38,0x00,0x30,0x00,0x70,0x00,0xE0,0x01,0xC0,0x01,0x80,
  0x03,0x80,0x07,0x00,0x0E,0x00,0x0C,0x00,0x1C,0x00,0x38,0x00,0x70,0x00,0x7F,0xFE,
  0x7F,0xFE,0x3E,0x3E,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
  0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x3E,0x3E,0xC0,0xC0,0x60,0x60,0x60,0x70,
  0x30,0x30,0x30,0x18,0x18,0x18,0x1C,0x0C,0x0C,0x0C,0x0E,0x06,0x06,0xF9,0xF0,0x60,
  0xC1,0x83,0x06,0x0C,0x18,0x30,0x60,0xC1,0x83,0x06,0x0C,0x18,0x30,0x60,0xC1,0x83,
  0x3E,0x7C,0x0F,0x00,0x78,0x07,0x60,0x33,0x03,0x8C,0x18,0x61,0xC1,0x8C,0x0C,0xE0,
  0x30,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x7F,0xFF,0x7F,0xFF,0x70,0x0C,0x03,0x00,
  0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x0F,0xC0,0x3F,0xC0,0xE1,0xC1,0x81,0x80,0x03,0x00,0x06,0x03,0xFC,0x1F,
  0xF8,0x70,0x30,0xE0,0x61,0xC1,0xE3,0x87,0xC3,0xFB,0xC3,0xE3,0x80,0x30,0x00,0xC0,
  0x03,0x00,0x0C,0x00,0x30,0x00,0xCF,0x83,0x7F,0x0F,0x0E,0x38,0x38,0xC0,0x63,0x01,
  0x8C,0x06,0x30,0x18,0xC0,0x63,0x01,0x8E,0x0E,0x38,0x38,0xDF,0xC3,0x3E,0x00,0x0F,
  0xC0,0xFF,0x0E,0x1C,0x60,0x67,0x00,0x38,0x01,0xC0,0x0E,0x00,0x70,0x03,0x80,0x0C,
  0x0C,0x70,0xE1,0xFE,0x07,0xE0,0x00,0x38,0x00,0xE0,0x03,0x80,0x0E,0x00,0x38,0x3E,
  0xE1,0xFF,0x8E,0x1E,0x70,0x39,0xC0,0xE7,0x03,0x9C,0x0E,0x70,0x39,0xC0,0xE7,0x03,
  0x9C,0x0E,0x38,0x78,0xFF,0xE0,0xFB,0x80,0x0F,0xC0,0x7F,0x83,0x87,0x0C,0x0E,0x70,
  0x19,0xC0,0x67,0xFF,0x9F,0xFE,0x70,0x01,0xC0,0x03,0x01,0x8E,0x0E,0x1F,0xF0,0x3F,
  0x00,0x0E,0x1E,0x38,0x38,0x38,0xFE,0x7E,0x38,0x38,0x38,0x38,0x38,0x38,0x38,0x38,
  0x38,0x38,0x38,0x38,0x0F,0xB8,0x7F,0xE3,0x87,0x9C,0x0E,0x70,0x39,0xC0,0xE7,0x03,
  0x9C,0x0E,0x70,0x39,0xC0,0xE7,0x03,0x8E,0x1E,0x3F,0xF8,0x3C,0xE0,0x03,0x8C,0x0C,
  0x38,0x70,0x7F,0x80,0xFC,0x00,0x30,0x00,0xC0,0x03,0x00,0x0C,0x00,0x30,0x00,0xCF,
  0x83,0x7F,0x0F,0x0E,0x38,0x38,0xC0,0xE3,0x03,0x8C,0x0E,0x30,0x38,0xC0,0xE3,0x03,
  0x8C,0x0E,0x30,0x38,0xC0,0xE3,0x03,0x80,0x30,0xC0,0x00,0x00,0xC3,0x0C,0x30,0xC3,
  0x0C,0x30,0xC3,0x0C,0x30,0xC3,0x00,0x18,0x30,0x00,0x00,0x03,0x06,0x0C,0x18,0x30,
  0x60,0xC1,0x83,0x06,0x0C,0x18,0x30,0x60,0xC1,0x87,0x3E,0x78,0x30,0x00,0xC0,0x03,
  0x00,0x0C,0x00,0x30,0x00,0xC0,0xC3,0x06,0x0C,0x38,0x31,0xC0,0xCE,0x03,0x70,0x0F,
  0xC0,0x3F,0x00,0xEE,0x03,0x1C,0x0C,0x38,0x30,0xE0,0xC1,0xC3,0x03,0x80,0x30,0xC3,
  0x0C,0x30,0xC3,0x0C,0x30,0xC3,0x0C,0x30,0xC3,0x0C,0x30,0xC3,0x00,0x33,0xC3,0xC0,
  0xDF,0xBF,0x83,0x87,0x87,0x0E,0x0E,0x1C,0x30,0x30,0x30,0xC0,0xC0,0xC3,0x03,0x03,
  0x0C,0x0C,0x0C,0x30,0x30,0x30,0xC0,0xC0,0xC3,0x03,0x03,0x0C,0x0C,0x0C,0x30,0x30,
  0x30,0xC0,0xC0,0xC0,0x33,0xE0,0xDF,0xC3,0xC3,0x8E,0x0E,0x30,0x38,0xC0,0xE3,0x03,
  0x8C,0x0E,0x30,0x38,0xC0,0xE3,0x03,0x8C,0x0E,0x30,0x38,0xC0,0xE0,0x0F,0xC0,0x7F,
  0xC3,0x83,0x0C,0x0E,0x70,0x19,0xC0,0x67,0x01,0x9C,0x06,0x70,0x19,0xC0,0x63,0x03,
  0x8E,0x0C,0x1F,0xF0,0x3F,0x00,0x33,0xE0,0xDF,0xC3,0xC3,0x8E,0x0E,0x30,0x18,0xC0,
  0x63,0x01,0x8C,0x06,0x30,0x18,0xC0,0x63,0x83,0x8E,0x0E,0x37,0xF0,0xCF,0x83,0x00,
  0x0C,0x00,0x30,0x00,0xC0,0x03,0x00,0x00,0x0F,0xB8,0x7F,0xE3,0x87,0x9C,0x0E,0x70,
  0x39,0xC0,0xE7,0x03,0x9C,0x0E,0x70,0x39,0xC0,0xE7,0x03,0x8E,0x1E,0x3F,0xF8,0x3E,
  0xE0,0x03,0x80,0x0E,0x00,0x38,0x00,0xE0,0x03,0x80,0x37,0x1B,0x8F,0x07,0x03,0x01,
  0x80,0xC0,0x60,0x30,0x18,0x0C,0x06,0x03,0x01,0x80,0x1F,0x81,0xFF,0x1C,0x1C,0xE0,
  0x47,0x00,0x1E,0x00,0x7E,0x00,0xFC,0x00,0xF0,0x01,0x98,0x0C,0xE0,0xE3,0xFE,0x0F,
  0xE0,0x10,0x30,0x30,0xFE,0x7E,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x38,
  0x3E,0x1E,0x30,0x38,0xC0,0xE3,0x03,0x8C,0x0E,0x30,0x38,0xC0,0xE3,0x03,0x8C,0x0E,
  0x30,0x38,0xC0,0xE3,0x03,0x8E,0x1E,0x3F,0xF8,0x3C,0xE0,0xE0,0x3B,0x01,0x98,0x0C,
  0xE0,0xE3,0x06,0x18,0x30,0xE3,0x83,0x18,0x18,0xC0,0xEC,0x03,0x60,0x1F,0x00,0xF0,
  0x03,0x80,0x60,0x70,0x77,0x07,0x06,0x30,0xF0,0x63,0x0D,0x86,0x30,0xD8,0xE3,0x8D,
  0x8C,0x19,0x98,0xC1,0x98,0xCC,0x19,0x8D,0xC0,0xD8,0xD8,0x0F,0x0D,0x80,0xF0,0x78,
  0x0F,0x07,0x00,0x70,0x70,0x60,0x73,0x83,0x0E,0x38,0x31,0x80,0xD8,0x07,0xC0,0x1C,
  0x00,0xE0,0x0F,0x80,0xEE,0x06,0x30,0x61,0xC7,0x07,0x30,0x18,0xE0,0x3B,0x01,0x98,
  0x0C,0xE0,0xE3,0x06,0x1C,0x30,0x63,0x83,0x18,0x1C,0xC0,0x6C,0x03,0x60,0x1F,0x00,
  0x70,0x03,0x80,0x1C,0x00,0xC0,0x0C,0x03,0xE0,0x1E,0x00,0x7F,0xF1,0xFF,0x00,0x38,
  0x03,0x80,0x18,0x01,0xC0,0x1C,0x01,0xC0,0x0E,0x00,0xE0,0x0E,0x00,0x60,0x07,0xFF,
  0x3F,0xF8,0x07,0x07,0x87,0x03,0x01,0x80,0xC0,0x60,0x30,0x18,0x0C,0x0E,0x1E,0x07,
  0x01,0xC0,0x60,0x30,0x18,0x0C,0x06,0x03,0x01,0x80,0xE0,0x3C,0x0E,0x38,0x70,0xE1,
  0xC3,0x87,0x0E,0x1C,0x38,0x70,0xE1,0xC3,0x87,0x0E,0x1C,0x38,0x70,0xE1,0xC3,0x87,
  0x0E,0x1C,0x38,0xF0,0x3C,0x06,0x03,0x01,0xC0,0xE0,0x70,0x38,0x1C,0x0E,0x03,0x80,
  0xE0,0xF0,0x60,0x70,0x38,0x1C,0x0E,0x07,0x03,0x81,0x80,0xC1,0xE1,0xE0,0x3E,0x00,
  0xFF,0x09,0x87,0xF0,0x03,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,
};
const GFXglyph FWSans12Glyphs[] PROGMEM = {
  {0,0,0,7,0,0},
  {0,7,18,7,0,-18},
  {16,9,18,9,0,-18},
  {37,15,18,14,0,-18},
  {71,15,22,14,0,-20},
  {113,23,18,23,0,-18},
  {165,17,18,17,0,-18},
  {204,5,18,5,0,-18},
  {216,9,24,9,0,-19},
  {243,9,24,9,0,-19},
  {270,10,18,10,0,-18},
  {293,15,16,15,0,-16},
  {323,7,6,7,0,-3},
  {329,9,8,9,0,-8},
  {338,7,3,7,0,-3},
  {341,8,19,7,0,-19},
  {360,14,18,14,0,-18},
  {392,14,18,14,0,-18},
  {424,14,18,14,0,-18},
  {456,14,18,14,0,-18},
  {488,14,18,14,0,-18},
  {520,14,18,14,0,-18},
  {552,14,18,14,0,-18},
  {584,14,18,14,0,-18},
  {616,14,18,14,0,-18},
  {648,14,18,14,0,-18},
  {680,7,14,7,0,-14},
  {693,7,17,7,0,-14},
  {708,15,15,15,0,-15},
  {737,15,13,15,0,-13},
  {762,15,15,15,0,-15},
  {791,14,18,14,0,-18},
  {823,26,23,26,0,-19},
  {898,18,18,17,0,-18},
  {939,17,18,17,0,-18},
  {978,19,18,19,0,-18},
  {1021,19,18,19,0,-18},
  {1064,17,18,17,0,-18},
  {1103,16,18,16,0,-18},
  {1139,20,18,20,0,-18},
  {1184,19,18,19,0,-18},
  {1227,7,18,7,0,-18},
  {1243,13,18,13,0,-18},
  {1273,18,18,17,0,-18},
  {1314,14,18,14,0,-18},
  {1346,22,18,22,0,-18},
  {1396,19,18,19,0,-18},
  {1439,20,18,20,0,-18},
  {1484,17,18,17,0,-18},
  {1523,20,23,20,0,-18},
  {1581,19,18,19,0,-18},
  {1624,17,18,17,0,-18},
  {1663,16,18,16,0,-18},
  {1699,19,18,19,0,-18},
  {1742,18,18,17,0,-18},
  {1783,25,18,25,0,-18},
  {1840,17,18,17,0,-18},
  {1879,17,18,17,0,-18},
  {1918,16,18,16,0,-18},
  {1954,8,24,7,0,-19},
  {1978,8,19,7,0,-19},
  {1997,7,24,7,0,-19},
  {2018,13,18,12,0,-18},
  {2048,16,6,14,-1,0},
  {2060,9,19,9,0,-19},
  {2082,15,14,14,0,-14},
  {2109,14,19,14,0,-19},
  {2143,13,14,13,0,-14},
  {2166,14,19,14,0,-19},
  {2200,14,14,14,0,-14},
  {2225,8,19,7,0,-19},
  {2244,14,19,14,0,-14},
  {2278,14,19,14,0,-19},
  {2312,6,19,6,0,-19},
  {2327,7,24,6,-1,-19},
  {2348,14,19,13,0,-19},
  {2382,6,19,6,0,-19},
  {2397,22,14,22,0,-14},
  {2436,14,14,14,0,-14},
  {2461,14,14,14,0,-14},
  {2486,14,19,14,0,-14},
  {2520,14,19,14,0,-14},
  {2554,9,14,9,0,-14},
  {2570,13,14,13,0,-14},
  {2593,8,17,7,0,-17},
  {2610,14,14,14,0,-14},
  {2635,13,14,13,0,-14},
  {2658,20,14,19,-1,-14},
  {2693,13,14,13,0,-14},
  {2716,13,19,13,0,-14},
  {2747,13,14,13,0,-14},
  {2770,9,24,9,0,-19},
  {2797,7,25,7,0,-19},
  {2819,9,24,9,0,-19},
  {2846,15,11,15,0,-11},
};
const GFXfont FWSans12 PROGMEM = {(uint8_t *)FWSans12Bitmaps, (GFXglyph *)FWSans12Glyphs, 0x20, 0x7E, 29};

const uint8_t FWSansBold9Bitmaps[] PROGMEM = {
  0x38,0xE3,0x8E,0x38,0xE3,0x0C,0x30,0x03,0x8E,0x38,0x77,0x3B,0x9D,0xCE,0xE7,0x70,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x08,0xC3,0x10,0x66,0x0C,0xC7,0xFC,
  0xFF,0x8C,0x41,0x98,0xFF,0xCF,0xF1,0x88,0x33,0x06,0x60,0x00,0x00,0x80,0xFC,0x3F,
  0xC7,0x5C,0xCB,0x9D,0x03,0xF0,0x3F,0x81,0xF8,0x17,0x72,0x6F,0x5C,0xFF,0x8F,0xE0,
  0x20,0x04,0x00,0x3C,0x1C,0x3F,0x0C,0x39,0x8C,0x1C,0xCE,0x0E,0x66,0x07,0x36,0xF1,
  0xFF,0xFC,0x7B,0x66,0x03,0x33,0x83,0x99,0x81,0x8C,0xC1,0x87,0xE1,0xC1,0xE0,0x0F,
  0x80,0x3F,0x01,0xCC,0x07,0x30,0x1F,0x80,0x7C,0x03,0xE3,0x1F,0xCC,0x77,0x71,0x8F,
  0x87,0x1E,0x1F,0xFE,0x1F,0x38,0x73,0x9C,0xE6,0x00,0x00,0x00,0x00,0x00,0x00,0x1C,
  0x38,0xE1,0xC7,0x0E,0x1C,0x38,0x70,0xE1,0xC3,0x87,0x0E,0x0E,0x1C,0x1C,0x38,0xE1,
  0xC7,0x0E,0x38,0xE3,0x86,0x1C,0x71,0x8E,0x38,0xE3,0x9C,0x73,0x80,0x18,0x18,0xFE,
  0xFE,0x3C,0x6E,0x64,0x00,0x00,0x00,0x00,0x00,0x00,0x0E,0x01,0xC0,0x38,0x07,0x07,
  0xFC,0xFF,0x83,0x80,0x70,0x0E,0x01,0xC0,0x00,0x00,0x73,0x9C,0x63,0x30,0x7D,0xF0,
  0x00,0x00,0x00,0x73,0x9C,0x18,0xE3,0x8E,0x30,0xC7,0x1C,0x71,0x86,0x38,0xE3,0x80,
  0x1F,0x07,0xF1,0xCE,0x38,0xE7,0x1C,0xE3,0x9C,0x73,0x8E,0x71,0xCE,0x39,0xCE,0x1F,
  0xC1,0xF0,0x1E,0x07,0xC1,0xF8,0x27,0x00,0xE0,0x1C,0x03,0x80,0x70,0x0E,0x01,0xC0,
  0x38,0x3F,0xE7,0xFC,0x1F,0x07,0xF1,0xCF,0x38,0xE0,0x1C,0x07,0x01,0xC0,0x70,0x3C,
  0x07,0x01,0xC0,0x3F,0xEF,0xFC,0x1F,0x0F,0xF1,0xCF,0x38,0xE0,0x38,0x1E,0x03,0xE0,
  0x1E,0x01,0xDC,0x39,0xCF,0x3F,0xC3,0xF0,0x07,0x80,0xF0,0x3E,0x0F,0xC1,0xB8,0x67,
  0x1C,0xE7,0x1C,0xFF,0xFF,0xFC,0x0E,0x01,0xC0,0x38,0x7F,0x8F,0xF1,0xC0,0x38,0x07,
  0xF0,0xFF,0x1C,0xF0,0x0E,0x01,0xCE,0x39,0xCF,0x3F,0xC1,0xF0,0x1F,0x07,0xF1,0xEE,
  0x38,0x07,0x00,0xFE,0x1F,0xE3,0x8E,0x71,0xCE,0x39,0xCF,0x1F,0xC1,0xF0,0x7F,0xCF,
  0xF8,0x07,0x01,0xC0,0x30,0x0E,0x03,0x80,0x70,0x1C,0x03,0x80,0x70,0x0E,0x01,0xC0,
  0x3F,0x0F,0xF1,0xC7,0x38,0xE7,0x38,0x7E,0x0F,0xE3,0x8E,0x71,0xDE,0x39,0xC7,0x3F,
  0xC3,0xF0,0x3F,0x0F,0xF1,0xCE,0x38,0xE7,0x1C,0xE7,0x9F,0xF1,0xFE,0x01,0xC0,0x39,
  0xCE,0x3F,0xC3,0xE0,0x38,0xE3,0x80,0x00,0x00,0x0E,0x38,0xE0,0x38,0xE3,0x80,0x00,
  0x00,0x0E,0x38,0xE1,0x84,0x30,0x00,0x40,0x78,0x7F,0x3F,0x07,0x00,0xE0,0x1F,0x80,
  0xFE,0x03,0xC0,0x08,0x00,0x00,0x7F,0xCF,0xF8,0x00,0x00,0x07,0xFC,0xFF,0x80,0x00,
  0x00,0x00,0x00,0x60,0x0F,0x01,0xFC,0x07,0xE0,0x1C,0x03,0x83,0xF3,0xF8,0x78,0x0C,
  0x00,0x00,0x00,0x1F,0x83,0xFC,0x79,0xC7,0x0E,0x01,0xE0,0x1C,0x07,0x80,0xF0,0x0E,
  0x00,0x00,0x0E,0x00,0xE0,0x0E,0x00,0x01,0xFC,0x00,0xFF,0xC0,0x30,0x0C,0x0C,0xF6,
  0xC3,0x3B,0xD8,0x6C,0x31,0x19,0x86,0x33,0x30,0xC4,0x66,0x19,0x8C,0xC7,0x31,0x9F,
  0xFC,0x31,0xEF,0x03,0x00,0x00,0x70,0x08,0x07,0xFF,0x00,0x3F,0x80,0x07,0x80,0x1E,
  0x00,0xFC,0x03,0xF0,0x1D,0xC0,0x73,0x81,0xCE,0x0E,0x38,0x3F,0xF0,0xFF,0xC7,0x07,
  0x1C,0x0E,0xF0,0x38,0x7F,0xE1,0xFF,0xC7,0x07,0x1C,0x1C,0x70,0x71,0xFF,0x87,0xFF,
  0x1C,0x1E,0x70,0x39,0xC0,0xE7,0x07,0x9F,0xFC,0x7F,0xE0,0x0F,0xE0,0xFF,0xC3,0xC7,
  0x9C,0x0E,0x70,0x01,0xC0,0x07,0x00,0x1C,0x00,0x70,0x01,0xE0,0xE3,0xC7,0x87,0xFC,
  0x0F,0xE0,0x7F,0xC1,0xFF,0x87,0x1F,0x1C,0x1E,0x70,0x39,0xC0,0xE7,0x03,0x9C,0x0E,
  0x70,0x39,0xC1,0xC7,0x0F,0x1F,0xF8,0x7F,0xC0,0x7F,0xF3,0xFF,0x9C,0x00,0xE0,0x07,
  0x00,0x3F,0xF1,0xFF,0x8E,0x00,0x70,0x03,0x80,0x1C,0x00,0xFF,0xE7,0xFF,0x00,0x7F,
  0xE7,0xFE,0x70,0x07,0x00,0x70,0x07,0xFE,0x7F,0xE7,0x00,0x70,0x07,0x00,0x70,0x07,
  0x00,0x70,0x00,0x0F,0xE0,0x3F,0xE0,0xF1,0xE3,0xC1,0xC7,0x00,0x0E,0x00,0x1C,0x3F,
  0x38,0x7E,0x70,0x1C,0xF0,0x38,0xF1,0xF0,0xFF,0xC0,0xFE,0x00,0x70,0x39,0xC0,0xE7,
  0x03,0x9C,0x0E,0x70,0x39,0xFF,0xE7,0xFF,0x9C,0x1E,0x70,0x39,0xC0,0xE7,0x03,0x9C,
  0x0E,0x70,0x38,0x73,0x9C,0xE7,0x39,0xCE,0x73,0x9C,0xE7,0x00,0x0F,0x81,0xF0,0x0E,
  0x01,0xC0,0x38,0x07,0x00,0xE0,0x1C,0x03,0x9C,0x73,0xCE,0x3F,0xC3,0xE0,0x70,0x79,
  0xC3,0xC7,0x1E,0x1C,0xF0,0x77,0x81,0xFC,0x07,0xF0,0x1E,0xE0,0x71,0xC1,0xC7,0x87,
  0x0F,0x1C,0x1E,0x70,0x38,0x70,0x07,0x00,0x70,0x07,0x00,0x70,0x07,0x00,0x70,0x07,
  0x00,0x70,0x07,0x00,0x70,0x07,0xFE,0x7F,0xE0,0x78,0x1E,0x7C,0x3E,0x7C,0x3E,0x7C,
  0x3E,0x7E,0x7E,0x7E,0x6E,0x76,0x6E,0x77,0xEE,0x77,0xEE,0x73,0xCE,0x73,0xCE,0x73,
  0xCE,0x71,0x8E,0x78,0x39,0xE0,0xE7,0xC3,0x9F,0x8E,0x7E,0x39,0xDC,0xE7,0x73,0x9C,
  0xEE,0x71,0xB9,0xC7,0xE7,0x0F,0x9C,0x3E,0x70,0x78,0x0F,0xE0,0x3F,0xE0,0xF1,0xE3,
  0xC1,0xE7,0x01,0xCE,0x03,0x9C,0x07,0x38,0x0E,0x70,0x1C,0xF0,0x70,0xF1,0xE0,0xFF,
  0x80,0xFC,0x00,0x7F,0xC3,0xFF,0x1C,0x3C,0xE0,0xE7,0x07,0x38,0x79,0xFF,0x8F,0xF8,
  0x70,0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x00,0x0F,0xE0,0x3F,0xE0,0xF1,0xE3,0xC1,
  0xE7,0x01,0xCE,0x03,0x9C,0x07,0x38,0x0E,0x70,0x1C,0xF0,0x78,0xF1,0xE0,0xFF,0x80,
  0xFE,0x00,0x78,0x00,0x70,0x00,0xFC,0x00,0xF8,0x7F,0xE1,0xFF,0xC7,0x07,0x9C,0x0E,
  0x70,0x39,0xC1,0xC7,0xFF,0x1F,0xF0,0x71,0xE1,0xC3,0x87,0x07,0x1C,0x1E,0x70,0x38,
  0x1F,0xC1,0xFF,0x1E,0x38,0xE0,0xE7,0x80,0x1F,0xC0,0x7F,0x80,0x7E,0x00,0x73,0x83,
  0x9E,0x3C,0xFF,0xC1,0xFC,0x00,0xFF,0xFF,0xFF,0x0E,0x00,0xE0,0x0E,0x00,0xE0,0x0E,
  0x00,0xE0,0x0E,0x00,0xE0,0x0E,0x00,0xE0,0x0E,0x00,0x70,0x39,0xC0,0xE7,0x03,0x9C,
  0x0E,0x70,0x39,0xC0,0xE7,0x03,0x9C,0x0E,0x70,0x39,0xC1,0xC3,0xCF,0x0F,0xF8,0x0F,
  0xC0,0xE0,0x7B,0x83,0x9C,0x1C,0xE1,0xC3,0x8E,0x1C,0x70,0xE7,0x03,0xB8,0x1D,0xC0,
  0xFC,0x03,0xE0,0x1E,0x00,0x70,0x00,0xE1,0xE1,0xF8,0x78,0x7F,0x1E,0x39,0xCF,0xCE,
  0x73,0xF3,0x9C,0xFC,0xE3,0x33,0x30,0xEC,0xDC,0x3F,0x3F,0x0F,0xCF,0xC1,0xE1,0xE0,
  0x78,0x78,0x1E,0x1E,0x00,0x70,0x73,0xC7,0x0E,0x78,0x3B,0x81,0xF8,0x07,0xC0,0x3E,
  0x01,0xF0,0x1D,0xC1,0xCE,0x0E,0x38,0xE0,0xEF,0x07,0x00,0xF0,0x73,0x83,0x8E,0x38,
  0x73,0x81,0xDC,0x0F,0xC0,0x3E,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,0x70,
  0x00,0x7F,0xE7,0xFE,0x01,0xC0,0x3C,0x03,0x80,0x70,0x0E,0x01,0xC0,0x3C,0x03,0x80,
  0x70,0x0F,0xFE,0xFF,0xE0,0x7C,0xF9,0xC3,0x87,0x0E,0x1C,0x38,0x70,0xE1,0xC3,0x87,
  0x0E,0x1C,0x38,0x7C,0xF8,0xE3,0x8E,0x18,0x61,0xC7,0x1C,0x30,0xC3,0x8E,0x38,0x60,
  0xFB,0xE1,0x86,0x18,0x61,0x86,0x18,0x61,0x86,0x18,0x61,0x86,0xFB,0xE0,0x0E,0x03,
  0xE0,0x6C,0x1D,0xC3,0x18,0xE3,0x98,0x37,0x07,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x7F,0xF0,0x70,0xC1,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x1F,0x07,0xF1,0xCE,0x01,0xC3,0xF8,0xFF,0x3C,0xE7,0x9E,0x7F,0xE7,0x9C,0x70,0x07,
  0x00,0x70,0x07,0x00,0x77,0x87,0xFC,0x79,0xE7,0x0E,0x70,0xE7,0x0E,0x70,0xE7,0x9E,
  0x7F,0xC7,0x78,0x1F,0x07,0xF1,0xC7,0x38,0x07,0x00,0xE0,0x1C,0x03,0x8E,0x3F,0xC3,
  0xE0,0x00,0xC0,0x0C,0x00,0xC0,0x0C,0x3F,0xC3,0xFC,0x71,0xC7,0x1C,0x71,0xC7,0x1C,
  0x71,0xC7,0x1C,0x7F,0xC3,0xEE,0x1F,0x07,0xF1,0xC7,0x38,0xE7,0xFC,0xFF,0x9C,0x03,
  0x8E,0x3F,0x83,0xE0,0x1C,0x78,0xE1,0xCF,0xFF,0x8E,0x1C,0x38,0x70,0xE1,0xC3,0x87,
  0x00,0x3E,0xC7,0xFC,0x71,0xC7,0x1C,0x71,0xC7,0x1C,0x71,0xC7,0x1C,0x7F,0xC3,0xEC,
  0x01,0xC7,0x1C,0x3F,0xC1,0xF0,0x70,0x07,0x00,0x70,0x07,0x00,0x77,0x87,0xFC,0x79,
  0xC7,0x0E,0x70,0xE7,0x0E,0x70,0xE7,0x0E,0x70,0xE7,0x0E,0x73,0x80,0x07,0x39,0xCE,
  0x73,0x9C,0xE7,0x38,0x38,0xE0,0x00,0x38,0xE3,0x8E,0x38,0xE3,0x8E,0x38,0xE3,0x8E,
  0x79,0xC0,0x70,0x0E,0x01,0xC0,0x38,0x07,0x1C,0xE7,0x1D,0xC3,0xF0,0x7E,0x0F,0xE1,
  0xCE,0x39,0xC7,0x1C,0xE3,0x80,0x73,0x9C,0xE7,0x39,0xCE,0x73,0x9C,0xE7,0x38,0x77,
  0x9E,0x3F,0xFF,0x1E,0x7B,0xCE,0x38,0xE7,0x1C,0x73,0x8E,0x39,0xC7,0x1C,0xE3,0x8E,
  0x71,0xC7,0x38,0xE3,0x80,0x77,0x87,0xFC,0x79,0xC7,0x0E,0x70,0xE7,0x0E,0x70,0xE7,
  0x0E,0x70,0xE7,0x0E,0x1F,0x83,0xFC,0x71,0xE7,0x0E,0x70,0xE7,0x0E,0x70,0xE7,0x1C,
  0x3F,0xC1,0xF8,0x77,0x87,0xFC,0x79,0xE7,0x0E,0x70,0xE7,0x0E,0x70,0xE7,0x9E,0x7F,
  0xC7,0x78,0x70,0x07,0x00,0x70,0x07,0x00,0x1E,0xC3,0xFC,0x71,0xC7,0x1C,0x71,0xC7,
  0x1C,0x71,0xC7,0x1C,0x7F,0xC3,0xEC,0x00,0xC0,0x0C,0x00,0xC0,0x0C,0x76,0x7E,0x78,
  0x70,0x70,0x70,0x70,0x70,0x70,0x70,0x3F,0x0F,0xF1,0xC6,0x3C,0x07,0xF0,0x3F,0x00,
  0x73,0x0E,0x7F,0x87,0xE0,0x30,0x63,0xF7,0xE7,0x0E,0x1C,0x38,0x70,0xE0,0xF1,0xE0,
  0x70,0xC7,0x0C,0x70,0xC7,0x0C,0x70,0xC7,0x1C,0x71,0xC7,0x9C,0x3F,0xC3,0xEC,0xE1,
  0xDC,0x39,0xC7,0x39,0xC3,0x38,0x77,0x0F,0xC0,0xF8,0x1F,0x03,0xC0,0x71,0xC7,0x73,
  0xC7,0x73,0xE6,0x33,0x6E,0x3B,0x6E,0x3F,0x6E,0x3E,0x7C,0x1E,0x3C,0x1E,0x3C,0x1E,
  0x38,0x71,0xCE,0x70,0xEE,0x0F,0x81,0xE0,0x3C,0x0F,0xC1,0xDC,0x73,0xDC,0x38,0xE1,
  0xCE,0x39,0xC7,0x39,0xC3,0xB8,0x77,0x06,0xC0,0xF8,0x1E,0x01,0xC0,0x38,0x0E,0x07,
  0xC0,0xF0,0x00,0x7F,0x9F,0xE0,0x70,0x38,0x1E,0x07,0x03,0x81,0xC0,0x7F,0x9F,0xE0,
  0x1E,0x3C,0xE1,0xC3,0x87,0x0E,0x1C,0xF1,0xE0,0xE1,0xC3,0x87,0x0E,0x1C,0x1E,0x3C,
  0x73,0x9C,0xE7,0x39,0xCE,0x73,0x9C,0xE7,0x39,0xCE,0x73,0x80,0xF0,0xF8,0x38,0x38,
  0x38,0x38,0x38,0x1C,0x1E,0x1E,0x1C,0x38,0x38,0x38,0x38,0x38,0xF8,0xF0,0x78,0x0F,
  0xCD,0x3F,0x81,0xE0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};
const GFXglyph FWSansBold9Glyphs[] PROGMEM = {
  {0,0,0,5,0,0},
  {0,6,13,6,0,-13},
  {10,9,13,9,0,-13},
  {25,11,13,11,0,-13},
  {43,11,17,11,0,-15},
  {67,17,13,17,0,-13},
  {95,14,13,14,0,-13},
  {118,5,13,5,0,-13},
  {127,7,18,6,0,-14},
  {143,6,18,6,0,-14},
  {157,8,13,7,0,-13},
  {170,11,11,11,0,-11},
  {186,5,6,5,0,-3},
  {190,6,6,6,0,-6},
  {195,5,3,5,0,-3},
  {197,6,14,5,0,-14},
  {208,11,13,11,0,-13},
  {226,11,13,11,0,-13},
  {244,11,13,11,0,-13},
  {262,11,13,11,0,-13},
  {280,11,13,11,0,-13},
  {298,11,13,11,0,-13},
  {316,11,13,11,0,-13},
  {334,11,13,11,0,-13},
  {352,11,13,11,0,-13},
  {370,11,13,11,0,-13},
  {388,6,10,6,0,-10},
  {396,6,13,6,0,-10},
  {406,11,11,11,0,-11},
  {422,11,9,11,0,-9},
  {435,11,11,11,0,-11},
  {451,12,13,12,0,-13},
  {471,19,16,19,0,-13},
  {509,14,13,14,0,-13},
  {532,14,13,14,0,-13},
  {555,14,13,14,0,-13},
  {578,14,13,14,0,-13},
  {601,13,13,13,0,-13},
  {623,12,13,12,0,-13},
  {643,15,13,15,0,-13},
  {668,14,13,14,0,-13},
  {691,5,13,5,0,-13},
  {700,11,13,11,0,-13},
  {718,14,13,14,0,-13},
  {741,12,13,12,0,-13},
  {761,16,13,16,0,-13},
  {787,14,13,14,0,-13},
  {810,15,13,15,0,-13},
  {835,13,13,13,0,-13},
  {857,15,17,15,0,-13},
  {889,14,13,14,0,-13},
  {912,13,13,13,0,-13},
  {934,12,13,12,0,-13},
  {954,14,13,14,0,-13},
  {977,13,13,13,0,-13},
  {999,18,13,18,0,-13},
  {1029,13,13,13,0,-13},
  {1051,13,13,13,0,-13},
  {1073,12,13,12,0,-13},
  {1093,7,18,6,0,-14},
  {1109,6,14,5,0,-14},
  {1120,6,18,6,0,-14},
  {1134,11,13,11,0,-13},
  {1152,12,3,11,-1,0},
  {1157,6,14,6,0,-14},
  {1168,11,10,11,0,-10},
  {1182,12,14,12,0,-14},
  {1203,11,10,11,0,-10},
  {1217,12,14,12,0,-14},
  {1238,11,10,11,0,-10},
  {1252,7,14,6,0,-14},
  {1265,12,14,12,0,-10},
  {1286,12,14,12,0,-14},
  {1307,5,14,5,0,-14},
  {1316,6,18,5,-1,-14},
  {1330,11,14,11,0,-14},
  {1350,5,14,5,0,-14},
  {1359,17,10,17,0,-10},
  {1381,12,10,12,0,-10},
  {1396,12,10,12,0,-10},
  {1411,12,14,12,0,-10},
  {1432,12,14,12,0,-10},
  {1453,8,10,7,0,-10},
  {1463,11,10,11,0,-10},
  {1477,7,12,6,0,-12},
  {1488,12,10,12,0,-10},
  {1503,11,10,11,0,-10},
  {1517,16,10,15,-1,-10},
  {1537,11,10,11,0,-10},
  {1551,11,14,11,0,-10},
  {1571,10,10,10,0,-10},
  {1584,7,18,7,0,-14},
  {1600,5,18,5,0,-14},
  {1612,8,18,7,0,-14},
  {1630,11,9,11,0,-9},
};
const GFXfont FWSansBold9 PROGMEM = {(uint8_t *)FWSansBold9Bitmaps, (GFXglyph *)FWSansBold9Glyphs, 0x20, 0x7E, 22};

const uint8_t FWMonoBold12Bitmaps[] PROGMEM = {
  0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,0x70,0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,
  0x00,0x00,0x0E,0x00,0x70,0x03,0x80,0x39,0xC1,0xCE,0x06,0x70,0x33,0x81,0x9C,0x0C,
  0xE0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x0C,0x60,0x63,0x03,0x30,0xFF,0xE7,0xFF,0x0C,0x60,0x63,0x03,0x30,0xFF,0xF3,0xFF,
  0x0C,0x60,0x63,0x03,0x30,0x11,0x80,0x02,0x00,0xFC,0x0F,0xF8,0xF5,0xC7,0x2E,0x39,
  0x01,0xF8,0x07,0xF8,0x0F,0xE0,0x17,0x80,0x9C,0xE4,0xE7,0xEF,0x1F,0xF0,0x7F,0x00,
  0x40,0x02,0x00,0x78,0x37,0xE3,0x33,0x31,0x99,0x8C,0xD8,0x7F,0x81,0xEC,0x00,0xDE,
  0x0D,0xF0,0x6C,0xC6,0x66,0x63,0x37,0x1F,0x30,0x78,0x0F,0x80,0xFE,0x06,0x70,0x33,
  0x81,0xF8,0x0F,0x80,0xF1,0x8F,0xCC,0xE7,0xE7,0x3F,0x38,0xF1,0xE7,0xC7,0xFF,0x9F,
  0x3C,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,0x70,0x03,0x80,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x03,0x80,0x3C,0x01,0xC0,0x1E,
  0x00,0xE0,0x07,0x00,0x38,0x03,0xC0,0x1E,0x00,0xF0,0x07,0x80,0x3C,0x00,0xE0,0x07,
  0x00,0x38,0x01,0xE0,0x07,0x00,0x3C,0x00,0xE0,0x1E,0x00,0x70,0x03,0xC0,0x0E,0x00,
  0x78,0x01,0xC0,0x0E,0x00,0x70,0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,
  0x1E,0x00,0xE0,0x0F,0x00,0x70,0x07,0x80,0x07,0x00,0x30,0x07,0xF0,0x7F,0x80,0xF8,
  0x07,0xC0,0x77,0x01,0x30,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x38,0x01,0xC0,0x0E,0x00,0x70,0x3F,0xF9,0xFF,0xC0,0xE0,0x07,0x00,
  0x38,0x01,0xC0,0x0C,0x00,0x00,0x00,0x0F,0x00,0x70,0x03,0x80,0x38,0x01,0xC0,0x0C,
  0x00,0x60,0x00,0x1F,0x80,0xFC,0x07,0xE0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x07,
  0x00,0x38,0x01,0xC0,0x00,0x70,0x07,0x00,0x30,0x03,0x80,0x18,0x01,0xC0,0x0C,0x00,
  0xE0,0x0E,0x00,0x70,0x07,0x00,0x30,0x03,0x80,0x18,0x01,0xC0,0x00,0x0F,0x81,0xFE,
  0x0F,0x78,0xF1,0xC7,0x0E,0x3B,0xF1,0xDF,0xCE,0xFE,0x70,0xE3,0x87,0x0E,0x38,0x7B,
  0xC1,0xFC,0x07,0xC0,0x07,0x80,0xFC,0x1F,0xE0,0xEF,0x00,0x78,0x03,0xC0,0x1E,0x00,
  0xF0,0x07,0x80,0x3C,0x01,0xE0,0x0F,0x07,0xFF,0x3F,0xF8,0x0F,0x81,0xFE,0x0F,0xF8,
  0xF1,0xC0,0x0E,0x00,0xF0,0x0F,0x00,0xF0,0x0F,0x00,0xF0,0x0F,0x00,0xFF,0xC7,0xFF,
  0x3F,0xF8,0x1F,0x81,0xFF,0x1F,0xF8,0x61,0xC0,0x1E,0x03,0xE0,0x1F,0x00,0xFC,0x00,
  0xE3,0x87,0x9C,0x3C,0xFF,0xC3,0xFE,0x0F,0xC0,0x03,0xC0,0x1E,0x01,0xF0,0x1F,0x80,
  0xDC,0x0E,0xE0,0xE7,0x06,0x38,0x71,0xC3,0xFF,0x9F,0xFC,0x03,0x80,0x1C,0x00,0xE0,
  0x3F,0xE1,0xFF,0x0E,0x00,0x70,0x03,0x80,0x3F,0xE1,0xFF,0x8F,0xFC,0x00,0xF0,0x07,
  0x9C,0x3C,0xFF,0xC3,0xFC,0x0F,0xC0,0x0F,0x80,0xFE,0x0F,0x78,0x71,0xC7,0x80,0x3B,
  0xE1,0xFF,0x8F,0xBC,0x78,0xF3,0xC7,0x8E,0x38,0x7B,0xC1,0xFE,0x07,0xC0,0x7F,0xE3,
  0xFF,0x0F,0xF8,0x03,0xC0,0x1C,0x01,0xC0,0x1E,0x00,0xE0,0x0F,0x00,0x70,0x03,0x80,
  0x1C,0x01,0xE0,0x0F,0x00,0x1F,0x81,0xFE,0x0E,0x78,0xF1,0xC7,0x8E,0x1C,0xF0,0x7F,
  0x03,0xF8,0x38,0xE3,0x87,0x9C,0x3C,0xF1,0xC3,0xFE,0x0F,0xE0,0x1F,0x81,0xFE,0x1F,
  0x78,0xE1,0xC7,0x0E,0x38,0x71,0xE7,0x87,0xFC,0x1F,0xE0,0x07,0x0C,0x38,0x7F,0x83,
  0xFC,0x0F,0xC0,0x07,0x00,0x38,0x01,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x07,0x00,0x38,0x01,0xC0,0x07,0x00,0x38,0x01,0xC0,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x07,0x00,0x38,0x03,0x80,0x1C,0x00,0xC0,0x06,0x00,0x70,0x00,0x00,0x30,
  0x0F,0x83,0xF8,0x7F,0x07,0xC0,0x38,0x01,0xF0,0x07,0xF0,0x0F,0xE0,0x0F,0x80,0x0C,
  0x00,0x00,0x00,0x00,0x7F,0xF3,0xFF,0x80,0x00,0x00,0x00,0x00,0x3F,0xF9,0xFF,0xC0,
  0x00,0x00,0x00,0x00,0x00,0x60,0x03,0xE0,0x1F,0xC0,0x1F,0xC0,0x3F,0x00,0x38,0x0F,
  0xC1,0xFC,0x7F,0x03,0xE0,0x18,0x00,0x00,0x00,0x00,0x00,0x1F,0x81,0xFF,0x1F,0xF8,
  0xE1,0xE7,0x0E,0x00,0x70,0x0F,0x00,0xF0,0x07,0x00,0x70,0x00,0x00,0x1C,0x00,0xE0,
  0x07,0x00,0x0F,0x80,0xFE,0x0C,0x18,0x60,0x66,0x77,0x36,0xF9,0x67,0x5B,0x1A,0xD9,
  0x96,0xCC,0xB6,0x6D,0xB3,0x65,0xFE,0x37,0x71,0x80,0x06,0x08,0x3F,0xC0,0x7C,0x00,
  0x0F,0x00,0x7C,0x03,0xE0,0x3B,0x01,0xDC,0x0E,0xE0,0xE7,0x07,0x1C,0x3F,0xE3,0xFF,
  0x1C,0x3C,0xE0,0xEF,0x07,0x70,0x3C,0x7F,0xC3,0xFF,0x1E,0x78,0xF1,0xC7,0x8E,0x3C,
  0xF1,0xFF,0x0F,0xFC,0x78,0xF3,0xC3,0x9E,0x1C,0xF1,0xE7,0xFE,0x3F,0xE0,0x0F,0x81,
  0xFE,0x0F,0xF8,0xF1,0xE7,0x06,0x38,0x01,0xC0,0x0E,0x00,0x70,0x03,0x83,0x9E,0x3C,
  0x7F,0xC3,0xFE,0x07,0xC0,0x7F,0x03,0xFE,0x1F,0xF8,0xF1,0xC7,0x8F,0x3C,0x79,0xE1,
  0xCF,0x0E,0x78,0xF3,0xC7,0x9E,0x38,0xFF,0xC7,0xFC,0x3F,0xC0,0x7F,0xE3,0xFF,0x1F,
  0xF8,0xF0,0x07,0x80,0x3F,0xE1,0xFF,0x8F,0xFC,0x78,0x03,0xC0,0x1E,0x00,0xFF,0xC7,
  0xFF,0x3F,0xF8,0x3F,0xF1,0xFF,0x8F,0xF8,0x70,0x03,0x80,0x1C,0x00,0xFF,0x87,0xFC,
  0x3F,0xE1,0xC0,0x0E,0x00,0x70,0x03,0x80,0x1C,0x00,0x0F,0x81,0xFE,0x0F,0xF8,0xF1,
  0xC7,0x00,0x38,0x01,0xCF,0xCE,0x7E,0x70,0xF3,0x83,0x9E,0x1C,0x7F,0xE3,0xFE,0x07,
  0xC0,0x78,0xE3,0xC7,0x1E,0x38,0xF1,0xC7,0x8E,0x3F,0xF1,0xFF,0x8F,0xFC,0x78,0xE3,
  0xC7,0x1E,0x38,0xF1,0xC7,0x8E,0x3C,0x70,0x7F,0xE3,0xFF,0x0F,0xF8,0x0E,0x00,0x70,
  0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x7F,0xC7,0xFE,0x3F,0xF0,0x0F,
  0xE0,0x7F,0x01,0xF8,0x03,0xC0,0x1E,0x00,0xF0,0x07,0x80,0x3C,0x01,0xE3,0x8F,0x1E,
  0x70,0xFF,0x83,0xFC,0x0F,0x80,0x78,0xF3,0xC7,0x1E,0x78,0xF7,0x87,0xF8,0x3F,0x81,
  0xFC,0x0F,0xF0,0x7F,0x83,0xDE,0x1E,0x78,0xF3,0xC7,0x8F,0x3C,0x38,0x38,0x01,0xC0,
  0x0E,0x00,0x70,0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,0x7F,
  0xC3,0xFF,0x1F,0xF8,0x78,0xF3,0xC7,0x9E,0x7C,0xFB,0xE7,0xDF,0x37,0xF9,0xBF,0xCD,
  0xEE,0x67,0x73,0x3B,0x98,0x1C,0xC0,0xE6,0x07,0x30,0x38,0x78,0xE3,0xE7,0x1F,0x38,
  0xF9,0xC7,0xEE,0x3F,0x71,0xDB,0x8E,0xFC,0x77,0xE3,0x9F,0x1C,0xF8,0xE3,0xC7,0x1E,
  0x38,0xF0,0x0F,0x81,0xFE,0x0F,0xF8,0xF1,0xE7,0x0F,0x38,0x39,0xC1,0xCE,0x0E,0x70,
  0x73,0x87,0x9E,0x38,0x7F,0xC3,0xFC,0x07,0xC0,0x7F,0xC3,0xFF,0x1F,0xF8,0xF1,0xE7,
  0x8F,0x3C,0x79,0xEF,0x8F,0xFC,0x7F,0x83,0xC0,0x1E,0x00,0xF0,0x07,0x80,0x3C,0x00,
  0x0F,0x81,0xFE,0x0F,0xF8,0xF1,0xC7,0x0F,0x38,0x39,0xC1,0xCE,0x0E,0x70,0x73,0x87,
  0x9E,0x3C,0xFB,0xC3,0xFC,0x0F,0xC0,0x1C,0x00,0xF8,0x03,0xF0,0x0F,0x80,0x7F,0xC3,
  0xFF,0x1F,0xFC,0xF1,0xE7,0x87,0x3C,0x79,0xFF,0x8F,0xF8,0x7F,0xC3,0xCE,0x1E,0x78,
  0xF1,0xC7,0x8F,0x3C,0x38,0x1F,0x81,0xFF,0x1E,0x78,0xE1,0xC7,0x80,0x3F,0x00,0xFF,
  0x01,0xFC,0x01,0xF0,0x03,0xBC,0x1C,0xFB,0xE7,0xFE,0x0F,0xE0,0xFF,0xF7,0xFF,0x9F,
  0xFC,0x0E,0x00,0x70,0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,
  0x70,0x03,0x80,0x78,0xE3,0xC7,0x1E,0x38,0xF1,0xC7,0x8E,0x3C,0x71,0xE3,0x8F,0x1C,
  0x78,0xE3,0xC7,0x1E,0x38,0x7F,0xC3,0xFC,0x0F,0xC0,0xF0,0x7F,0x83,0x9C,0x1C,0xE1,
  0xE7,0x8E,0x1C,0x70,0xE7,0x87,0xB8,0x1D,0xC0,0xFE,0x07,0xE0,0x1F,0x00,0xF8,0x07,
  0x80,0xE0,0x3F,0x01,0xF8,0x1D,0xC0,0xE6,0x77,0x3B,0xB9,0xFD,0xCF,0xEE,0x7F,0xE3,
  0xEF,0x1F,0x78,0x73,0xC3,0x9E,0x1C,0x70,0x70,0x73,0xC7,0x0E,0x78,0x3B,0x81,0xF8,
  0x07,0xC0,0x3C,0x01,0xF0,0x1F,0x80,0xFE,0x0F,0x70,0xF1,0xC7,0x0F,0x78,0x38,0xF0,
  0x73,0x87,0x9E,0x38,0x73,0xC1,0xDC,0x0F,0xC0,0x3E,0x01,0xE0,0x07,0x00,0x38,0x01,
  0xC0,0x0E,0x00,0x70,0x03,0x80,0x3F,0xE1,0xFF,0x0F,0xF8,0x03,0x80,0x3C,0x03,0xC0,
  0x1C,0x01,0xE0,0x1E,0x01,0xE0,0x0E,0x00,0xFF,0xC7,0xFF,0x3F,0xF8,0x0F,0xC0,0x7E,
  0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,0x70,0x03,0x80,0x1C,
  0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,0x7E,0x03,0xF0,0x70,0x01,0x80,0x0E,
  0x00,0x30,0x01,0xC0,0x07,0x00,0x38,0x00,0xE0,0x03,0x00,0x1C,0x00,0x60,0x03,0x80,
  0x0C,0x00,0x70,0x01,0xC0,0x3F,0x81,0xFC,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,
  0x00,0x70,0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,0x70,0x03,
  0x81,0xFC,0x0F,0xE0,0x0F,0x00,0x7C,0x07,0xE0,0x33,0x03,0x9C,0x1C,0x61,0xC3,0x8E,
  0x0C,0x60,0x70,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0xFF,0xF0,0x0E,
  0x00,0x38,0x00,0xE0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x1F,0x81,0xFE,0x0E,0x78,0x03,0xC1,0xFE,
  0x1F,0xF1,0xE7,0x8E,0x3C,0x7B,0xE3,0xFF,0x8F,0x9C,0x78,0x03,0xC0,0x1E,0x00,0xF0,
  0x07,0xBC,0x3F,0xF1,0xF3,0x8F,0x1E,0x78,0xF3,0xC7,0x9E,0x3C,0xF1,0xE7,0xDE,0x3F,
  0xF1,0xCF,0x00,0x0F,0x81,0xFE,0x0E,0x78,0xF1,0xC7,0x00,0x38,0x01,0xC0,0x0F,0x1C,
  0x38,0xE1,0xFE,0x03,0xE0,0x00,0xE0,0x07,0x00,0x38,0x01,0xC1,0xEE,0x1F,0xF1,0xE7,
  0x8E,0x1C,0x70,0xE3,0x87,0x1C,0x38,0xE1,0xC7,0x9E,0x1F,0xF0,0x7B,0x80,0x0F,0x81,
  0xFE,0x0E,0x38,0xE1,0xC7,0xFF,0x3F,0xF9,0xC0,0x0F,0x00,0x38,0xE1,0xFF,0x03,0xE0,
  0x07,0xF0,0x7F,0x83,0x80,0x1C,0x07,0xFE,0x3F,0xF0,0x38,0x01,0xC0,0x0E,0x00,0x70,
  0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x00,0x1E,0xF1,0xFF,0x8E,0x7C,0xF1,0xE7,
  0x8F,0x38,0x79,0xE3,0xCF,0x1E,0x39,0xF1,0xFF,0x87,0xBC,0x01,0xC3,0x8E,0x1F,0xE0,
  0x7E,0x00,0x78,0x03,0xC0,0x1E,0x00,0xF0,0x07,0x3C,0x3F,0xF1,0xF7,0x8F,0x1C,0x78,
  0xE3,0xC7,0x1E,0x38,0xF1,0xC7,0x8E,0x3C,0x71,0xE3,0x80,0x07,0x00,0x38,0x00,0x00,
  0x00,0x03,0xF0,0x1F,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,0x70,
  0x3F,0xF9,0xFF,0xC0,0x03,0x80,0x1C,0x00,0x00,0x00,0x03,0xF8,0x1F,0xC0,0x0E,0x00,
  0x70,0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,0x70,0x6F,0x83,
  0xF8,0x1F,0x80,0x38,0x01,0xC0,0x0E,0x00,0x70,0x03,0x8E,0x1C,0xF0,0xEF,0x07,0xF0,
  0x3F,0x01,0xFC,0x0E,0xE0,0x73,0x83,0x9E,0x1C,0x70,0xE3,0xC0,0x00,0x01,0xF8,0x0F,
  0xC0,0x0E,0x00,0x70,0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,
  0x70,0x03,0xC0,0x0F,0xC0,0x3E,0x6E,0xE3,0xFF,0x9D,0xDC,0xCE,0xE6,0x77,0x33,0xB9,
  0x9D,0xCC,0xEE,0x67,0x73,0x3B,0x99,0xDC,0x73,0xC3,0xFF,0x1F,0x78,0xF1,0xC7,0x8E,
  0x3C,0x71,0xE3,0x8F,0x1C,0x78,0xE3,0xC7,0x1E,0x38,0x1F,0x81,0xFF,0x1E,0x78,0xE1,
  0xE7,0x0F,0x38,0x79,0xC3,0xCE,0x1E,0x79,0xE1,0xFE,0x07,0xE0,0x73,0xC3,0xFF,0x1F,
  0x78,0xF1,0xE7,0x8F,0x3C,0x79,0xE3,0xCF,0x1E,0x78,0xE3,0xFF,0x1F,0xF0,0xF0,0x07,
  0x80,0x3C,0x01,0xE0,0x00,0x1E,0xE1,0xFF,0x1E,0x78,0xE1,0xC7,0x0E,0x38,0x71,0xC3,
  0x8E,0x1C,0x79,0xE1,0xFF,0x07,0xB8,0x01,0xC0,0x0E,0x00,0x70,0x03,0x80,0x39,0xE1,
  0xDF,0x0F,0xF8,0x7C,0x03,0xC0,0x1E,0x00,0xF0,0x07,0x80,0x3C,0x01,0xE0,0x0F,0x00,
  0x1F,0x81,0xFF,0x0E,0x38,0x70,0x03,0xF0,0x0F,0xE0,0x1F,0x80,0x1C,0x70,0xE1,0xFF,
  0x07,0xF0,0x0C,0x00,0x60,0x07,0x00,0xFF,0x83,0xFC,0x0E,0x00,0x70,0x03,0x80,0x1C,
  0x00,0xE0,0x07,0x00,0x3C,0x00,0xFE,0x03,0xF0,0x70,0xE3,0x87,0x1C,0x38,0xE1,0xC7,
  0x0E,0x38,0x71,0xC3,0x8F,0x1C,0x79,0xE1,0xFF,0x07,0xB8,0xF0,0x73,0x83,0x9C,0x38,
  0xF1,0xC3,0x9E,0x1C,0xE0,0x77,0x03,0xF0,0x1F,0x80,0x7C,0x03,0xC0,0xE0,0x3F,0x01,
  0xB8,0x0C,0xCE,0xE6,0x77,0x37,0xB9,0xF7,0xCF,0xBC,0x79,0xE1,0xCF,0x0E,0x38,0x70,
  0xF1,0xC7,0x0F,0x70,0x3F,0x00,0xF8,0x07,0x80,0x3E,0x03,0xF8,0x39,0xC3,0xC7,0x1C,
  0x3C,0x00,0x07,0x83,0x9C,0x3C,0xF1,0xC3,0x8E,0x1C,0xF0,0x77,0x03,0xB8,0x1F,0x80,
  0x7C,0x03,0xE0,0x0E,0x00,0x70,0x07,0x01,0xF8,0x0F,0x80,0x00,0x00,0x3F,0xE1,0xFF,
  0x00,0x70,0x07,0x00,0x78,0x07,0x80,0x78,0x07,0x80,0x38,0x03,0xFF,0x1F,0xF8,0x07,
  0xE0,0x3F,0x03,0xC0,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x1E,0x01,0xE0,0x0F,
  0x00,0x3C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0F,0x00,0x3F,0x01,0xF8,0x07,0x00,
  0x38,0x01,0xC0,0x0E,0x00,0x70,0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,
  0x0E,0x00,0x70,0x03,0x80,0x1C,0x00,0xE0,0x07,0x00,0x38,0x01,0xC0,0x0E,0x00,0x3E,
  0x01,0xF8,0x01,0xC0,0x0E,0x00,0x70,0x03,0x80,0x1C,0x00,0xF0,0x03,0x80,0x1F,0x00,
  0xF8,0x07,0x00,0x78,0x03,0x80,0x1C,0x00,0xE0,0x07,0x01,0xF8,0x0F,0x80,0x7F,0x33,
  0xFF,0x91,0xF8,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};
const GFXglyph FWMonoBold12Glyphs[] PROGMEM = {
  {0,0,0,13,0,0},
  {0,13,14,13,0,-14},
  {23,13,15,13,0,-15},
  {48,13,14,13,0,-14},
  {71,13,17,13,0,-15},
  {99,13,14,13,0,-14},
  {122,13,14,13,0,-14},
  {145,13,15,13,0,-15},
  {170,13,19,13,0,-15},
  {201,13,19,13,0,-15},
  {232,13,15,13,0,-15},
  {257,13,13,13,0,-13},
  {279,13,7,13,0,-3},
  {291,13,7,13,0,-7},
  {303,13,3,13,0,-3},
  {308,13,15,13,0,-15},
  {333,13,14,13,0,-14},
  {356,13,14,13,0,-14},
  {379,13,14,13,0,-14},
  {402,13,14,13,0,-14},
  {425,13,14,13,0,-14},
  {448,13,14,13,0,-14},
  {471,13,14,13,0,-14},
  {494,13,14,13,0,-14},
  {517,13,14,13,0,-14},
  {540,13,14,13,0,-14},
  {563,13,11,13,0,-11},
  {581,13,15,13,0,-11},
  {606,13,13,13,0,-13},
  {628,13,10,13,0,-10},
  {645,13,13,13,0,-13},
  {667,13,14,13,0,-14},
  {690,13,18,13,0,-15},
  {720,13,14,13,0,-14},
  {743,13,14,13,0,-14},
  {766,13,14,13,0,-14},
  {789,13,14,13,0,-14},
  {812,13,14,13,0,-14},
  {835,13,14,13,0,-14},
  {858,13,14,13,0,-14},
  {881,13,14,13,0,-14},
  {904,13,14,13,0,-14},
  {927,13,14,13,0,-14},
  {950,13,14,13,0,-14},
  {973,13,14,13,0,-14},
  {996,13,14,13,0,-14},
  {1019,13,14,13,0,-14},
  {1042,13,14,13,0,-14},
  {1065,13,14,13,0,-14},
  {1088,13,18,13,0,-14},
  {1118,13,14,13,0,-14},
  {1141,13,14,13,0,-14},
  {1164,13,14,13,0,-14},
  {1187,13,14,13,0,-14},
  {1210,13,14,13,0,-14},
  {1233,13,14,13,0,-14},
  {1256,13,14,13,0,-14},
  {1279,13,14,13,0,-14},
  {1302,13,14,13,0,-14},
  {1325,13,19,13,0,-15},
  {1356,13,15,13,0,-15},
  {1381,13,19,13,0,-15},
  {1412,13,14,13,0,-14},
  {1435,14,2,13,-1,0},
  {1439,13,15,13,0,-15},
  {1464,13,11,13,0,-11},
  {1482,13,15,13,0,-15},
  {1507,13,11,13,0,-11},
  {1525,13,15,13,0,-15},
  {1550,13,11,13,0,-11},
  {1568,13,15,13,0,-15},
  {1593,13,15,13,0,-11},
  {1618,13,15,13,0,-15},
  {1643,13,15,13,0,-15},
  {1668,13,19,13,0,-15},
  {1699,13,15,13,0,-15},
  {1724,13,16,13,0,-16},
  {1750,13,11,13,0,-11},
  {1768,13,11,13,0,-11},
  {1786,13,11,13,0,-11},
  {1804,13,15,13,0,-11},
  {1829,13,15,13,0,-11},
  {1854,13,11,13,0,-11},
  {1872,13,11,13,0,-11},
  {1890,13,14,13,0,-14},
  {1913,13,11,13,0,-11},
  {1931,13,11,13,0,-11},
  {1949,13,11,13,0,-11},
  {1967,13,11,13,0,-11},
  {1985,13,17,13,0,-12},
  {2013,13,11,13,0,-11},
  {2031,13,19,13,0,-15},
  {2062,13,20,13,0,-15},
  {2095,13,19,13,0,-15},
  {2126,13,9,13,0,-9},
};
const GFXfont FWMonoBold12 PROGMEM = {(uint8_t *)FWMonoBold12Bitmaps, (GFXglyph *)FWMonoBold12Glyphs, 0x20, 0x7E, 24};

const uint8_t FWSerifBold12Bitmaps[] PROGMEM = {
  0x3C,0x3C,0x3C,0x3C,0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00,0x18,0x3C,0x3C,0x18,
  0x1C,0xE0,0xE7,0x06,0x30,0x31,0x81,0x8C,0x0C,0x60,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0C,0x60,0xC6,0x1C,0xC1,0x8C,
  0xFF,0xF7,0xFE,0x18,0xC1,0x98,0x31,0x83,0x18,0xFF,0xF7,0xFE,0x31,0x83,0x30,0x63,
  0x06,0x30,0x06,0x00,0x60,0x1F,0xC3,0xFC,0x76,0x47,0x64,0x76,0x07,0xE0,0x7F,0x03,
  0xFC,0x0F,0xE0,0x7E,0x06,0xE4,0x66,0x46,0x66,0x6E,0x77,0xC7,0xF8,0x06,0x00,0x60,
  0x0F,0x80,0xC0,0x1D,0xC0,0xC0,0x19,0xC1,0x80,0x39,0xC3,0x00,0x39,0xC3,0x00,0x19,
  0xC6,0x00,0x1D,0xCC,0x00,0x0F,0x9C,0x00,0x00,0x18,0xF0,0x00,0x31,0xB8,0x00,0x63,
  0x9C,0x00,0x63,0x9C,0x00,0xC3,0x9C,0x01,0x83,0x9C,0x01,0x81,0xB8,0x03,0x00,0xF0,
  0x07,0xE0,0x00,0xEF,0x00,0x0E,0x70,0x01,0xE7,0x00,0x0E,0x70,0x00,0xFF,0x00,0x0F,
  0xC0,0x00,0xFC,0x7C,0x1F,0xE3,0x83,0x9F,0x38,0x78,0xFF,0x07,0x87,0xF0,0x78,0x1E,
  0x03,0x81,0xF0,0x3E,0x7F,0x80,0xFE,0x3E,0x38,0x70,0xE1,0x83,0x06,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x06,0x0C,0x1C,0x38,0x38,0x78,0x78,0x70,0x70,
  0x70,0x70,0x70,0x70,0x78,0x78,0x38,0x38,0x1C,0x0C,0x06,0x02,0x40,0x60,0x30,0x38,
  0x1C,0x1C,0x1E,0x1E,0x1E,0x0E,0x0E,0x0E,0x0E,0x1E,0x1E,0x1E,0x1C,0x1C,0x38,0x30,
  0x60,0x40,0x06,0x02,0x64,0x76,0xE7,0xFE,0x1F,0x87,0xFE,0x76,0xE2,0x64,0x06,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x03,0x00,0x0C,0x00,0x30,0x00,
  0xC0,0x03,0x01,0xFF,0xE7,0xFF,0x00,0xC0,0x03,0x00,0x0C,0x00,0x30,0x00,0x80,0x00,
  0x00,0x00,0x00,0x71,0xE7,0x8E,0x38,0xC6,0x30,0x7E,0x7E,0x00,0x00,0x00,0x00,0x00,
  0x31,0xE7,0x8C,0x03,0x03,0x06,0x06,0x06,0x0C,0x0C,0x0C,0x18,0x18,0x30,0x30,0x30,
  0x60,0x60,0x60,0x0F,0x03,0xFC,0x39,0xC7,0x9E,0x79,0xE7,0x9E,0x79,0xE7,0x9E,0x79,
  0xE7,0x9E,0x79,0xE7,0x9E,0x79,0xE3,0x9C,0x3F,0xC0,0xF0,0x07,0x00,0xF0,0x3F,0x03,
  0xF0,0x0F,0x00,0xF0,0x0F,0x00,0xF0,0x0F,0x00,0xF0,0x0F,0x00,0xF0,0x0F,0x00,0xF0,
  0x0F,0x03,0xFE,0x3F,0x87,0x3C,0x61,0xE6,0x1E,0x01,0xE0,0x1E,0x01,0xC0,0x3C,0x03,
  0x80,0x70,0x0E,0x01,0xC0,0x30,0x07,0xFE,0x7F,0xE7,0xFE,0x3F,0x87,0x7C,0x61,0xC6,
  0x1E,0x01,0xE0,0x1C,0x03,0xC0,0xF0,0x0F,0xC0,0x1E,0x01,0xE0,0x0E,0x41,0xE6,0x1E,
  0x73,0xC7,0xF8,0x01,0xC0,0x3C,0x03,0xC0,0x7C,0x0D,0xC0,0xDC,0x19,0xC3,0x1C,0x31,
  0xC6,0x1C,0x7F,0xEF,0xFF,0xFF,0xF0,0x1C,0x01,0xC0,0x1C,0x3F,0xC3,0xFC,0x3F,0xC2,
  0x00,0x20,0x02,0x00,0x3F,0x83,0x3C,0x01,0xE0,0x1E,0x01,0xE0,0x1E,0x41,0xE6,0x1E,
  0x73,0xC7,0xF8,0x0F,0xC1,0xEE,0x38,0x63,0x86,0x78,0x07,0x80,0x7F,0x87,0xFC,0x71,
  0xE7,0x0E,0x78,0xE7,0x8E,0x78,0xE3,0x9E,0x1D,0xC0,0xF8,0x7F,0xF7,0xFE,0x7F,0xE6,
  0x06,0x00,0xC0,0x0C,0x01,0x80,0x18,0x03,0x80,0x30,0x07,0x00,0x60,0x0E,0x00,0xC0,
  0x1C,0x01,0xC0,0x1F,0x83,0xFC,0x79,0xE7,0x9E,0x79,0xE7,0x9E,0x39,0xC1,0xF8,0x3F,
  0xC7,0x9E,0x70,0xE7,0x0E,0x70,0xE7,0x1E,0x39,0xC1,0xF8,0x1F,0x03,0xBC,0x79,0xC7,
  0x1E,0x71,0xE7,0x1E,0x71,0xE7,0x8E,0x3F,0xE1,0xFE,0x01,0xE0,0x1E,0x61,0xC6,0x1C,
  0x73,0x87,0xF0,0x38,0x3C,0x3C,0x38,0x00,0x00,0x00,0x38,0x3C,0x3C,0x38,0x18,0x3C,
  0x3C,0x18,0x00,0x00,0x00,0x38,0x3C,0x3C,0x1C,0x1C,0x18,0x30,0x60,0x00,0x10,0x01,
  0xC0,0x1E,0x00,0xE0,0x0F,0x00,0xF0,0x07,0x00,0x0F,0x00,0x0F,0x00,0x1E,0x00,0x1E,
  0x00,0x1C,0x00,0x10,0x00,0x00,0x7F,0xF9,0xFF,0xC0,0x00,0x00,0x00,0x00,0x01,0xFF,
  0xE7,0xFF,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x40,0x01,0xC0,0x03,0xC0,0x03,
  0xC0,0x03,0xC0,0x03,0xC0,0x03,0x80,0x3C,0x03,0xC0,0x3C,0x03,0xC0,0x1C,0x00,0x40,
  0x00,0x00,0x00,0x3F,0x87,0x3C,0x61,0xE6,0x1E,0x01,0xE0,0x1C,0x07,0xC0,0xF0,0x0C,
  0x00,0xC0,0x0C,0x00,0x00,0x0E,0x01,0xE0,0x1E,0x00,0xE0,0x00,0x7F,0x80,0x07,0x8F,
  0x80,0x70,0x07,0x03,0x80,0x0C,0x1C,0x00,0x38,0x60,0xFC,0x63,0x87,0xF1,0x8C,0x33,
  0xC6,0x31,0xCE,0x19,0xCE,0x38,0x67,0x38,0xE3,0x9C,0xE3,0x8C,0x73,0x9E,0x61,0xCE,
  0x79,0x87,0x3F,0xF8,0x0C,0x77,0xC0,0x38,0x00,0x00,0x60,0x00,0x00,0xE0,0x08,0x01,
  0xF3,0xC0,0x03,0xFC,0x00,0x01,0xE0,0x00,0xF8,0x00,0x3E,0x00,0x0B,0xC0,0x06,0xF0,
  0x01,0x1E,0x00,0xC7,0x80,0x31,0xE0,0x08,0x3C,0x07,0xFF,0x01,0x83,0xE0,0xC0,0x78,
  0x30,0x1E,0x0C,0x07,0xC6,0x00,0xF3,0xE0,0xFE,0xFF,0xF0,0x3E,0xFC,0x3C,0x3C,0x3C,
  0x3C,0x3C,0x3C,0x3C,0x3C,0x3C,0x78,0x3F,0xF0,0x3E,0xFC,0x3C,0x1E,0x3C,0x1E,0x3C,
  0x1E,0x3C,0x1E,0x3C,0x1E,0x3E,0x7C,0xFF,0xF8,0x00,0x00,0x03,0xFE,0x07,0xCF,0x07,
  0x80,0x87,0x80,0x43,0xC0,0x23,0xC0,0x01,0xE0,0x00,0xF0,0x00,0x78,0x00,0x3C,0x00,
  0x1E,0x00,0x07,0x80,0x63,0xC0,0x30,0xF0,0x18,0x3E,0x3C,0x07,0xF8,0xFF,0xF0,0x1F,
  0xFE,0x0F,0x0F,0x87,0x83,0xC3,0xC0,0xF1,0xE0,0x78,0xF0,0x3C,0x78,0x1E,0x3C,0x0F,
  0x1E,0x07,0x8F,0x03,0xC7,0x81,0xE3,0xC1,0xE1,0xE0,0xF0,0xF9,0xF1,0xFF,0xE0,0x00,
  0x00,0x00,0xFF,0xFC,0x3E,0x1C,0x3C,0x0C,0x3C,0x0C,0x3C,0x00,0x3C,0x30,0x3C,0x30,
  0x3F,0xF0,0x3E,0x30,0x3C,0x30,0x3C,0x00,0x3C,0x00,0x3C,0x06,0x3C,0x06,0x3E,0x1E,
  0xFF,0xFE,0xFF,0xFC,0x7C,0x78,0xF0,0x31,0xE0,0x63,0xC0,0x07,0x80,0x0F,0x0C,0x1E,
  0x18,0x3F,0xF0,0x7C,0x60,0xF0,0xC1,0xE0,0x03,0xC0,0x07,0x80,0x0F,0x00,0x7F,0xC0,
  0x03,0xFE,0x01,0xF3,0xE0,0x78,0x0C,0x1E,0x00,0x83,0xC0,0x10,0xF0,0x00,0x1E,0x00,
  0x03,0xC0,0x00,0x78,0x00,0x0F,0x03,0xF9,0xE0,0x1E,0x1E,0x03,0xC3,0xC0,0x78,0x3C,
  0x0F,0x03,0xE3,0xE0,0x1F,0xF0,0xFF,0x3F,0xC7,0x81,0xF0,0xF0,0x3C,0x1E,0x07,0x83,
  0xC0,0xF0,0x78,0x1E,0x0F,0x03,0xC1,0xFF,0xF8,0x3E,0x0F,0x07,0x81,0xE0,0xF0,0x3C,
  0x1E,0x07,0x83,0xC0,0xF0,0x78,0x1E,0x0F,0x03,0xE7,0xF9,0xFE,0x7F,0x8F,0x07,0x83,
  0xC1,0xE0,0xF0,0x78,0x3C,0x1E,0x0F,0x07,0x83,0xC1,0xE0,0xF0,0x78,0xFF,0x0F,0xE0,
  0x3C,0x03,0xC0,0x3C,0x03,0xC0,0x3C,0x03,0xC0,0x3C,0x03,0xC0,0x3C,0x03,0xC0,0x3C,
  0x43,0x86,0x38,0x7F,0x07,0xE0,0xFF,0x0F,0x87,0x80,0xC0,0xF0,0x30,0x1E,0x0C,0x03,
  0xC7,0x00,0x79,0xC0,0x0F,0x78,0x01,0xFF,0x80,0x3F,0xF0,0x07,0x9F,0x00,0xF1,0xF0,
  0x1E,0x1F,0x03,0xC1,0xE0,0x78,0x3E,0x0F,0x03,0xE7,0xF8,0x3F,0xFF,0x80,0x3C,0x00,
  0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,0x3C,0x00,
  0x3C,0x00,0x3C,0x02,0x3C,0x06,0x3C,0x06,0x3E,0x0E,0xFF,0xFE,0xFE,0x01,0xFC,0x7C,
  0x03,0xE0,0xFC,0x0F,0xC1,0xF8,0x1F,0x83,0x78,0x3F,0x06,0xF0,0xDE,0x0D,0xF1,0xBC,
  0x19,0xE6,0x78,0x33,0xCC,0xF0,0x63,0xF1,0xE0,0xC7,0xE3,0xC1,0x87,0x87,0x83,0x0F,
  0x0F,0x06,0x1E,0x1E,0x0C,0x18,0x3C,0x7E,0x31,0xFE,0xFC,0x1F,0x8F,0x81,0x83,0xF0,
  0x60,0xFE,0x18,0x37,0x86,0x0C,0xF1,0x83,0x3E,0x60,0xC7,0xD8,0x30,0xF6,0x0C,0x1F,
  0x83,0x07,0xE0,0xC0,0xF8,0x30,0x1E,0x0C,0x03,0x83,0x00,0xE3,0xF0,0x18,0x07,0xF8,
  0x01,0xE7,0xC0,0x70,0x3C,0x1E,0x03,0xC3,0xC0,0x78,0xF0,0x0F,0x1E,0x01,0xF3,0xC0,
  0x3E,0x78,0x07,0xCF,0x00,0xF9,0xE0,0x1E,0x1E,0x03,0xC3,0xC0,0x78,0x38,0x1E,0x03,
  0xC7,0x80,0x3F,0xC0,0xFF,0xE0,0x7D,0xF0,0xF0,0xF1,0xE1,0xE3,0xC3,0xC7,0x87,0x8F,
  0x0F,0x1E,0x3E,0x3F,0xF8,0x7F,0xE0,0xF0,0x01,0xE0,0x03,0xC0,0x07,0x80,0x0F,0x00,
  0x7F,0xC0,0x07,0xF8,0x01,0xE7,0xC0,0x70,0x3C,0x1E,0x03,0xC3,0xC0,0x78,0xF0,0x0F,
  0x1E,0x01,0xF3,0xC0,0x3E,0x78,0x07,0xCF,0x00,0xF9,0xE0,0x1E,0x1E,0x03,0xC3,0xC0,
  0x78,0x38,0x1E,0x03,0xC7,0x80,0x3F,0xE0,0x00,0x7C,0x00,0x07,0xC0,0x00,0x7E,0x00,
  0x07,0xE0,0xFF,0xF0,0x0F,0xBF,0x03,0xC1,0xE0,0xF0,0x78,0x3C,0x1E,0x0F,0x07,0x83,
  0xC1,0xE0,0xF0,0xF0,0x3F,0xF8,0x0F,0xBC,0x03,0xC7,0x80,0xF1,0xF0,0x3C,0x3C,0x0F,
  0x07,0x83,0xC1,0xF3,0xFC,0x3F,0x0F,0xE1,0xE7,0x0C,0x08,0xE0,0x47,0x00,0x3E,0x00,
  0xFC,0x03,0xF8,0x0F,0xF0,0x1F,0x80,0x1C,0xC0,0xE6,0x03,0x30,0x39,0xE3,0x87,0xF8,
  0xFF,0xFF,0xE3,0xC7,0xC3,0xC3,0xC3,0xC3,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,
  0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x0F,0xF0,
  0xFF,0x1F,0x9E,0x03,0x0F,0x01,0x87,0x80,0xC3,0xC0,0x61,0xE0,0x30,0xF0,0x18,0x78,
  0x0C,0x3C,0x06,0x1E,0x03,0x0F,0x01,0x87,0x80,0xC1,0xE0,0x60,0xF0,0x60,0x3F,0xF0,
  0x0F,0xE0,0xFE,0x0F,0x9F,0x00,0xC3,0xC0,0x60,0xF8,0x18,0x1E,0x04,0x07,0xC3,0x00,
  0xF0,0xC0,0x3C,0x60,0x07,0x98,0x01,0xEC,0x00,0x7F,0x00,0x0F,0xC0,0x03,0xE0,0x00,
  0x78,0x00,0x1C,0x00,0x03,0x00,0xFF,0x00,0x3F,0x3C,0x0C,0x0C,0x3C,0x0E,0x0C,0x3E,
  0x1E,0x0C,0x1E,0x1F,0x18,0x1E,0x1F,0x18,0x1F,0x3F,0x18,0x0F,0x37,0xB0,0x0F,0x67,
  0xB0,0x0F,0xE7,0xF0,0x07,0xE3,0xE0,0x07,0xC3,0xE0,0x03,0xC1,0xE0,0x03,0xC1,0xE0,
  0x03,0x81,0xC0,0x01,0x80,0xC0,0x7F,0x9F,0x07,0x83,0x01,0xF1,0xC0,0x3C,0x60,0x07,
  0xB0,0x01,0xF8,0x00,0x3E,0x00,0x07,0x80,0x01,0xE0,0x00,0xFC,0x00,0x6F,0x80,0x19,
  0xE0,0x0C,0x3C,0x06,0x0F,0x83,0x01,0xE3,0xF1,0xFE,0xFF,0x9F,0x9F,0x03,0x07,0x81,
  0x83,0xE1,0x80,0xF0,0xC0,0x7C,0xC0,0x1E,0x60,0x07,0xE0,0x03,0xE0,0x00,0xF0,0x00,
  0x78,0x00,0x3C,0x00,0x1E,0x00,0x0F,0x00,0x07,0x80,0x1F,0xF0,0x3F,0xFC,0x38,0x7C,
  0x20,0x78,0x20,0xF8,0x00,0xF0,0x01,0xE0,0x03,0xE0,0x03,0xC0,0x07,0x80,0x0F,0x80,
  0x0F,0x00,0x1F,0x02,0x3E,0x06,0x3C,0x06,0x7C,0x1E,0x7F,0xFE,0x3E,0x38,0x38,0x38,
  0x38,0x38,0x38,0x38,0x38,0x38,0x38,0x38,0x38,0x38,0x38,0x38,0x38,0x38,0x38,0x3E,
  0x60,0x60,0x60,0x30,0x30,0x30,0x18,0x18,0x0C,0x0C,0x0C,0x06,0x06,0x06,0x03,0x03,
  0x7C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,0x1C,
  0x1C,0x1C,0x1C,0x7C,0x03,0x00,0x0C,0x00,0x78,0x01,0xE0,0x0C,0xC0,0x33,0x01,0x86,
  0x06,0x18,0x30,0x30,0xC0,0xC6,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x07,0xFF,0x9F,0xFE,0x78,0x1C,0x0C,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x83,0x3C,0x21,0xE0,0x1E,0x3F,0xE7,0x9E,
  0x71,0xE7,0x1E,0x71,0xE7,0xFE,0x3F,0xF0,0xF8,0x03,0xC0,0x1E,0x00,0xF0,0x07,0x80,
  0x3C,0x01,0xFF,0x8F,0xFE,0x78,0xF3,0xC3,0x9E,0x1E,0xF0,0xF7,0x87,0x3C,0x39,0xE3,
  0xCF,0x3C,0x3F,0xC0,0x1F,0xC7,0x99,0xE1,0x3C,0x27,0x00,0xE0,0x1C,0x03,0xC0,0x78,
  0x07,0xF8,0x7F,0x00,0x01,0xF0,0x03,0xC0,0x0F,0x00,0x3C,0x00,0xF0,0x03,0xC1,0xFF,
  0x0F,0x3C,0x78,0xF1,0xE3,0xC7,0x8F,0x1E,0x3C,0x78,0xF1,0xE3,0xC7,0x8F,0x0F,0x7C,
  0x1F,0xF8,0x1F,0x07,0x71,0xE7,0x38,0xE7,0xFC,0xF0,0x1C,0x03,0xC0,0x78,0x07,0xF8,
  0x7E,0x00,0x0F,0x0F,0x8F,0x47,0x03,0x81,0xC3,0xFC,0xF8,0x38,0x1C,0x0E,0x07,0x03,
  0x81,0xC0,0xE0,0x70,0x7E,0x00,0x00,0x00,0x02,0x1F,0xE7,0xBC,0x79,0xE7,0x1E,0x79,
  0xE7,0xBC,0x3F,0x83,0x00,0x70,0x07,0xFE,0x7F,0xF3,0xFF,0x60,0x76,0x07,0x7B,0xE3,
  0xF8,0xF8,0x01,0xC0,0x0E,0x00,0x70,0x03,0x80,0x1C,0x00,0xEF,0x87,0xFE,0x38,0xF1,
  0xC7,0x8E,0x3C,0x71,0xE3,0x8F,0x1C,0x78,0xE3,0xC7,0x1E,0x7D,0xF8,0x10,0x70,0xE1,
  0xC0,0x00,0x3E,0x1C,0x38,0x70,0xE1,0xC3,0x87,0x0E,0x1C,0xFC,0x06,0x07,0x03,0xC1,
  0xC0,0x00,0x00,0xFC,0x1E,0x0F,0x07,0x83,0xC1,0xE0,0xF0,0x78,0x3C,0x1E,0x0F,0x07,
  0x83,0x89,0xC7,0xE3,0xC0,0xF8,0x00,0xE0,0x03,0x80,0x0E,0x00,0x38,0x00,0xE0,0x03,
  0x8F,0x8E,0x18,0x38,0xC0,0xE6,0x03,0xB8,0x0F,0xF0,0x3F,0xC0,0xE7,0x83,0x8F,0x0E,
  0x3C,0x7C,0xF8,0xF8,0xF0,0xE1,0xC3,0x87,0x0E,0x1C,0x38,0x70,0xE1,0xC3,0x87,0x0E,
  0x3C,0xFC,0x7B,0xE7,0xC3,0xFF,0xFC,0x38,0xF1,0xE3,0x8F,0x1E,0x38,0xF1,0xE3,0x8F,
  0x1E,0x38,0xF1,0xE3,0x8F,0x1E,0x38,0xF1,0xE3,0x8F,0x1E,0x7D,0xFB,0xF0,0x7B,0xE1,
  0xFF,0x8E,0x3C,0x71,0xE3,0x8F,0x1C,0x78,0xE3,0xC7,0x1E,0x38,0xF1,0xC7,0x9F,0x7E,
  0x1F,0x83,0xFC,0x79,0xE7,0x9E,0x79,0xE7,0x9E,0x79,0xE7,0x9E,0x79,0xE3,0xBC,0x1F,
  0x80,0xFF,0xC3,0xFF,0x9E,0x3C,0xF0,0xE7,0x87,0x3C,0x3D,0xE1,0xCF,0x0E,0x78,0xF3,
  0xEF,0x1F,0xF0,0xF0,0x07,0x80,0x3C,0x01,0xE0,0x1F,0xC0,0x00,0x00,0x7F,0xC3,0xCF,
  0x1E,0x3C,0x78,0xF1,0xE3,0xC7,0x8F,0x1E,0x3C,0x78,0xF1,0xE3,0xC3,0xFF,0x07,0xFC,
  0x00,0xF0,0x03,0xC0,0x0F,0x00,0x3C,0x01,0xF8,0x79,0xC7,0xF8,0xF1,0x1E,0x03,0xC0,
  0x78,0x0F,0x01,0xE0,0x3C,0x07,0x81,0xF8,0x00,0x3F,0x39,0x98,0x4E,0x07,0xE1,0xF8,
  0x7E,0x87,0x43,0xB1,0x9F,0x80,0x18,0x18,0x38,0xFF,0x7C,0x38,0x38,0x38,0x38,0x38,
  0x38,0x38,0x3F,0x1F,0xF9,0xF3,0xC7,0x9E,0x3C,0xF1,0xE7,0x8F,0x3C,0x79,0xE3,0xCF,
  0x1E,0x78,0xF1,0xFF,0x8F,0xBE,0xFC,0xF7,0x86,0x78,0x63,0xCC,0x3C,0xC1,0xE8,0x1F,
  0x80,0xF8,0x0F,0x00,0x70,0x06,0x00,0xFC,0x03,0x9E,0x18,0x47,0x8E,0x30,0xE3,0x8C,
  0x3D,0xF2,0x0F,0x7D,0x81,0xF7,0xC0,0x7C,0xF0,0x0E,0x3C,0x03,0x8E,0x00,0xE1,0x80,
  0xFC,0xE3,0x8C,0x3D,0x81,0xF0,0x1F,0x00,0xF0,0x0F,0x81,0xF8,0x33,0xC6,0x1E,0xF3,
  0xF0,0xFC,0xF7,0x86,0x78,0x63,0xCC,0x3C,0xC1,0xE8,0x1F,0x80,0xF0,0x0F,0x00,0xF0,
  0x06,0x00,0x60,0x04,0x0C,0xC0,0xF8,0x0F,0x00,0x7F,0xCC,0xF1,0x1E,0x07,0x80,0xF0,
  0x3C,0x0F,0x01,0xE2,0x78,0x4F,0x1B,0xFF,0x00,0x07,0x87,0x07,0x83,0x81,0xC0,0xE0,
  0x70,0x38,0x3C,0x3C,0x0F,0x03,0x81,0xC0,0xE0,0x70,0x38,0x1C,0x0F,0x03,0x80,0xF0,
  0x31,0x8C,0x63,0x18,0xC6,0x31,0x8C,0x63,0x18,0xC6,0x31,0x8C,0x63,0x18,0x78,0x0E,
  0x07,0x03,0x81,0xC0,0xE0,0x70,0x3C,0x0E,0x03,0xC3,0x83,0xC1,0xC0,0xE0,0x70,0x38,
  0x1C,0x0E,0x0F,0x0F,0x00,0x38,0x33,0xF1,0xB9,0xCD,0x87,0xEC,0x1E,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,
};
const GFXglyph FWSerifBold12Glyphs[] PROGMEM = {
  {0,0,0,6,0,0},
  {0,8,16,8,0,-16},
  {16,13,16,13,0,-16},
  {42,12,16,12,0,-16},
  {66,12,20,12,0,-18},
  {96,24,16,24,0,-16},
  {144,20,16,20,0,-16},
  {184,7,16,7,0,-16},
  {198,8,22,8,0,-17},
  {220,8,22,8,0,-17},
  {242,12,16,12,0,-16},
  {266,14,14,14,0,-14},
  {291,6,8,6,0,-4},
  {297,8,7,8,0,-7},
  {304,6,4,6,0,-4},
  {307,8,16,7,-1,-16},
  {323,12,16,12,0,-16},
  {347,12,16,12,0,-16},
  {371,12,16,12,0,-16},
  {395,12,16,12,0,-16},
  {419,12,16,12,0,-16},
  {443,12,16,12,0,-16},
  {467,12,16,12,0,-16},
  {491,12,16,12,0,-16},
  {515,12,16,12,0,-16},
  {539,12,16,12,0,-16},
  {563,8,11,8,0,-11},
  {574,8,15,8,0,-11},
  {589,14,14,14,0,-14},
  {614,14,11,14,0,-11},
  {634,14,14,14,0,-14},
  {659,12,16,12,0,-16},
  {683,22,21,22,0,-16},
  {741,18,16,17,0,-16},
  {777,16,17,16,0,-16},
  {811,17,16,17,0,-16},
  {845,17,17,17,0,-16},
  {882,16,16,16,0,-16},
  {914,15,16,15,0,-16},
  {944,19,16,19,0,-16},
  {982,19,16,19,0,-16},
  {1020,9,16,9,0,-16},
  {1038,12,16,12,0,-16},
  {1062,19,16,19,0,-16},
  {1100,16,16,16,0,-16},
  {1132,23,16,23,0,-16},
  {1178,18,16,17,0,-16},
  {1214,19,16,19,0,-16},
  {1252,15,16,15,0,-16},
  {1282,19,20,19,0,-16},
  {1330,18,16,17,0,-16},
  {1366,13,16,13,0,-16},
  {1392,16,16,16,0,-16},
  {1424,17,16,17,0,-16},
  {1458,18,16,17,0,-16},
  {1494,24,16,24,0,-16},
  {1542,18,16,17,0,-16},
  {1578,17,16,17,0,-16},
  {1612,16,16,16,0,-16},
  {1644,8,20,8,0,-17},
  {1664,8,16,7,-1,-16},
  {1680,8,20,8,0,-17},
  {1700,14,16,14,0,-16},
  {1728,14,4,12,-1,0},
  {1735,8,16,8,0,-16},
  {1751,12,11,12,0,-11},
  {1768,13,17,13,0,-17},
  {1796,11,11,11,0,-11},
  {1812,14,17,13,0,-17},
  {1842,11,11,11,0,-11},
  {1858,9,17,8,0,-17},
  {1878,12,18,12,0,-13},
  {1905,13,17,13,0,-17},
  {1933,7,17,7,0,-17},
  {1948,9,22,8,-1,-17},
  {1973,14,17,13,0,-17},
  {2003,7,17,7,0,-17},
  {2018,20,11,20,0,-11},
  {2046,13,11,13,0,-11},
  {2064,12,11,12,0,-11},
  {2081,13,16,13,0,-11},
  {2107,14,17,13,0,-12},
  {2137,11,11,11,0,-11},
  {2153,9,11,9,0,-11},
  {2166,8,14,8,0,-14},
  {2180,13,11,13,0,-11},
  {2198,12,11,12,0,-11},
  {2215,18,11,17,0,-11},
  {2240,12,11,12,0,-11},
  {2257,12,16,12,0,-11},
  {2281,11,11,11,0,-11},
  {2297,9,20,9,0,-17},
  {2320,5,22,5,0,-17},
  {2334,9,20,9,0,-17},
  {2357,13,10,12,0,-10},
};
const GFXfont FWSerifBold12 PROGMEM = {(uint8_t *)FWSerifBold12Bitmaps, (GFXglyph *)FWSerifBold12Glyphs, 0x20, 0x7E, 29};
const uint8_t FWSans6Bitmaps[] PROGMEM = {
  0xFE,0x80,0xB6,0x80,0x24,0x4B,0xF9,0x22,0x89,0x3F,0xA4,0x48,0x10,0xF9,0x52,0x87,
  0x07,0x85,0x89,0xD6,0xF8,0x40,0x71,0x12,0x22,0x48,0x29,0x07,0x5C,0x12,0x82,0x48,
  0x8A,0x11,0xC0,0x18,0x24,0x24,0x38,0x72,0x52,0x8C,0x44,0x7B,0xE0,0x4A,0x49,0x24,
  0x89,0x80,0xA5,0x55,0x68,0x27,0xC8,0xA0,0x21,0x3E,0x42,0x00,0xE0,0xC0,0x80,0x25,
  0x24,0x94,0x80,0x38,0x89,0x12,0x2C,0x68,0x91,0x22,0x38,0x65,0x08,0x42,0x10,0x84,
  0xF8,0x74,0x42,0x11,0x11,0x10,0xF8,0x74,0x42,0x13,0x04,0x31,0x70,0x08,0x30,0x61,
  0x44,0x89,0x3F,0x84,0x08,0xFC,0x21,0xE8,0x84,0x31,0xF0,0x74,0x61,0xE8,0xC6,0x31,
  0x70,0xF8,0x44,0x22,0x10,0x88,0x40,0x74,0x63,0x17,0x46,0x31,0x70,0x74,0x63,0x18,
  0xBC,0x31,0x70,0x82,0x83,0x80,0x0B,0xA0,0xE0,0x80,0xF8,0x01,0xF0,0x83,0x82,0xE8,
  0x00,0x72,0x20,0xC2,0x18,0xC2,0x00,0x20,0x1F,0x08,0x24,0xD6,0x4D,0xA2,0x68,0x9A,
  0x6E,0x6E,0x80,0x10,0x43,0xE0,0x10,0x50,0xA1,0x44,0x4F,0x91,0x63,0x82,0xFA,0x38,
  0x63,0xFA,0x18,0x61,0xF8,0x3D,0x86,0x04,0x08,0x10,0x20,0x21,0x3C,0xF9,0x0E,0x0C,
  0x18,0x30,0x60,0xC2,0xF8,0xFE,0x08,0x20,0xFE,0x08,0x20,0xFC,0xFE,0x08,0x20,0xFA,
  0x08,0x20,0x80,0x7D,0x8E,0x04,0x08,0xF0,0x60,0xE3,0x3C,0x83,0x06,0x0C,0x1F,0xF0,
  0x60,0xC1,0x82,0xFF,0x80,0x38,0x42,0x10,0x84,0x39,0x70,0x86,0x29,0x28,0xE2,0x48,
  0xA3,0x84,0x82,0x08,0x20,0x82,0x08,0x20,0xFC,0xC3,0x8F,0x1E,0x3A,0xB5,0x6A,0xC9,
  0x92,0xC3,0x86,0x8D,0x19,0x31,0x62,0xC3,0x86,0x7D,0x8E,0x0C,0x18,0x30,0x60,0xE3,
  0x7C,0xFA,0x18,0x61,0x87,0xE8,0x20,0x80,0x7D,0x8E,0x0C,0x18,0x30,0x60,0xE3,0x7C,
  0x30,0x30,0xFD,0x06,0x0C,0x1F,0xD1,0x21,0x43,0x82,0x7A,0x18,0x38,0x1C,0x10,0x61,
  0x78,0xFE,0x20,0x40,0x81,0x02,0x04,0x08,0x10,0x83,0x06,0x0C,0x18,0x30,0x60,0xE3,
  0x7C,0x82,0x89,0x12,0x26,0xC5,0x0A,0x14,0x10,0x84,0x38,0x8D,0x29,0x25,0x24,0xA4,
  0xD5,0x8C,0x61,0x8C,0x31,0x80,0x8C,0x54,0xE2,0x29,0x51,0x88,0x8C,0x54,0xA2,0x10,
  0x84,0x20,0x7C,0x08,0x20,0xC1,0x04,0x18,0x20,0xFE,0xEA,0xAA,0xAC,0x91,0x24,0x91,
  0x20,0xD5,0x55,0x5C,0x22,0x95,0x10,0xFE,0x90,0x72,0x20,0xBE,0x8A,0x6E,0xC0,0x84,
  0x3F,0x18,0xC6,0x31,0xF8,0x74,0xE1,0x08,0x4D,0xC0,0x08,0x7F,0x18,0xC6,0x31,0xF8,
  0x74,0x63,0xF8,0x45,0xC0,0x6B,0xA4,0x92,0x40,0xFC,0xE3,0x18,0xCF,0xA1,0xF0,0x84,
  0x3F,0x18,0xC6,0x31,0x88,0xBF,0x80,0x45,0x55,0x5C,0x84,0x25,0x6A,0x72,0x92,0x98,
  0xFF,0x80,0xBB,0xE6,0x62,0x31,0x18,0x8C,0x46,0x22,0xFC,0x63,0x18,0xC6,0x20,0x74,
  0x63,0x18,0xC5,0xC0,0xFC,0x63,0x18,0xC7,0xF0,0x80,0xFC,0x63,0x18,0xC7,0xE1,0x08,
  0xF2,0x49,0x20,0x7D,0x14,0x0F,0x07,0x17,0xC0,0x4B,0xA4,0x92,0x60,0x8C,0x63,0x18,
  0xC7,0xE0,0x8C,0x54,0xA5,0x28,0x80,0x88,0xCA,0x55,0x4A,0xA5,0x52,0xA8,0x88,0xDA,
  0x94,0x45,0x2A,0x60,0x8E,0x54,0xA5,0x10,0x84,0xC0,0x70,0x8C,0x44,0x23,0xE0,0x36,
  0x44,0x48,0x44,0x46,0x30,0xFF,0xF0,0xC6,0x22,0x21,0x22,0x26,0xC0,0xE1,0xC0
};
const GFXglyph FWSans6Glyphs[] PROGMEM = {
  {0,0,0,3,0,0},
  {0,1,9,3,1,-9},
  {2,3,3,4,1,-9},
  {4,7,9,7,0,-9},
  {12,7,11,7,0,-10},
  {22,11,9,11,0,-9},
  {35,8,9,8,0,-9},
  {44,1,3,2,1,-9},
  {45,3,11,4,1,-9},
  {50,2,11,4,1,-9},
  {53,5,4,5,0,-9},
  {56,5,5,7,1,-8},
  {60,1,3,3,1,-1},
  {61,2,1,4,1,-4},
  {62,1,1,3,1,-1},
  {63,3,9,3,0,-9},
  {67,7,9,7,0,-9},
  {75,5,9,7,1,-9},
  {81,5,9,7,1,-9},
  {87,5,9,7,1,-9},
  {93,7,9,7,0,-9},
  {101,5,9,7,1,-9},
  {107,5,9,7,1,-9},
  {113,5,9,7,1,-9},
  {119,5,9,7,1,-9},
  {125,5,9,7,1,-9},
  {131,1,7,3,1,-7},
  {132,1,9,3,1,-7},
  {134,5,5,7,1,-7},
  {138,5,4,7,1,-6},
  {141,5,5,7,1,-7},
  {145,6,9,7,1,-9},
  {152,10,11,12,1,-9},
  {166,7,9,8,0,-9},
  {174,6,9,8,1,-9},
  {181,7,9,9,1,-9},
  {189,7,9,9,1,-9},
  {197,6,9,8,1,-9},
  {204,6,9,7,1,-9},
  {211,7,9,9,1,-9},
  {219,7,9,9,1,-9},
  {227,1,9,3,1,-9},
  {229,5,9,6,0,-9},
  {235,6,9,8,1,-9},
  {242,6,9,7,1,-9},
  {249,7,9,10,1,-9},
  {257,7,9,9,1,-9},
  {265,7,9,9,1,-9},
  {273,6,9,8,1,-9},
  {280,7,11,9,1,-9},
  {290,7,9,9,1,-9},
  {298,6,9,8,1,-9},
  {305,7,9,7,0,-9},
  {313,7,9,9,1,-9},
  {321,7,9,8,0,-9},
  {329,11,9,11,0,-9},
  {342,5,9,8,1,-9},
  {348,5,9,8,1,-9},
  {354,7,9,7,0,-9},
  {362,2,11,3,1,-9},
  {365,3,9,3,0,-9},
  {369,2,11,3,0,-9},
  {372,5,4,6,0,-9},
  {375,7,1,7,-1,2},
  {376,2,2,4,1,-10},
  {377,6,7,7,1,-7},
  {383,5,9,7,1,-9},
  {389,5,7,6,1,-7},
  {394,5,9,7,1,-9},
  {400,5,7,7,1,-7},
  {405,3,9,3,0,-9},
  {409,5,9,7,1,-7},
  {415,5,9,7,1,-9},
  {421,1,9,3,1,-9},
  {423,2,11,3,-1,-9},
  {426,5,9,6,1,-9},
  {432,1,9,3,1,-9},
  {434,9,7,10,1,-7},
  {442,5,7,7,1,-7},
  {447,5,7,7,1,-7},
  {452,5,9,7,1,-7},
  {458,5,9,7,1,-7},
  {464,3,7,4,1,-7},
  {467,6,7,6,0,-7},
  {473,3,9,3,0,-9},
  {477,5,7,7,1,-7},
  {482,5,7,6,0,-7},
  {487,9,7,9,-1,-7},
  {495,5,7,6,0,-7},
  {500,5,9,6,0,-7},
  {506,5,7,6,0,-7},
  {511,4,11,4,0,-9},
  {517,1,12,3,1,-9},
  {519,4,11,4,0,-9},
  {525,5,2,7,1,-6}
};
const GFXfont FWSans6 PROGMEM = {(uint8_t *)FWSans6Bitmaps, (GFXglyph *)FWSans6Glyphs, 0x20, 0x7E, 14};

#include <LittleFS.h>              // airline logos live in flash (the "spiffs" partition)

// ---------------- USER SETTINGS ----------------
#define DEF_WIFI_SSID   "YOUR_WIFI_NAME"
#define DEF_WIFI_PASS   "YOUR_WIFI_PASSWORD"
#define HOSTNAME    "flyoverwall"
#define OTA_USER    "admin"          // web page login
#define DEF_NTP1 "pool.ntp.org"          // time servers (NTP); changeable on Settings
#define DEF_NTP2 "time.nist.gov"
#define DEF_WEB_PASS "password"      // factory password for the web page, Arduino IDE upload and the setup Wi-Fi (change it on /password)
#define FW_VERSION  "20261228e"
bool remoteSnapDue = false;                              // remote access: a settings snapshot is waiting to be posted
char remoteMsg[130] = ""; unsigned long remoteMsgUntil = 0; bool remoteMsgDrawn = false;   // a message sent from the app
#define FW_FOOT "<hr><p style='font-size:.8em;color:#666'>FlyoverWall firmware v" FW_VERSION " (build " __DATE__ " " __TIME__ ")<br><a href='https://flyoverwall.com'>flyoverwall.com</a> &middot; &copy; 2026 Shane Curd, <a href='mailto:shaneonthemoon@gmail.com'>shaneonthemoon@gmail.com</a>, shaneonthemoon.com<br>Free software, GPL-3.0-or-later, no warranty. Source: github.com/ShaneOPX/flyover-wall</p>"

// ---- flight settings ----
#define DEF_HOME_LAT        39.0170      // Blue Springs, MO (64014) - approximate, edit if you like
#define DEF_HOME_LON       -94.2816
#define DEF_RADIUS_MILES    20.0         // 20 mi = 32.2 km (FlyoverWall app goes up to 28 mi)
#define DEF_POLL_SECONDS    30           // OpenSky: ~1 credit per poll; 30 s = 2,880/day of your 4,000
#define DEF_AEROAPI_DAILY_CAP 100        // max FlightAware lookups per 24 h (cost guard)
#define DEF_NEED_ROUTE      true         // true = only show flights with a known origin AND destination
#define DEF_SHOW_ON_GROUND  false        // hide planes sitting on the ground
#define DEF_IDLE_SHOW_RADAR false        // true = small radar travels with the clock
#define DEF_ALIAS           "EDV,DL,Delta,DELTA\nROU,RV,Air Canada,AIR|CANADA\nEJM,EJA,NetJets,NETJETS"
#define DEF_HIDE_COMM       false
#define DEF_HIDE_MIL        false
#define DEF_HIDE_PRIV       true         // private planes (N-number callsigns) hidden by default
#define DEF_FN_SPACE        false
#define DEF_NIGHT_ON        false
#define DEF_NIGHT_START     22*60        // 10:00 PM
#define DEF_NIGHT_END       6*60         // 6:00 AM
#define DEF_NIGHT_BRI       10
#define DEF_CITY_FONT       3
#define DEF_TIME_FONT       1
#define DEF_COL_CITY        0x93E3FD
#define DEF_COL_ICON        0xFFFFFF
#define DEF_HOP_SECONDS     0            // 0 = glide continuously; 10 = jump every 10 seconds
#define DEF_HOP_PIXELS      8            // how far each jump moves
#define DEF_COL_TIME        0xF0F2F5   // (132, 183, 200) soft blue; it was dark red 0xB90E0E. Only boards with no saved color use it
#define DEF_COL_DATE        0x648CBE
#define DEF_COL_SCAN        0x3C9678
#define DEF_IDLE_MOVE_X_MS  4000         // idle block moves 1 px sideways every this many ms
#define DEF_IDLE_MOVE_Y_MS  4000         // ...and 1 px up/down every this many ms
#define DEF_LOG_ON_PANEL    false         // true = show the log on the panels when no plane is in range
#define DEF_CYCLE_SECONDS   8            // seconds per plane when several are in range
#define TIMEZONE        "CST6CDT,M3.2.0,M11.1.0"   // US Central, daylight saving automatic

// ---- API keys: none are built in. Each owner needs their own OpenSky and FlightAware accounts ----
#define DEF_OPENSKY_CLIENT_ID     ""     // every owner enters their own keys on /settings
#define DEF_OPENSKY_CLIENT_SECRET ""
#define DEF_AEROAPI_KEY           ""
#define OPENSKY_TOKEN_URL "https://auth.opensky-network.org/auth/realms/opensky-network/protocol/openid-connect/token"
#define OPENSKY_BASE_URL  "https://opensky-network.org"
#define AEROAPI_BASE_URL  "https://aeroapi.flightaware.com/aeroapi"
// TLS: certificates are NOT checked (setInsecure) to keep stage 1 simple. Fine on a home
// network for testing; real certificate checking is a later hardening step.

#define PANEL_RES_X  64
#define PANEL_RES_Y  64
#define DEF_PANELS   3                   // 64x64 panels in the chain: 2 (128x64) or 3 (192x64)
#define DEF_BRIGHTNESS   60              // 0-255. Keep low until the big power supply is in.
#define COLOR_DEPTH_BITS 6           // 8 = smoothest color, 6 = frees RAM (needed for HTTPS)
#define defDepth(panels) 4   // 4 bits for every panel count leaves the most room for secure connections (a macro keeps the Arduino prototype step happy)

#ifdef FW_MINER
// ==== MINER CORE BEGIN (no Arduino calls; the same code is tested on a PC) ====
// Compact Bitcoin "lottery" miner: SHA-256 double hash, Stratum v1 client logic.
// Byte-order conventions follow NerdMiner v2 (GPL-3.0, github.com/BitMaker-hub/NerdMiner_v2).
#include <string>
#include <vector>
#include <math.h>
#include <stdio.h>
#include <string.h>
#ifndef IRAM_ATTR
#define IRAM_ATTR
#endif

namespace mn {

static const uint32_t K256[64] = {
  0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
  0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
  0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
  0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
  0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
  0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
  0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
  0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
static const uint32_t IV256[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};

static inline uint32_t ror(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }

// one SHA-256 compression: st = st + compress(st, in); in = 16 big-endian words
IRAM_ATTR static void transform(uint32_t st[8], const uint32_t in[16]) {
  uint32_t w[64];
  for (int i = 0; i < 16; i++) w[i] = in[i];
  for (int i = 16; i < 64; i++) {
    uint32_t s0 = ror(w[i - 15], 7) ^ ror(w[i - 15], 18) ^ (w[i - 15] >> 3);
    uint32_t s1 = ror(w[i - 2], 17) ^ ror(w[i - 2], 19) ^ (w[i - 2] >> 10);
    w[i] = w[i - 16] + s0 + w[i - 7] + s1;
  }
  uint32_t a = st[0], b = st[1], c = st[2], d = st[3], e = st[4], f = st[5], g = st[6], h = st[7];
  for (int i = 0; i < 64; i++) {
    uint32_t t1 = h + (ror(e, 6) ^ ror(e, 11) ^ ror(e, 25)) + ((e & f) ^ (~e & g)) + K256[i] + w[i];
    uint32_t t2 = (ror(a, 2) ^ ror(a, 13) ^ ror(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
    h = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
  }
  st[0] += a; st[1] += b; st[2] += c; st[3] += d; st[4] += e; st[5] += f; st[6] += g; st[7] += h;
}

struct Sha {
  uint32_t h[8]; uint8_t b[64]; size_t f; uint64_t n;
  void init() { memcpy(h, IV256, 32); f = 0; n = 0; }
  void add(const uint8_t *p, size_t l) {
    n += l;
    while (l) {
      size_t c = 64 - f; if (c > l) c = l;
      memcpy(b + f, p, c); f += c; p += c; l -= c;
      if (f == 64) {
        uint32_t w[16];
        for (int i = 0; i < 16; i++) w[i] = ((uint32_t)b[4 * i] << 24) | ((uint32_t)b[4 * i + 1] << 16) | ((uint32_t)b[4 * i + 2] << 8) | b[4 * i + 3];
        transform(h, w); f = 0;
      }
    }
  }
  void done(uint8_t out[32]) {
    uint64_t bits = n * 8; uint8_t p = 0x80, z = 0;
    add(&p, 1); while (f != 56) add(&z, 1);
    uint8_t lb[8]; for (int i = 0; i < 8; i++) lb[i] = (uint8_t)(bits >> (56 - 8 * i));
    add(lb, 8);
    for (int i = 0; i < 8; i++) { out[4 * i] = h[i] >> 24; out[4 * i + 1] = h[i] >> 16; out[4 * i + 2] = h[i] >> 8; out[4 * i + 3] = h[i]; }
  }
};

static void dsha(const uint8_t *p, size_t l, uint8_t out[32]) {
  Sha s; uint8_t t[32];
  s.init(); s.add(p, l); s.done(t);
  s.init(); s.add(t, 32); s.done(out);
}

static int hv(char c) { if (c >= '0' && c <= '9') return c - '0'; if (c >= 'a' && c <= 'f') return c - 'a' + 10; if (c >= 'A' && c <= 'F') return c - 'A' + 10; return -1; }
static bool unhex(const char *s, std::vector<uint8_t> &o) {
  o.clear(); if (!s) return false;
  size_t n = strlen(s); if (n % 2) return false;
  for (size_t i = 0; i < n; i += 2) { int a = hv(s[i]), b = hv(s[i + 1]); if (a < 0 || b < 0) return false; o.push_back((uint8_t)(a << 4 | b)); }
  return true;
}
static std::string tohex(const uint8_t *p, size_t n) {
  static const char *D = "0123456789abcdef"; std::string r;
  for (size_t i = 0; i < n; i++) { r += D[p[i] >> 4]; r += D[p[i] & 15]; }
  return r;
}

// ---- difficulty helpers (256-bit numbers are 32 bytes, least significant byte first)
static void diffToTarget(double d, uint8_t t[32]) {
  if (!(d > 1e-9)) d = 1e-9;
  double v = ldexp(65535.0, 208) / d;
  if (v >= ldexp(1.0, 256)) { memset(t, 0xFF, 32); return; }
  for (int k = 31; k >= 0; k--) { double u = ldexp(1.0, 8 * k); double q = floor(v / u); if (q > 255) q = 255; t[k] = (uint8_t)q; v -= q * u; }
}
static double hashToDiff(const uint8_t h[32]) {
  double v = 0; for (int i = 31; i >= 0; i--) v = v * 256.0 + h[i];
  if (v < 1.0) v = 1.0;
  return ldexp(65535.0, 208) / v;
}
static bool lessEq(const uint8_t a[32], const uint8_t b[32]) {         // a <= b
  for (int i = 31; i >= 0; i--) { if (a[i] < b[i]) return true; if (a[i] > b[i]) return false; }
  return true;
}
static uint32_t top32(const uint8_t t[32]) { return ((uint32_t)t[31] << 24) | ((uint32_t)t[30] << 16) | ((uint32_t)t[29] << 8) | t[28]; }

// ---- one mining.notify job
struct Job {
  std::string id, timeHex;
  uint8_t prev[32], ver[4], bits[4], time[4];
  std::vector<uint8_t> cb1, cb2, branch;      // branch = merkle branch hashes, 32 bytes each
};

static bool word4(const char *s, uint8_t out[4]) {      // hex number -> header byte order (little endian)
  std::vector<uint8_t> v; if (!unhex(s, v) || v.size() != 4) return false;
  for (int k = 0; k < 4; k++) out[k] = v[3 - k];
  return true;
}
template <class ARR> static bool parseJob(ARR p, Job &j) {
  if (p.size() < 8) return false;
  const char *id = p[0].template as<const char *>(), *prev = p[1].template as<const char *>();
  const char *c1 = p[2].template as<const char *>(), *c2 = p[3].template as<const char *>();
  const char *tm = p[7].template as<const char *>();
  if (!id || !prev || !c1 || !c2 || !tm) return false;
  std::vector<uint8_t> v;
  if (!unhex(prev, v) || v.size() != 32) return false;
  for (int w = 0; w < 8; w++) for (int k = 0; k < 4; k++) j.prev[w * 4 + k] = v[w * 4 + 3 - k];   // each 4-byte word reversed
  if (!unhex(c1, j.cb1) || !unhex(c2, j.cb2)) return false;
  j.branch.clear();
  for (auto e : p[4].template as<ARR>()) {
    std::vector<uint8_t> b; if (!unhex(e.template as<const char *>(), b) || b.size() != 32) return false;
    j.branch.insert(j.branch.end(), b.begin(), b.end());
  }
  if (!word4(p[5].template as<const char *>(), j.ver) || !word4(p[6].template as<const char *>(), j.bits) || !word4(tm, j.time)) return false;
  j.id = id; j.timeHex = tm;
  return true;
}

// ---- header ready for nonce search
struct Work {
  uint8_t hdr[80];
  uint32_t mid[8], tail[3];
  std::string jobId, timeHex, en2hex;
};

static void buildWork(const Job &j, const std::vector<uint8_t> &en1, int en2size, uint64_t en2, Work &w) {
  std::vector<uint8_t> e2(en2size, 0);
  for (int i = 0; i < 8 && i < en2size; i++) e2[en2size - 1 - i] = (uint8_t)(en2 >> (8 * i));
  std::vector<uint8_t> cb(j.cb1);
  cb.insert(cb.end(), en1.begin(), en1.end()); cb.insert(cb.end(), e2.begin(), e2.end()); cb.insert(cb.end(), j.cb2.begin(), j.cb2.end());
  uint8_t root[32]; dsha(cb.data(), cb.size(), root);
  for (size_t i = 0; i + 32 <= j.branch.size(); i += 32) {
    uint8_t cat[64]; memcpy(cat, root, 32); memcpy(cat + 32, &j.branch[i], 32); dsha(cat, 64, root);
  }
  memcpy(w.hdr, j.ver, 4); memcpy(w.hdr + 4, j.prev, 32); memcpy(w.hdr + 36, root, 32);
  memcpy(w.hdr + 68, j.time, 4); memcpy(w.hdr + 72, j.bits, 4); memset(w.hdr + 76, 0, 4);
  uint32_t in[16];
  for (int i = 0; i < 16; i++) in[i] = ((uint32_t)w.hdr[4 * i] << 24) | ((uint32_t)w.hdr[4 * i + 1] << 16) | ((uint32_t)w.hdr[4 * i + 2] << 8) | w.hdr[4 * i + 3];
  memcpy(w.mid, IV256, 32); transform(w.mid, in);
  for (int i = 0; i < 3; i++) w.tail[i] = ((uint32_t)w.hdr[64 + 4 * i] << 24) | ((uint32_t)w.hdr[65 + 4 * i] << 16) | ((uint32_t)w.hdr[66 + 4 * i] << 8) | w.hdr[67 + 4 * i];
  w.jobId = j.id; w.timeHex = j.timeHex; w.en2hex = tohex(e2.data(), e2.size());
}

static void fullHash(const Work &w, uint32_t nonce, uint8_t out[32]) {
  uint8_t h[80]; memcpy(h, w.hdr, 80);
  h[76] = (uint8_t)nonce; h[77] = (uint8_t)(nonce >> 8); h[78] = (uint8_t)(nonce >> 16); h[79] = (uint8_t)(nonce >> 24);
  dsha(h, 80, out);
}

// try nonces n0 .. n0+count-1; keeps those whose top 32 hash bits are <= filterTop
IRAM_ATTR static int scan(const Work &w, uint32_t n0, uint32_t count, uint32_t filterTop, uint32_t *hits, int maxHits) {
  uint32_t a[16], b[16], s[8]; int nh = 0;
  a[0] = w.tail[0]; a[1] = w.tail[1]; a[2] = w.tail[2]; a[4] = 0x80000000u; for (int i = 5; i < 15; i++) a[i] = 0; a[15] = 640;
  b[8] = 0x80000000u; for (int i = 9; i < 15; i++) b[i] = 0; b[15] = 256;
  for (uint32_t i = 0; i < count; i++) {
    uint32_t n = n0 + i;
    a[3] = __builtin_bswap32(n);
    memcpy(s, w.mid, 32); transform(s, a);
    for (int j = 0; j < 8; j++) b[j] = s[j];
    memcpy(s, IV256, 32); transform(s, b);
    if (__builtin_bswap32(s[7]) <= filterTop && nh < maxHits) hits[nh++] = n;
  }
  return nh;
}

// ---- Stratum v1 client logic (the caller supplies the socket)
struct Link {
  virtual ~Link() {}
  virtual bool open(const char *host, uint16_t port) = 0;
  virtual void write(const std::string &s) = 0;
  virtual int readLine(std::string &line) = 0;           // 1 = a line, 0 = nothing yet, -1 = connection lost
  virtual void shut() = 0;
};

struct Stratum {
  Link *lk = nullptr;
  std::string user, pass, err;
  double suggest = 0.001, diff = 1;
  int state = 0;                                           // 0 idle, 1 subscribing, 2 logging in, 3 ready
  std::vector<uint8_t> en1; int en2size = 4;
  bool haveJob = false, newJob = false, diffChanged = false;
  Job job;
  uint32_t accepted = 0, rejected = 0, nextId = 100;

  void sendDoc(JsonDocument &d) { std::string s; serializeJson(d, s); s += "\n"; lk->write(s); }
  bool connect(const char *host, uint16_t port) {
    en1.clear(); haveJob = newJob = false; err.clear(); state = 1; nextId = 100;
    if (!lk->open(host, port)) { err = "no connection"; state = 0; return false; }
    JsonDocument d; d["id"] = 1; d["method"] = "mining.subscribe"; d["params"].to<JsonArray>().add("SocialSign");
    sendDoc(d); return true;
  }
  void submit(const Work &w, uint32_t nonce) {
    char nn[12]; snprintf(nn, sizeof nn, "%08x", (unsigned)nonce);
    JsonDocument d; d["id"] = nextId++; d["method"] = "mining.submit";
    JsonArray p = d["params"].to<JsonArray>(); p.add(user); p.add(w.jobId); p.add(w.en2hex); p.add(w.timeHex); p.add(nn);
    sendDoc(d);
  }
  void handle(const std::string &line) {
    JsonDocument d; if (deserializeJson(d, line)) return;
    const char *m = d["method"] | "";
    if (*m) {
      if (!strcmp(m, "mining.notify")) { Job j; if (parseJob(d["params"].as<JsonArray>(), j)) { job = j; haveJob = newJob = true; } }
      else if (!strcmp(m, "mining.set_difficulty")) { double v = d["params"][0] | 0.0; if (v > 0) { diff = v; diffChanged = true; } }
      else if (!strcmp(m, "mining.set_extranonce")) { std::vector<uint8_t> e; if (unhex(d["params"][0] | "", e)) { en1 = e; en2size = d["params"][1] | en2size; } }
      else if (!strcmp(m, "client.reconnect")) { state = 0; err = "pool asked to reconnect"; }
      return;
    }
    uint32_t id = d["id"] | 0;
    if (id == 1) {
      std::vector<uint8_t> e; int sz = d["result"][2] | 0;
      if (!unhex(d["result"][1] | "", e) || sz < 1 || sz > 16) { err = "bad pool reply"; state = 0; return; }
      en1 = e; en2size = sz; state = 2;
      JsonDocument a; a["id"] = 2; a["method"] = "mining.authorize"; JsonArray p = a["params"].to<JsonArray>(); p.add(user); p.add(pass);
      sendDoc(a);
      if (suggest > 0) { JsonDocument s; s["id"] = 3; s["method"] = "mining.suggest_difficulty"; s["params"].to<JsonArray>().add(suggest); sendDoc(s); }
    } else if (id == 2) {
      if (d["result"] | false) state = 3; else { err = "pool refused the login"; state = 0; }
    } else if (id >= 100) {
      if (d["result"] | false) accepted++; else { rejected++; err = "share rejected"; }
    }
  }
  bool poll() {                                            // false when the connection is gone
    std::string line; int r;
    for (int i = 0; i < 12 && (r = lk->readLine(line)) > 0; i++) handle(line);
    if (state == 0) return false;
    if (r < 0) { state = 0; if (err.empty()) err = "connection lost"; return false; }
    return true;
  }
};

}  // namespace mn
// ==== MINER CORE END ====
#endif

// SeenGreat RGB Matrix Adapter rev 1.1 (V1.x) on ESP32-DevKitC - verified working
// SeenGreat pin maps (from the SeenGreat wiki). V1.x is verified working on rev 1.1; V2.x is from the wiki, not tested here.
struct PinSet { uint8_t r1, g1, b1, r2, g2, b2, a, b, c, d, e, clk, lat, oe; };
// ESP32-S3-DevKitC-1 pin maps from the SeenGreat wiki (section 4.1.1)
static const PinSet PINS_V1 = {37,  6, 36, 35,  5,  0, 45,  1, 48,  2,  4, 47, 38, 21};   // uses 35-37 (PSRAM pins on R8 modules) and 0/45 (strapping)
static const PinSet PINS_V2 = {18,  8, 17, 16,  1, 15,  7, 48,  6, 47,  2,  5, 21,  4};
#define DEF_SHIELD 2                 // factory default for NEW boards: 1 = V1.x, 2 = V2.x
#define FLIP_MS 45000UL              // a new board that nobody has set up yet tries the other adapter version every 45 seconds
bool flipActive = false, flipTouched = false;   // flipping: no adapter version has been confirmed yet; touched: someone is using the setup pages
// -----------------------------------------------

// (types first, so the Arduino IDE auto-prototypes can see them)
struct Plane {
  char  icao[8]; char call[10];
  float lat, lon, altFt, mph, track, distMi, vr;     // vr = vertical rate, m/s (+ climbing)
  bool  ground; int cat;
  bool  fix;                                         // tracked flights: a position is known
  uint16_t sq; char ctry[24];                        // transponder code (squawk), and the country the aircraft is registered in (OpenSky)
  uint32_t seenAt; bool ghost;                       // millis() of the last check that saw it; ghost = it has left the area and is only kept for the 'keep on screen' time
};
struct Info {                 // FlightAware answer, cached per callsign
  char call[10]; bool used, done;
  uint8_t tries, adsb; char identIata[12]; char airline[6]; char orig[6]; char dest[6]; char type[8]; char reg[10]; char status[20];
  unsigned long when;
  char ocity[16], dcity[16];                 // city names (plain letters, cut to 15), shown under the airport codes
  uint8_t prog; uint16_t eteMin; uint32_t progAt;   // journey progress 0-100 (255 = unknown) when it was read (clock seconds), and the filed trip time in minutes
};
struct Track {                                             // one flight you asked the display to follow (see /track)
  bool used; uint8_t src; char ident[10]; char date[11]; char hhmm[6]; char orig[6]; char dest[6];   // what you typed
  Info inf;                                                // what the screen draws from (callsign, airline, route, type)
  char faId[40]; char gate[8];
  time_t schedOut, estOut, actOn, schedIn, estIn;
  uint8_t state;                                           // 0 no data yet, 1 scheduled, 2 airborne, 3 landed, 4 canceled
  bool fixOk, vrFake; float lat, lon, altFt, mph, trackDeg, vr; int vs;
  unsigned long nextStatus, nextPos;
};
const int TRK_MAX = 12;
Track trk[TRK_MAX];
int trkAct[TRK_MAX]; int trkActN = 0;                      // tracked flights inside their time window, earliest first

struct Cfg {
  float lat, lon, radius;
  int poll, aeroCap, cycle, brightness, moveX, moveY;
  int holdSec;                             // keep a plane on screen this many seconds after it leaves the area (0 = off)
  int minAlt, maxAlt, minMph, maxMph;       // altitude (ft) and speed (mph) limits, 0 = no limit
  int catMask;                             // bit per kind of aircraft to show: 0 large/heavy, 1 small jets/turboprops, 2 light, 3 helicopters, 4 high-performance/military, 5 other/unknown
  int units;                               // 0 = miles, feet, mph   1 = km, meters, km/h
  bool showVr;                             // show climb/descent rate instead of speed while climbing or descending
  bool wxOn;                               // weather beside the clock screensaver (still needs the Open-Meteo terms accepted: terms bit 8)
  int tile;       // 6 panels: 0 snake (bottom row upside down), 1 both rows left to right (S3 builds only)
  int infoSrc;    // information board: which sources run (1 sports, 2 stocks, 4 airport weather)
  int signMode;   // 0 planes overhead (with optional screens on timers), 1 information board only, 2 board with planes interrupting, 3 tracked flights only
  int fltMode;    // which flights: 0 all, 1 to or from up to 5 airports, 2 registered in up to 5 countries, 3 emergency aircraft only
  int focusKind;  // 0 a mix of everything, 1 only these aircraft types, 2 only these airlines
  String fltAp, fltCt, focusList;
  bool emgAlert;  // emergency aircraft always show, in the alert layout
  bool trkAlso;   // tracked flights also show in the other sign modes
  int avEvery, avModes; String avIds;   // aviation weather screens: timer (minutes, 0 = off), which screens (1 METAR, 2 TAF, 4 runways, 8 sun), airports "KMCI;KOJC"
  int spEvery, stEvery, spLive, spDwell; bool spOver; String spTeams, stSyms, stKey;   // sports and stock screens: timers (minutes, 0 = off), live-game mode (0 off, 1 every 5 min, 2 screensaver only), seconds per screen, show over planes, teams "league:ABBR;...", symbols, Twelve Data key
  bool showCity, showProg, cityPlain;                 // city names under the airport codes (off by default); dotted journey line that turns green with progress (on by default)
  String trkList;                          // tracked flights: "IDENT|YYYY-MM-DD|HH:MM|FROM|TO;..."
  int trkWinH, trkLiveMin;                 // show a tracked flight this many hours before departure (0 = same day); live position every N minutes
  String inc, exc;                         // include / exclude lists (see /filters). Exclude wins; an empty include list means everything
  String fence;                            // drawn search area: "lat,lon;lat,lon;..." (3-20 corners). Empty = use the radius circle
  String alias;                            // your airline rules, one per line: OPERATOR,SHOW-AS CODE,NAME,LABEL
  bool hideComm, hideMil, hidePriv;        // hide airline (passenger/cargo) / military / private flights
  bool fnSpace;                            // "DL 2170" instead of "DL2170"
  bool nightOn; int nightStart, nightEnd, nightBri;   // overnight dimming: minutes after midnight, brightness (0 = display off)
  int timeFont;                            // clock time font, same list as cityFont
  int cityFont;                            // 0 blocky, 1 sans bold (grows to fit), 2 sans, 3 sans bold small, 4 mono bold, 5 serif bold, 6 sans regular small
  uint32_t colCity, colIcon;               // city pair and airplane icon colors
  int hopSec, hopPx;                       // idle clock: jump every hopSec seconds by hopPx pixels (0 = glide smoothly)
  uint32_t colTime, colDate, colScan;      // idle clock colors as 0xRRGGBB
  bool colonBlink, apStack, apOwn;         // blinking colon, AM/PM stacked (A over M), AM/PM in its own color
  uint32_t colAp;                          // AM/PM color
  int timeGrad;                            // clock time color effect: 0 solid, 1 fade left to right, 2 fade top to bottom, 3 rainbow
  uint32_t colTimeEnd;                     // end color of the fade
  int clkRot;                              // clock time color: 0 fixed, 1 changes every hour (rainbow order), 2 changes every hour (random)
  bool showGround, logOnPanel, showRadar, needRoute;
  String osId, osSecret, aeroKey, ssid, pass;
  int panels;                              // 2 or 3 panels
  int shield;                              // SeenGreat adapter version: 1 = V1.x pins, 2 = V2.x pins
  bool hwDone;                             // the wizard has confirmed the display hardware
  int border; uint32_t colBorder;          // frame around the sign: width 0..3 px (0 = off) and color
  int depth;                               // panel color depth in bits (4 to 8); 6 is the safe default, 8 is smoothest but needs more memory
  int l4Mode;                              // bottom line: 0 normal, 1 compact (altitude 9.4k, Mach, climb or descent rate)
  int l3Mode;                              // line 3: 0 type + distance + direction (default), 1 type + registration + distance (no direction)
  int cntPos, alMode; bool alCode, alScroll, aeroPriv;   // counter: 0 upper right, 1 under logo; airline line: 0 auto, 1 name+number, 2 number only; keep 2-letter code; scroll long lines
  bool idleFly;                            // show "Flyovers today" on the clock screensaver
  bool clk24, idleIp, idleRand; int dateFmt, idleMask, idleCycle;   // clock 24 h; show IP; random order; date style; screensavers (1 clock, 2 blank, 4 logo); seconds each
  String tz, tzName; bool obDone;                  // time zone (POSIX string) and whether the setup wizard has been finished
  int terms; long termsAt;                 // bits: 1 OpenSky, 2 FlightAware, 4 map and address lookups, 8 weather, 16 sports, 32 stocks, 64 aviation weather, 128 adsbdb, 256 Bitcoin pool; when accepted
#ifdef FW_MINER
  uint32_t colMine; bool mOn, mPause, mClk; String mHost, mAddr; int mPort, mDuty, mCore, mFps; float mDiff;   // Bitcoin miner (ESP32-S3 builds only; off by default)
#endif
  String webPass;                          // login for the web pages, Arduino IDE upload and setup Wi-Fi
  int lsType, lsSda, lsScl, lsMin, lsMax, lsLo, lsHi;   // light sensor: 0 none, 1 VEML7700, 2 BH1750; I2C pins; dimmest and brightest panel level; lux for dimmest and brightest
  String ntp1, ntp2;                       // primary and backup NTP time server
};
Cfg cfg;

// ---------- drawn search area (geofence) ----------
const int FENCE_MAX = 20;
float fenceLat[FENCE_MAX], fenceLon[FENCE_MAX];
int fenceN = 0;                                            // 0 = no fence, use the radius circle
// types used in function signatures are declared first, so the Arduino prototype step can see them
String tzFieldsHtml();
String applyTzArgs();
struct FRule { uint8_t kind; bool wild; char pat[12]; };   // kind: 1 airline, 2 aircraft type, 3 airport (either end), 4 origin, 5 destination, 6 callsign / registration
struct Airline { const char *icao, *iata, *name, *box; };   // box: logo-box label, '|' = line break, max 8 chars/line
// small helpers: defined after every type above so the Arduino prototype step never meets a type it cannot see yet
static inline bool planeEmg(const Plane &p) { return p.sq == 7500 || p.sq == 7600 || p.sq == 7700; }
static inline bool signPlanes() { return cfg.signMode == 0 || cfg.signMode == 2; }     // the sign looks for flights overhead
static inline bool signTracks() { return cfg.signMode == 3 || cfg.trkAlso; }             // tracked flights can show

void parseFence(const String &s) {
  fenceN = 0; int i = 0, n = s.length();
  while (i < n && fenceN < FENCE_MAX) {
    int sc = s.indexOf(';', i); if (sc < 0) sc = n;
    int cm = s.indexOf(',', i);
    if (cm > i && cm < sc) { fenceLat[fenceN] = s.substring(i, cm).toFloat(); fenceLon[fenceN] = s.substring(cm + 1, sc).toFloat(); fenceN++; }
    i = sc + 1;
  }
  if (fenceN < 3) fenceN = 0;
}
bool insideFence(float lat, float lon) {                   // ray casting, x = longitude, y = latitude
  bool in = false;
  for (int i = 0, j = fenceN - 1; i < fenceN; j = i++) {
    if (((fenceLat[i] > lat) != (fenceLat[j] > lat)) &&
        (lon < (fenceLon[j] - fenceLon[i]) * (lat - fenceLat[i]) / (fenceLat[j] - fenceLat[i]) + fenceLon[i])) in = !in;
  }
  return in;
}

// ---------- include / exclude lists ----------
const int FR_MAX = 30;
FRule incR[FR_MAX], excR[FR_MAX];
int incN = 0, excN = 0, ruleIgnored = 0;
int parseRules(const String &txt, FRule *out) {            // one rule per line or comma-separated; returns how many were understood
  int n = 0, i = 0, L = txt.length();
  while (i <= L && n < FR_MAX) {
    int j = i; while (j < L && txt[j] != '\n' && txt[j] != ',' && txt[j] != ';') j++;
    String t = txt.substring(i, j); t.trim(); t.toUpperCase(); i = j + 1;
    if (t.length() == 0) continue;
    uint8_t kind = 0; int c = t.indexOf(':');
    if (c > 0) {
      String k = t.substring(0, c); t = t.substring(c + 1); t.trim();
      if (k == "AIR") kind = 1; else if (k == "TYPE") kind = 2; else if (k == "AP") kind = 3;
      else if (k == "FROM") kind = 4; else if (k == "TO") kind = 5; else if (k == "REG" || k == "CS") kind = 6;
    } else if (t.length() >= 2 && isdigit((unsigned char)t[1]) && t[0] == 'N') kind = 6;
    else if (t.length() >= 2 && t.length() <= 3) kind = 1;
    bool wild = t.endsWith("*"); if (wild) t.remove(t.length() - 1);
    if (kind >= 3 && kind <= 5 && t.length() == 4 && t[0] == 'K') t.remove(0, 1);   // KMCI -> MCI
    if (kind == 0 || t.length() == 0 || t.length() > 11) { ruleIgnored++; continue; }
    out[n].kind = kind; out[n].wild = wild; strlcpy(out[n].pat, t.c_str(), sizeof out[n].pat); n++;
  }
  return n;
}
FRule gapR[5], gfR[10]; int gapN = 0, gfN = 0; String ctL[5]; int ctN = 0;      // the guided filters: airports, aircraft types or airlines, countries
static String prefixList(const String &txt, const char *pfx, int maxn) {                // "MCI, OJC" -> "AP:MCI,AP:OJC" (at most maxn items)
  String o; int n = 0, i = 0, L = txt.length();
  while (i <= L && n < maxn) {
    int j = i; while (j < L && txt[j] != '\n' && txt[j] != ',' && txt[j] != ';' && txt[j] != ' ') j++;
    String t = txt.substring(i, j); t.trim(); i = j + 1; if (!t.length()) continue;
    if (n) o += ","; o += pfx; o += ":"; o += t; n++;
  }
  return o;
}
void parseGuided() {
  gapN = cfg.fltMode == 1 ? parseRules(prefixList(cfg.fltAp, "AP", 5), gapR) : 0;
  gfN = cfg.focusKind == 1 ? parseRules(prefixList(cfg.focusList, "TYPE", 10), gfR) : (cfg.focusKind == 2 ? parseRules(prefixList(cfg.focusList, "AIR", 10), gfR) : 0);
  ctN = 0;
  if (cfg.fltMode == 2) {
    int i = 0, L = cfg.fltCt.length();
    while (i <= L && ctN < 5) {
      int j = i; while (j < L && cfg.fltCt[j] != ',' && cfg.fltCt[j] != ';' && cfg.fltCt[j] != '\n') j++;
      String t = cfg.fltCt.substring(i, j); t.trim(); t.toUpperCase(); i = j + 1; if (t.length()) ctL[ctN++] = t;
    }
  }
}
void parseFilters() { ruleIgnored = 0; incN = parseRules(cfg.inc, incR); excN = parseRules(cfg.exc, excR); parseGuided(); }


const Airline *findAirline(const char *call, const char *iata);
bool serviceTracks();
void parseTracks();
String trkApplied;
static int panelsFromArg(int v) {                          // 2 or 3 panels everywhere; 4 and 6 only on the ESP32-S3 builds
#ifdef FW_BIGSIGNS
  if (v == 4 || v == 6) return v;
#endif
  return v == 2 ? 2 : 3;
}
static String panelOpts(int cur) {
  String o; auto op = [&](int v, const char *t) { o += String("<option value='") + v + "'" + (cur == v ? " selected" : "") + ">" + t + "</option>"; };
  op(3, "3 panels (192 x 64)"); op(2, "2 panels (128 x 64)");
#ifdef FW_BIGSIGNS
  op(4, "4 panels in a row (256 x 64)"); op(6, "6 panels, 3 across and 2 down (192 x 128)");
#endif
  return o;
}
static String tileSelectHtml() {
#ifdef FW_BIGSIGNS
  return String("<div id='row_tlo' style='display:") + (cfg.panels == 6 ? "block" : "none") + "'><label>6-panel wiring order<select name='tlo'><option value='0'" + (cfg.tile == 0 ? " selected" : "") + ">Snake: the bottom row runs right to left and is upside down (usual)</option><option value='1'" + (cfg.tile == 1 ? " selected" : "") + ">Both rows run left to right, same way up</option></select></label><p><small>A wrong order shows the picture scrambled. The panel test shows the chain as wired.</small></p></div>";
#else
  return "";
#endif
}
#ifdef FW_BIGSIGNS
// ---- big signs (ESP32-S3 builds only): 4 panels in a row (256 x 64) or 6 panels, 3 across and 2 down (192 x 128). ----
// FWView is the drawing surface the screens draw on. It forwards pixels to the real panel driver and keeps a window (viewport):
//  - normal screens (planes, clock, log, setup) draw in a 192 x 64 window centered on the sign
//  - the information screens use two windows at once: side by side on 4 panels, stacked on 6 panels
//  - the 6-panel chain order is a setting: snake (bottom row upside down, the usual) or both rows left to right
class FWView : public Adafruit_GFX {
 public:
  FWView(MatrixPanel_I2S_DMA *h, int fw, int fh) : Adafruit_GFX(fw < 192 ? fw : 192, 64), hw(h), FW(fw), FH(fh), sub(false) { viewLegacy(); }
  uint16_t color565(uint8_t r, uint8_t g, uint8_t b) { return hw->color565(r, g, b); }   // (l) C() calls this on the S3 big-sign build
  bool big() const { return FW > 192 || FH > 64; }
  bool tall() const { return FH > 64; }
  void viewTL() { vw = FW < 192 ? FW : 192; vh = 64; vx = 0; vy = 0; _width = vw; _height = vh; }          // top-left 192 x 64 (the plane screen)
  void setRect(int x, int y, int w, int h) { vx = x; vy = y; vw = w; vh = h; _width = vw; _height = vh; }
  void viewLegacy() { vw = FW < 192 ? FW : 192; vh = 64; vx = (FW - vw) / 2; vy = (FH - vh) / 2; _width = vw; _height = vh; }
  void viewFull() { vx = 0; vy = 0; vw = FW; vh = FH; _width = vw; _height = vh; }
  void subBegin() { sub = true; }
  void subEnd() { sub = false; viewLegacy(); }
  void setPart(int p) {                                      // window for the first (0) or second (1) screen of a pair, cleared
    if (FH > 64) { vw = FW; vh = 64; vx = 0; vy = p ? 64 : 0; }          // stacked
    else { vw = FW / 2; vh = 64; vx = p ? vw : 0; vy = 0; }               // side by side
    _width = vw; _height = vh; fillRect(0, 0, vw, vh, 0);
  }
  void drawPixel(int16_t x, int16_t y, uint16_t c) override { if (x < 0 || y < 0 || x >= vw || y >= vh) return; plot(vx + x, vy + y, c); }
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t c) override {
    int x0 = x < 0 ? 0 : x, y0 = y < 0 ? 0 : y, x1 = x + w > vw ? vw : x + w, y1 = y + h > vh ? vh : y + h;
    for (int yy = y0; yy < y1; yy++) for (int xx = x0; xx < x1; xx++) plot(vx + xx, vy + yy, c);
  }
  void clearScreen() { if (sub) fillRect(0, 0, vw, vh, 0); else hw->clearScreen(); }   // outside a pair: the whole sign
  void setBrightness8(uint8_t b) { hw->setBrightness8(b); }
 private:
  MatrixPanel_I2S_DMA *hw; int FW, FH, vx, vy, vw, vh; bool sub;
  void plot(int X, int Y, uint16_t c) {                       // sign position -> position along the chain of panels
    if (FH > 64) {
      int pc = X / 64, pr = Y / 64, lx = X % 64, ly = Y % 64;
      if (cfg.tile == 0) { int idx = pr ? 3 + (2 - pc) : pc; hw->drawPixel(idx * 64 + (pr ? 63 - lx : lx), pr ? 63 - ly : ly, c); }   // snake: the bottom row is upside down
      else { int idx = pr * 3 + pc; hw->drawPixel(idx * 64 + lx, ly, c); }                                                        // both rows left to right
    } else hw->drawPixel(X, Y, c);
  }
};
FWView *dma = nullptr;
MatrixPanel_I2S_DMA *hw75 = nullptr;                         // the real panel driver
#else
MatrixPanel_I2S_DMA *dma = nullptr;
#endif
WebServer server(80);
bool servicesStarted = false;
bool uploadAuthFailed = false;
static const char *uploadBad = NULL; static bool uploadStarted = false;   // web update: reason the file was refused, and whether writing has begun
static const char *fwCheck(const uint8_t *b, size_t n);
#ifdef CONFIG_IDF_TARGET_ESP32S3
#define FW_ID_TAG "FWID:FlyoverWall:S3"
#else
#define FW_ID_TAG "FWID:FlyoverWall:ESP32"
#endif
static const char fwIdTag[] __attribute__((used)) = FW_ID_TAG;                 // marker inside every FlyoverWall build; the web updater looks for it in the uploaded file
static bool uploadTagFound = false; static uint8_t uploadCarry[24]; static size_t uploadCarryN = 0;   // marker search state (the marker can straddle two chunks)
unsigned long lastDraw = 0;


// ---------- settings saved in flash ----------
void loadCfg() {
  Preferences p; p.begin("fw", true);
  cfg.lat = p.getFloat("lat", DEF_HOME_LAT);   cfg.lon = p.getFloat("lon", DEF_HOME_LON);
  cfg.radius = p.getFloat("rad", DEF_RADIUS_MILES);
  cfg.poll = p.getInt("poll", DEF_POLL_SECONDS); cfg.aeroCap = p.getInt("cap", DEF_AEROAPI_DAILY_CAP);
  cfg.holdSec = p.getInt("hld", 0); if (cfg.holdSec < 0 || cfg.holdSec > 60) cfg.holdSec = 0; cfg.cycle = p.getInt("cyc", DEF_CYCLE_SECONDS); cfg.brightness = p.getInt("bri", DEF_BRIGHTNESS);
  cfg.moveX = p.getInt("mvx", DEF_IDLE_MOVE_X_MS); cfg.moveY = p.getInt("mvy", DEF_IDLE_MOVE_Y_MS);
  cfg.alias = p.getString("alias", DEF_ALIAS);
  cfg.ntp1 = p.getString("ntp1", DEF_NTP1); cfg.ntp2 = p.getString("ntp2", DEF_NTP2);
  cfg.lsType = p.getInt("lst", 0); cfg.lsSda = p.getInt("lsa", 13); cfg.lsScl = p.getInt("lsc", 14); cfg.lsMin = p.getInt("lsn", 10); cfg.lsMax = p.getInt("lsx", 100); cfg.lsLo = p.getInt("lsl", 5); cfg.lsHi = p.getInt("lsh", 300);
  cfg.fence = p.getString("fence", ""); parseFence(cfg.fence);
  cfg.minAlt = p.getInt("mina", 0); cfg.maxAlt = p.getInt("maxa", 0); cfg.minMph = p.getInt("minm", 0); cfg.maxMph = p.getInt("maxm", 0);
  cfg.catMask = p.getInt("cat", 63); cfg.units = p.getInt("unt", 0); cfg.showVr = p.getBool("svr", false);
  cfg.wxOn = p.getBool("wxo", true); cfg.showCity = p.getBool("scy", false); cfg.showProg = p.getBool("spg", true); cfg.cityPlain = p.getBool("cpl", false);
  cfg.spEvery = p.getInt("spe", 0); cfg.stEvery = p.getInt("ste", 0); cfg.spLive = p.getInt("spl", 0); cfg.spDwell = p.getInt("spd", 10); cfg.spOver = p.getBool("spo", true);
  cfg.spTeams = p.getString("spt", ""); cfg.stSyms = p.getString("sts", "SPY;QQQ;DIA"); cfg.stKey = p.getString("stk", "");
  cfg.infoSrc = p.getInt("isr", 7) & 7; cfg.signMode = p.getInt("smd", 0); if (cfg.signMode < 0 || cfg.signMode > 3) cfg.signMode = 0;
  cfg.fltMode = p.getInt("fm", 0); if (cfg.fltMode < 0 || cfg.fltMode > 3) cfg.fltMode = 0; cfg.focusKind = p.getInt("ffk", 0); if (cfg.focusKind < 0 || cfg.focusKind > 2) cfg.focusKind = 0;
  cfg.fltAp = p.getString("fap", ""); cfg.fltCt = p.getString("fct", ""); cfg.focusList = p.getString("ffl", ""); cfg.emgAlert = p.getBool("emg", true); cfg.trkAlso = p.getBool("tka", true); cfg.avEvery = p.getInt("ave", 0); cfg.avModes = p.getInt("avm", 15); cfg.avIds = p.getString("avi", ""); if (cfg.avModes < 0 || cfg.avModes > 15) cfg.avModes = 15;
  if (cfg.spDwell < 5 || cfg.spDwell > 30) cfg.spDwell = 10; if (cfg.spLive < 0 || cfg.spLive > 2) cfg.spLive = 0;
  cfg.trkList = p.getString("trkl", ""); cfg.trkWinH = p.getInt("trkw", 24); cfg.trkLiveMin = p.getInt("trkv", 10);
  cfg.inc = p.getString("finc", ""); cfg.exc = p.getString("fexc", ""); parseFilters();
  cfg.hideComm = p.getBool("hc", DEF_HIDE_COMM); cfg.hideMil = p.getBool("hm", DEF_HIDE_MIL); cfg.hidePriv = p.getBool("hp", DEF_HIDE_PRIV);
  cfg.fnSpace = p.getBool("fsp", DEF_FN_SPACE);
  cfg.nightOn = p.getBool("nen", DEF_NIGHT_ON); cfg.nightStart = p.getInt("nst", DEF_NIGHT_START); cfg.nightEnd = p.getInt("nnd", DEF_NIGHT_END); cfg.nightBri = p.getInt("nbr", DEF_NIGHT_BRI);
  cfg.timeFont = p.getInt("tfn", DEF_TIME_FONT); if (cfg.timeFont < 0 || cfg.timeFont > 5) cfg.timeFont = DEF_TIME_FONT;
  cfg.cityFont = p.getInt("cfn", DEF_CITY_FONT); cfg.colCity = p.getUInt("ccy", DEF_COL_CITY); cfg.colIcon = p.getUInt("cic", DEF_COL_ICON);
  cfg.hwDone = p.isKey("hwd") ? p.getBool("hwd", false) : (p.getString("osId", "").length() > 0);
  cfg.panels = panelsFromArg(p.getInt("pnl", DEF_PANELS)); cfg.tile = p.getInt("tlo", 0) == 1 ? 1 : 0;
  cfg.depth = p.getInt("cdp", defDepth(cfg.panels)); if (cfg.depth < 1 || cfg.depth > 8) cfg.depth = defDepth(cfg.panels);
  cfg.shield = p.isKey("shd") ? p.getInt("shd", DEF_SHIELD) : (p.getString("osId", "").length() ? 1 : DEF_SHIELD);   // boards set up before this choice existed keep V1.x
  if (cfg.shield != 2) cfg.shield = 1;
  cfg.clk24 = p.getBool("c24", false); cfg.dateFmt = p.getInt("dfm", 0); cfg.idleMask = p.getInt("imk", 1); if (cfg.idleMask < 1 || cfg.idleMask > 15) cfg.idleMask = 1;
  cfg.idleCycle = p.getInt("icy", 60); cfg.idleRand = p.getBool("irn", false); cfg.idleIp = p.getBool("iip", true); cfg.idleFly = p.getBool("ifl", true);
  cfg.cntPos = p.getInt("cnp", 0) == 1 ? 1 : 0; cfg.alMode = p.getInt("alm", 0); if (cfg.alMode < 0 || cfg.alMode > 2) cfg.alMode = 0;
  cfg.l3Mode = p.getInt("l3m", 0) == 1 ? 1 : 0; cfg.l4Mode = p.getInt("l4m", 0) == 1 ? 1 : 0; cfg.alCode = p.getBool("alc", true); cfg.alScroll = p.getBool("als", false); cfg.aeroPriv = p.getBool("apv", false);
#ifdef FW_MINER
  cfg.mOn = p.getBool("mon", false); cfg.mPause = p.getBool("mpz", true); cfg.mClk = p.getBool("mclk", true);
  cfg.mHost = p.getString("mhost", "public-pool.io"); cfg.mAddr = p.getString("maddr", "");
  cfg.mPort = p.getInt("mport", 3333); cfg.mDiff = p.getFloat("mdiff", 0.001f); cfg.mDuty = p.getInt("mduty", 30); cfg.mCore = p.getInt("mcore", 0) == 1 ? 1 : 0; cfg.mFps = p.getInt("mfps", 4); cfg.colMine = p.getUInt("mcl", 0x96C85A);
  if (cfg.mPort < 1 || cfg.mPort > 65535) cfg.mPort = 3333;
  if (cfg.mDuty < 10 || cfg.mDuty > 100) cfg.mDuty = 30;
  if (cfg.mFps < 1 || cfg.mFps > 4) cfg.mFps = 4;
  if (!(cfg.mDiff > 0.0001f)) cfg.mDiff = 0.001f;
#endif
  
  cfg.border = p.getInt("brw", 0); if (cfg.border < 0 || cfg.border > 3) cfg.border = 0; cfg.colBorder = p.getUInt("brc", 0x00A0FF);
  cfg.hopSec = p.getInt("hop", DEF_HOP_SECONDS); cfg.hopPx = p.getInt("hpx", DEF_HOP_PIXELS);
  cfg.colTime = p.getUInt("ctm", DEF_COL_TIME); cfg.colDate = p.getUInt("cdt", DEF_COL_DATE); cfg.colScan = p.getUInt("cst", DEF_COL_SCAN);
  cfg.clkRot = p.getInt("ckr", 0); if (cfg.clkRot < 0 || cfg.clkRot > 2) cfg.clkRot = 0;
  cfg.timeGrad = p.getInt("tgr", 2); if (cfg.timeGrad < 0 || cfg.timeGrad > 3) cfg.timeGrad = 0; cfg.colTimeEnd = p.getUInt("ctg", 0x00AAFF);
  cfg.colonBlink = p.getBool("cbl", false); cfg.apStack = p.getBool("aps", false); cfg.apOwn = p.getBool("apo", false); cfg.colAp = p.getUInt("apc", 0x80C0FF);
  cfg.showGround = p.getBool("gnd", DEF_SHOW_ON_GROUND);
  cfg.logOnPanel = p.getBool("logp", DEF_LOG_ON_PANEL);
  cfg.showRadar = p.getBool("rdr", DEF_IDLE_SHOW_RADAR);
  cfg.needRoute = p.getBool("route", DEF_NEED_ROUTE);
  cfg.osId = p.getString("osId", DEF_OPENSKY_CLIENT_ID);
  cfg.osSecret = p.getString("osSec", DEF_OPENSKY_CLIENT_SECRET);
  cfg.aeroKey = p.getString("aero", DEF_AEROAPI_KEY);
  cfg.tz = p.getString("tz", TIMEZONE); if (cfg.tz.length() == 0) cfg.tz = TIMEZONE;
  cfg.tzName = p.getString("tzn", "US/Central");
  if (cfg.tzName == "America/Chicago") cfg.tzName = "US/Central";           // older names for the US zones
  else if (cfg.tzName == "America/New_York") cfg.tzName = "US/Eastern"; else if (cfg.tzName == "America/Denver") cfg.tzName = "US/Mountain";
  else if (cfg.tzName == "America/Phoenix") cfg.tzName = "US/Arizona"; else if (cfg.tzName == "America/Los_Angeles") cfg.tzName = "US/Pacific";
  else if (cfg.tzName == "America/Anchorage") cfg.tzName = "US/Alaska"; else if (cfg.tzName == "Pacific/Honolulu") cfg.tzName = "US/Hawaii";
  cfg.obDone = p.isKey("obd") ? p.getBool("obd", false) : (cfg.osId.length() > 0);   // boards that were already set up count as done
  flipActive = !p.isKey("shd") && !cfg.obDone;              // a new board with no confirmed adapter version: try both until the owner answers
  if (flipActive) cfg.shield = p.getInt("fmap", DEF_SHIELD) == 1 ? 1 : 2;
  cfg.terms = p.getInt("tos", 0); cfg.termsAt = p.getLong("tosat", 0);
  cfg.webPass = p.getString("wpw", DEF_WEB_PASS);
  cfg.ssid = p.getString("ssid", DEF_WIFI_SSID);
  cfg.pass = p.getString("pass", DEF_WIFI_PASS);
  p.end();
  trkApplied = cfg.trkList; parseTracks();
}
void saveCfg() {
  remoteSnapDue = true;
  parseFence(cfg.fence); parseFilters();
  if (cfg.trkList != trkApplied) { trkApplied = cfg.trkList; parseTracks(); }
  Preferences p; p.begin("fw", false);
  p.putString("fence", cfg.fence); p.putInt("mina", cfg.minAlt); p.putInt("maxa", cfg.maxAlt); p.putInt("minm", cfg.minMph); p.putInt("maxm", cfg.maxMph);
  p.putInt("cat", cfg.catMask); p.putInt("unt", cfg.units); p.putBool("svr", cfg.showVr); p.putBool("wxo", cfg.wxOn); p.putBool("scy", cfg.showCity); p.putBool("spg", cfg.showProg); p.putBool("cpl", cfg.cityPlain);
  p.putString("trkl", cfg.trkList); p.putInt("trkw", cfg.trkWinH); p.putInt("trkv", cfg.trkLiveMin);
  p.putInt("spe", cfg.spEvery); p.putInt("ste", cfg.stEvery); p.putInt("spl", cfg.spLive); p.putInt("spd", cfg.spDwell); p.putBool("spo", cfg.spOver);
  p.putString("spt", cfg.spTeams); p.putString("sts", cfg.stSyms); p.putString("stk", cfg.stKey);
  p.putInt("isr", cfg.infoSrc); p.putInt("smd", cfg.signMode); p.putInt("fm", cfg.fltMode); p.putInt("ffk", cfg.focusKind); p.putString("fap", cfg.fltAp); p.putString("fct", cfg.fltCt); p.putString("ffl", cfg.focusList); p.putBool("emg", cfg.emgAlert); p.putBool("tka", cfg.trkAlso); p.putInt("ave", cfg.avEvery); p.putInt("avm", cfg.avModes); p.putString("avi", cfg.avIds);
  p.putString("finc", cfg.inc); p.putString("fexc", cfg.exc);
  p.putFloat("lat", cfg.lat); p.putFloat("lon", cfg.lon); p.putFloat("rad", cfg.radius);
  p.putInt("hld", cfg.holdSec); p.putInt("poll", cfg.poll); p.putInt("cap", cfg.aeroCap); p.putInt("cyc", cfg.cycle);
  p.putInt("bri", cfg.brightness); p.putInt("mvx", cfg.moveX); p.putInt("mvy", cfg.moveY);
  p.putString("alias", cfg.alias);
  p.putString("ntp1", cfg.ntp1); p.putString("ntp2", cfg.ntp2);
  p.putInt("lst", cfg.lsType); p.putInt("lsa", cfg.lsSda); p.putInt("lsc", cfg.lsScl); p.putInt("lsn", cfg.lsMin); p.putInt("lsx", cfg.lsMax); p.putInt("lsl", cfg.lsLo); p.putInt("lsh", cfg.lsHi);
  p.putBool("hc", cfg.hideComm); p.putBool("hm", cfg.hideMil); p.putBool("hp", cfg.hidePriv); p.putBool("fsp", cfg.fnSpace); p.putBool("nen", cfg.nightOn); p.putInt("nst", cfg.nightStart); p.putInt("nnd", cfg.nightEnd); p.putInt("nbr", cfg.nightBri);
  p.putInt("tfn", cfg.timeFont); p.putInt("cfn", cfg.cityFont); p.putUInt("ccy", cfg.colCity); p.putUInt("cic", cfg.colIcon);
  if (!flipActive) p.putInt("shd", cfg.shield);               // while flipping, the version on the sign is only a guess: do not save it
  p.putInt("pnl", cfg.panels); p.putInt("tlo", cfg.tile); p.putInt("cdp", cfg.depth); p.putBool("hwd", cfg.hwDone);
  p.putBool("apv", cfg.aeroPriv);
#ifdef FW_MINER
  p.putBool("mon", cfg.mOn); p.putBool("mpz", cfg.mPause); p.putBool("mclk", cfg.mClk); p.putString("mhost", cfg.mHost); p.putString("maddr", cfg.mAddr);
  p.putInt("mport", cfg.mPort); p.putFloat("mdiff", cfg.mDiff); p.putInt("mduty", cfg.mDuty); p.putInt("mcore", cfg.mCore); p.putInt("mfps", cfg.mFps); p.putUInt("mcl", cfg.colMine);
#endif
   p.putBool("c24", cfg.clk24); p.putInt("dfm", cfg.dateFmt); p.putInt("imk", cfg.idleMask); p.putInt("icy", cfg.idleCycle); p.putBool("irn", cfg.idleRand); p.putBool("iip", cfg.idleIp); p.putBool("ifl", cfg.idleFly); p.putInt("cnp", cfg.cntPos); p.putInt("l3m", cfg.l3Mode); p.putInt("l4m", cfg.l4Mode); p.putInt("alm", cfg.alMode); p.putBool("alc", cfg.alCode); p.putBool("als", cfg.alScroll); p.putInt("brw", cfg.border); p.putUInt("brc", cfg.colBorder);
  p.putInt("hop", cfg.hopSec); p.putInt("hpx", cfg.hopPx); p.putUInt("ctm", cfg.colTime); p.putUInt("cdt", cfg.colDate); p.putUInt("cst", cfg.colScan); p.putInt("ckr", cfg.clkRot); p.putInt("tgr", cfg.timeGrad); p.putUInt("ctg", cfg.colTimeEnd); p.putBool("cbl", cfg.colonBlink); p.putBool("aps", cfg.apStack); p.putBool("apo", cfg.apOwn); p.putUInt("apc", cfg.colAp);
  p.putBool("gnd", cfg.showGround); p.putBool("logp", cfg.logOnPanel); p.putBool("rdr", cfg.showRadar); p.putBool("route", cfg.needRoute);
  p.putString("osId", cfg.osId); p.putString("osSec", cfg.osSecret); p.putString("aero", cfg.aeroKey);
  p.putString("tz", cfg.tz); p.putString("tzn", cfg.tzName); p.putBool("obd", cfg.obDone);
  p.putInt("tos", cfg.terms); p.putLong("tosat", cfg.termsAt);
  p.putString("wpw", cfg.webPass);
  p.putString("ssid", cfg.ssid); p.putString("pass", cfg.pass);
  p.end();
}

// ---------- log: ring buffer shown on the panels and at /log ----------
#define LOG_LINES 40
char logBuf[LOG_LINES][110];
int logHead = 0, logCount = 0;
static portMUX_TYPE dbgMux = portMUX_INITIALIZER_UNLOCKED;   // dbg() is called from the display loop and the lookup task
void dbg(const char *fmt, ...) {
  char tmp[240];
  va_list ap; va_start(ap, fmt); vsnprintf(tmp, sizeof tmp, fmt, ap); va_end(ap);
  Serial.print(tmp);
  char *p = tmp;
  while (*p) {
    char *nl = strchr(p, '\n');
    size_t n = nl ? (size_t)(nl - p) : strlen(p);
    if (n > 109) n = 109;
    if (n > 0) {
      portENTER_CRITICAL(&dbgMux);
      memcpy(logBuf[logHead], p, n); logBuf[logHead][n] = 0;
      logHead = (logHead + 1) % LOG_LINES;
      if (logCount < LOG_LINES) logCount++;
      portEXIT_CRITICAL(&dbgMux);
    }
    if (!nl) break;
    p = nl + 1;
  }
}
const char *logLine(int i) {                  // i = 0 is the newest line
  return logBuf[(logHead - 1 - i + 2 * LOG_LINES) % LOG_LINES];
}

// ---------- lookups let go of the lock while they wait on the network (defined here, after the types, because the Arduino IDE puts prototypes above the first function) ----------
static void netIoBegin(HTTPClient &h, const char *ph) { netPhase = ph; netPhaseAt = millis() | 1; portENTER_CRITICAL(&netClMux); netCl = h.getStreamPtr(); portEXIT_CRITICAL(&netClMux); netIo = 1; }
static void netIoEnd() { netIo = 0; portENTER_CRITICAL(&netClMux); netCl = nullptr; portEXIT_CRITICAL(&netClMux); }
static int hGET(HTTPClient &h) { int c; netIoBegin(h, "waiting for the server answer (connect, secure handshake, headers)"); { NetFree nf; c = h.GET(); netIoEnd(); netPhase = "waiting for the display lock"; } netPhase = ""; return c; }
static int hPOST(HTTPClient &h, const String &b) { NetFree nf; return h.POST(b); }
static String hStr(HTTPClient &h) { String r; netIoBegin(h, "reading the answer body"); { NetFree nf; r = h.getString(); netIoEnd(); netPhase = "waiting for the display lock"; } netPhase = ""; return r; }
static void netDelay(uint32_t ms) { NetFree nf; delay(ms); }
// ---------- diagnostic log kept in RTC memory: survives a restart, not a power cut ----------
#define PLOG_SZ 4608
RTC_NOINIT_ATTR static char rtcLog[PLOG_SZ];
RTC_NOINIT_ATTR static uint32_t rtcLogLen;
RTC_NOINIT_ATTR static uint32_t rtcLogMagic;
static portMUX_TYPE logMux = portMUX_INITIALIZER_UNLOCKED;
static const char *resetName(esp_reset_reason_t r) {
  switch (r) {
    case ESP_RST_POWERON: return "power on";
    case ESP_RST_SW: return "restart from the sign (software)";
    case ESP_RST_PANIC: return "crash (panic)";
    case ESP_RST_INT_WDT: return "interrupt watchdog (the chip was stuck)";
    case ESP_RST_TASK_WDT: return "watchdog (the sign was stuck)";
    case ESP_RST_WDT: return "other watchdog";
    case ESP_RST_BROWNOUT: return "brownout (the power supply sagged)";
    case ESP_RST_DEEPSLEEP: return "deep sleep";
    case ESP_RST_EXT: return "reset button";
    default: return "unknown";
  }
}
static void logAdd(const char *fmt, ...) {
  char line[176]; int n;
  time_t t = time(nullptr);
  if (t > 1700000000) { struct tm tmv; localtime_r(&t, &tmv); n = snprintf(line, sizeof line, "%02d:%02d:%02d ", tmv.tm_hour, tmv.tm_min, tmv.tm_sec); }
  else n = snprintf(line, sizeof line, "+%lus ", (unsigned long)(millis() / 1000));
  va_list ap; va_start(ap, fmt); vsnprintf(line + n, sizeof line - n - 2, fmt, ap); va_end(ap);
  size_t l = strlen(line); line[l++] = '\n'; line[l] = 0;
  Serial.print(line);
  portENTER_CRITICAL(&logMux);
  if (rtcLogMagic != 0x46570A01u || rtcLogLen > PLOG_SZ) { rtcLogMagic = 0x46570A01u; rtcLogLen = 0; }
  if (rtcLogLen + l > PLOG_SZ) {                     // full: drop the oldest half, at a line break
    size_t cut = PLOG_SZ / 2; while (cut < rtcLogLen && rtcLog[cut - 1] != '\n') cut++;
    memmove(rtcLog, rtcLog + cut, rtcLogLen - cut); rtcLogLen -= cut;
  }
  memcpy(rtcLog + rtcLogLen, line, l); rtcLogLen += l;
  portEXIT_CRITICAL(&logMux);
}
static String logText() {
  String o; portENTER_CRITICAL(&logMux);
  if (rtcLogMagic == 0x46570A01u && rtcLogLen <= PLOG_SZ) { o.reserve(rtcLogLen + 1); for (uint32_t i = 0; i < rtcLogLen; i++) o += rtcLog[i]; }
  portEXIT_CRITICAL(&logMux);
  return o;
}
static String prevTail;                                   // what the log said just before the last restart (kept in flash)
static void logSaveTail() {                               // call just before a deliberate restart
  String t = logText(); if (t.length() > 900) { t = t.substring(t.length() - 900); int nl = t.indexOf('\n'); if (nl >= 0) t = t.substring(nl + 1); }
  Preferences p; if (p.begin("fwlog", false)) { p.putString("tail", t); p.end(); }
}
static void logBoot() {
  esp_reset_reason_t r = esp_reset_reason();
  if (r == ESP_RST_POWERON) { rtcLogMagic = 0x46570A01u; rtcLogLen = 0; }    // after a power cut the old memory is garbage
  { Preferences p; if (p.begin("fwlog", false)) { prevTail = p.getString("tail", ""); if (prevTail.length()) p.remove("tail"); p.end(); } }
  logAdd("---- start, build " FW_VERSION ", last restart: %s, free %u K", resetName(r), (unsigned)(ESP.getFreeHeap() / 1024));
}
static void wdtFeed() { esp_task_wdt_reset(); }
static void wdtStart() {
  esp_task_wdt_config_t wc = {};
  wc.timeout_ms = 60000; wc.idle_core_mask = 0;
#if CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU0
  wc.idle_core_mask |= 1;
#endif
#if CONFIG_ESP_TASK_WDT_CHECK_IDLE_TASK_CPU1
  wc.idle_core_mask |= 2;
#endif
  wc.trigger_panic = true;
  if (esp_task_wdt_reconfigure(&wc) != ESP_OK) esp_task_wdt_init(&wc);
  esp_task_wdt_add(NULL);                            // the main loop must report in at least once a minute
}
static void netAbortCheck() {                              // main loop: close a request that has waited too long, so the lookup fails cleanly and retries
  static uint32_t doneFor = 0;
  uint32_t at = netPhaseAt;
  if (!netIo || !at || doneFor == at || millis() - at < 40000UL) return;
  doneFor = at; int fd = -1;
  portENTER_CRITICAL(&netClMux); NetworkClient *c = netCl; if (c) fd = c->fd(); portEXIT_CRITICAL(&netClMux);
  if (fd >= 0 && netIo && netPhaseAt == at) lwip_shutdown(fd, SHUT_RDWR);
  logAdd("closed a request in \"%s\" after %lus (%s)%s", netWhat, (unsigned long)((millis() - at) / 1000UL), netPhase, fd >= 0 ? ": the lookup will retry" : ": no connection to close yet");
}
// one line a minute: the record that shows when memory runs low, the loop stops or the lookup task sticks
static void logHeartbeat() {
  static uint32_t at = 0, loops = 0; static int lowCount = 0; loops++;
  if (millis() - at < 60000UL && at) return; at = millis();
  uint32_t mx = ESP.getMaxAllocHeap();
  uint32_t nb = netBeat, nowMs = millis(); int32_t nd = (int32_t)(nowMs - nb);   // the lookup task can check in a moment after this clock read: a tiny negative difference must count as zero
  uint32_t na = (nb && nd > 0) ? (uint32_t)nd / 1000UL : 0;
  logAdd("ok up %lum free %uK low %uK block %uK wifi %s rssi %d loops %lu net %lus nstack %u lstack %u", (unsigned long)(millis() / 60000UL), (unsigned)(ESP.getFreeHeap() / 1024), (unsigned)(ESP.getMinFreeHeap() / 1024), (unsigned)(mx / 1024),
         WiFi.status() == WL_CONNECTED ? "up" : "DOWN", WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0, (unsigned long)loops, (unsigned long)na, netTaskH ? (unsigned)uxTaskGetStackHighWaterMark(netTaskH) : 0u, (unsigned)uxTaskGetStackHighWaterMark(NULL));
  loops = 0;
  if (na > 30) logAdd("lookup task has been in \"%s\" for %lus%s%s", netWhat, (unsigned long)na, *netPhase ? ", " : "", netPhase);
  if (na > 180) { logAdd("lookup task stuck in \"%s\" for %lus%s%s (free %uK, biggest block %uK): restarting", netWhat, (unsigned long)na, *netPhase ? ", " : "", netPhase, (unsigned)(ESP.getFreeHeap() / 1024), (unsigned)(mx / 1024)); logSaveTail(); delay(200); ESP.restart(); }
  if (mx < 16000) { if (++lowCount >= 3) { logAdd("memory stayed very low for 3 minutes: restarting to recover"); logSaveTail(); delay(200); ESP.restart(); } } else lowCount = 0;
}


// ---------- Airlines seen without a logo ----------
const int MISS_MAX = 40;
struct MissLogo { char code[6]; char name[25]; uint8_t ign; uint32_t cnt, last; };   // 40 bytes; ign = the owner chose to ignore it
MissLogo missL[MISS_MAX]; int missN = 0;
bool missDirty = false; unsigned long missSavedAt = 0;
#define MISS_SAVE_MS 600000UL
char missRecent[16][10]; int missRecentI = 0;              // flights already counted, so one plane cycling on the display counts once
void missSave() {
  Preferences p; p.begin("mis", false);
  p.putInt("n", missN);
  if (missN) p.putBytes("l", missL, sizeof(MissLogo) * missN); else p.remove("l");
  p.end(); missDirty = false; missSavedAt = millis();
}
void missLoad() {
  Preferences p; p.begin("mis", false);
  int n = p.getInt("n", 0);
  if (n > 0 && n <= MISS_MAX && p.getBytesLength("l") == sizeof(MissLogo) * n) { p.getBytes("l", missL, sizeof(MissLogo) * n); missN = n; }
  p.end();
}
void missNote(const char *code, const char *name, const char *call) {   // an airline was drawn without a logo
  if (!code || !code[0] || strlen(code) > 5) return;
  for (const char *q = code; *q; q++) if (!isalnum((unsigned char)*q)) return;
  time_t now = time(nullptr); uint32_t t = now > 1700000000 ? (uint32_t)now : 0;
  bool again = false;
  if (call && call[0]) {
    for (int i = 0; i < 16; i++) if (strncmp(missRecent[i], call, 9) == 0) { again = true; break; }
    if (!again) { strlcpy(missRecent[missRecentI], call, sizeof missRecent[0]); missRecentI = (missRecentI + 1) & 15; }
  }
  for (int i = 0; i < missN; i++) if (strcmp(missL[i].code, code) == 0) {
    if (again) return;
    missL[i].cnt++; missL[i].last = t;
    if (!missL[i].name[0] && name && name[0]) strlcpy(missL[i].name, name, sizeof missL[i].name);
    missDirty = true; return;
  }
  int k = missN;
  if (missN < MISS_MAX) missN++;
  else { k = 0; for (int i = 1; i < MISS_MAX; i++) if (missL[i].cnt < missL[k].cnt || (missL[i].cnt == missL[k].cnt && missL[i].last < missL[k].last)) k = i; }   // full: replace the least-seen
  memset(&missL[k], 0, sizeof missL[k]);
  strlcpy(missL[k].code, code, sizeof missL[k].code); if (name) strlcpy(missL[k].name, name, sizeof missL[k].name);
  missL[k].cnt = 1; missL[k].last = t; missDirty = true;
  dbg("No logo for %s (%s): added to the missing-logo list\n", code, name ? name : "");
}
void missDrop(const char *code) {                          // a logo was saved for it, or the owner removed it
  for (int i = 0; i < missN; i++) if (strcmp(missL[i].code, code) == 0) {
    for (int j = i + 1; j < missN; j++) missL[j - 1] = missL[j];
    missN--; missDirty = true; return;
  }
}
// ---------- end of airlines seen without a logo ----------

// ---------- Ambient light sensor (optional) ----------
struct LsRange { uint16_t gain; uint16_t it; float gf; int ms; };   // VEML7700 gain bits, integration-time bits, gain factor, milliseconds
const LsRange LSR[6] = {
  {1, 3, 2.0f, 800}, {1, 0, 2.0f, 100}, {0, 0, 1.0f, 100}, {3, 0, 0.25f, 100}, {2, 0, 0.125f, 100}, {2, 12, 0.125f, 25} };   // dim room first, then up to full sun
bool lsOn = false, lsWireUp = false;                       // a sensor answered and is set up; the I2C bus is started
uint8_t lsAddr = 0; int lsRange = 2;
float lsLux = -1, lsSmooth = -1; int lsBri = 0;            // last reading in lux, smoothed target, panel level it maps to
unsigned long lsReadAt = 0, lsCfgAt = 0, lsLastOk = 0; int lsFails = 0;
String lsStatus = "";
bool lsPinOk(int g) {                                      // free, output-capable pin, not used by the display on this shield
  if (g < 0 || g > 48 || g == 19 || g == 20 || (g >= 26 && g <= 37) || g == 0 || g == 3 || g == 43 || g == 44 || g == 45 || g == 46) return false;   // S3: USB, flash/PSRAM, strapping and serial pins
  const PinSet &pn = cfg.shield == 2 ? PINS_V2 : PINS_V1;
  const uint8_t u[14] = {pn.r1, pn.g1, pn.b1, pn.r2, pn.g2, pn.b2, pn.a, pn.b, pn.c, pn.d, pn.e, pn.clk, pn.lat, pn.oe};
  for (int i = 0; i < 14; i++) if (u[i] == g) return false;
  return true;
}
bool lsW16(uint8_t reg, uint16_t v) { Wire.beginTransmission(lsAddr); Wire.write(reg); Wire.write((uint8_t)(v & 255)); Wire.write((uint8_t)(v >> 8)); return Wire.endTransmission() == 0; }
bool lsR16(uint8_t reg, uint16_t &v) {
  Wire.beginTransmission(lsAddr); Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)lsAddr, 2) != 2) return false;
  uint8_t lo = Wire.read(), hi = Wire.read(); v = (uint16_t)(lo | (hi << 8)); return true;
}
bool lsAck(uint8_t a) { Wire.beginTransmission(a); return Wire.endTransmission() == 0; }
void lsApplyRange() { const LsRange &r = LSR[lsRange]; lsW16(0x00, (uint16_t)((r.gain << 11) | (r.it << 6))); lsCfgAt = millis(); }
void lsInit() {
  lsOn = false; lsLux = -1; lsSmooth = -1; lsBri = 0; lsLastOk = 0; lsFails = 0; lsRange = 2; lsStatus = "";
  if (lsWireUp) { Wire.end(); lsWireUp = false; }
  if (cfg.lsType == 0) return;
  if (cfg.lsSda == cfg.lsScl || !lsPinOk(cfg.lsSda) || !lsPinOk(cfg.lsScl)) { lsStatus = "These pins cannot be used: the display uses them, or they cannot do I2C. Try 13 and 14."; return; }
  Wire.begin(cfg.lsSda, cfg.lsScl, 100000); lsWireUp = true; Wire.setTimeOut(50);
  if (cfg.lsType == 1) {
    lsAddr = 0x10;
    if (!lsAck(lsAddr)) { lsStatus = "No VEML7700 answered. Check the four wires (3V3, GND, SDA, SCL) and the pins."; return; }
    lsW16(0x03, 0); lsApplyRange(); lsOn = true;
  } else {
    lsAddr = lsAck(0x23) ? 0x23 : (lsAck(0x5C) ? 0x5C : 0);
    if (!lsAddr) { lsStatus = "No BH1750 answered. Check the four wires (3V3, GND, SDA, SCL) and the pins."; return; }
    Wire.beginTransmission(lsAddr); Wire.write(0x01); Wire.endTransmission();
    Wire.beginTransmission(lsAddr); Wire.write(0x10); Wire.endTransmission(); lsOn = true;   // continuous high-resolution mode
  }
  dbg("Light sensor %s found at 0x%02X on SDA %d, SCL %d\n", cfg.lsType == 1 ? "VEML7700" : "BH1750", lsAddr, cfg.lsSda, cfg.lsScl);
}
bool lsTick() {                                            // true when the panel level it wants has changed
  if (!lsOn) return false;
  unsigned long n = millis();
  if (n - lsReadAt < 500) return false;
  lsReadAt = n;
  float lux = -1;
  if (cfg.lsType == 1) {
    const LsRange &r = LSR[lsRange];
    if (n - lsCfgAt < (unsigned long)(r.ms * 2 + 60)) return false;   // let the new setting finish a measurement
    uint16_t raw;
    if (!lsR16(0x04, raw)) { if (++lsFails > 10) lsStatus = "The VEML7700 stopped answering."; return false; }
    if (raw > 60000 && lsRange < 5) { lsRange++; lsApplyRange(); return false; }   // too bright for this range
    if (raw < 100 && lsRange > 0) { lsRange--; lsApplyRange(); return false; }     // too dark: look closer
    lux = raw * (0.0036f * (800.0f / r.ms) * (2.0f / r.gf));
    if (lux > 1000) lux = ((((6.0135e-13f * lux) - 9.3924e-9f) * lux + 8.1488e-5f) * lux + 1.0023f) * lux;   // Vishay's correction for bright light
  } else {
    Wire.beginTransmission(lsAddr); Wire.endTransmission();
    if (Wire.requestFrom((int)lsAddr, 2) != 2) { if (++lsFails > 10) lsStatus = "The BH1750 stopped answering."; return false; }
    uint8_t hi = Wire.read(), lo = Wire.read(); lux = ((hi << 8) | lo) / 1.2f;
  }
  lsFails = 0; lsStatus = ""; lsLux = lux; lsLastOk = n ? n : 1;
  float lo = cfg.lsLo < 1 ? 1.0f : (float)cfg.lsLo, hi = cfg.lsHi <= lo ? lo + 1 : (float)cfg.lsHi;
  float L = lux < lo ? lo : lux;
  float t = log10f(L / lo) / log10f(hi / lo); if (t < 0) t = 0; if (t > 1) t = 1;          // eyes see light on a log scale
  float target = cfg.lsMin + t * (cfg.lsMax - cfg.lsMin);
  if (lsSmooth < 0) lsSmooth = target; else lsSmooth += (target - lsSmooth) * 0.25f;     // smooth: a passing cloud does not flicker the sign
  int b = (int)(lsSmooth + 0.5f); if (b < 1) b = 1; if (b > 255) b = 255;
  if (lsBri == 0 || abs(b - lsBri) >= 2 || (b != lsBri && (b == cfg.lsMin || b == cfg.lsMax))) { lsBri = b; return true; }
  return false;
}
String lsInfo() {                                          // one line for Settings and System
  if (cfg.lsType == 0) return "No light sensor selected. The fixed brightness above is used.";
  if (lsStatus.length() && !(lsOn && lsLastOk && millis() - lsLastOk < 15000UL)) return lsStatus;
  if (!lsOn) return "Sensor not set up yet.";
  if (!lsLastOk) return "Sensor found, waiting for the first reading.";
  char b[96]; snprintf(b, sizeof b, "Reading %.1f lux, panel level %d of 255.", lsLux, lsBri); return String(b);
}
// ---------- end of ambient light sensor ----------

// ---------- Time server (NTP) ----------
bool ntpValid(const String &s) {                           // a host name or IPv4 address: letters, digits, dots, dashes, at least one dot
  int n = s.length(); if (n < 3 || n > 60) return false;
  bool dot = false;
  for (int i = 0; i < n; i++) { char c = s[i]; if (c == '.') dot = true; else if (!(isalnum((unsigned char)c) || c == '-')) return false; }
  return dot && s[0] != '.' && s[n - 1] != '.';
}
void ntpApply() {                                          // start (or restart) time sync with the chosen servers and the time zone
  static char a[64], b[64];                                // the network stack keeps these pointers, so they must live forever
  strlcpy(a, ntpValid(cfg.ntp1) ? cfg.ntp1.c_str() : DEF_NTP1, sizeof a);
  strlcpy(b, ntpValid(cfg.ntp2) ? cfg.ntp2.c_str() : DEF_NTP2, sizeof b);
  configTzTime(cfg.tz.c_str(), a, b);
}
// ---------- end of time server ----------

// ---------- Wi-Fi data counter ----------
// What the board sends and receives for each online service. Page data is counted exactly.
// Request headers and the secure-connection handshake are estimates (the numbers below).
#define DATA_REQ_OVERHEAD   350      // bytes of request line and standard headers
#define DATA_RESP_OVERHEAD  300      // bytes of response headers
#define DATA_TLS_TX         700      // bytes sent to open one secure connection
#define DATA_TLS_RX        4500      // bytes received to open one secure connection (certificate chain)
#define DATA_SAVE_MS     900000UL    // keep the counters in flash at most every 15 minutes
enum { SVC_OPENSKY = 0, SVC_FLIGHTAWARE, SVC_OTHER, SVC_N };       // a new online service gets its own entry here
const char *const SVC_NAME[SVC_N] = {"OpenSky", "FlightAware", "Other (weather, sports, stocks, aviation)"};
struct DataCtr { uint64_t txD, rxD, txM, rxM, txT, rxT; uint32_t callsD, callsM, callsT, pad; };   // D = today, M = this month, T = since reset
DataCtr dctr[SVC_N];
int dataDay = 0, dataMon = 0;                              // yyyymmdd and yyyymm the counters belong to
long dataSince = 0;                                        // when the counters were last reset (epoch seconds)
bool dataDirty = false;
unsigned long dataSavedAt = 0;

void dataRoll() {                                          // start a new day and a new month when the date changes
  time_t n = time(nullptr);
  if (n < 1700000000) return;                              // clock not set yet
  struct tm t; localtime_r(&n, &t);
  int d = (t.tm_year + 1900) * 10000 + (t.tm_mon + 1) * 100 + t.tm_mday, m = d / 100;
  if (!dataSince) { dataSince = (long)n; dataDirty = true; }
  if (d != dataDay) {
    if (dataDay != 0) for (int i = 0; i < SVC_N; i++) { dctr[i].txD = 0; dctr[i].rxD = 0; dctr[i].callsD = 0; }
    dataDay = d; dataDirty = true;
  }
  if (m != dataMon) {
    if (dataMon != 0) for (int i = 0; i < SVC_N; i++) { dctr[i].txM = 0; dctr[i].rxM = 0; dctr[i].callsM = 0; }
    dataMon = m; dataDirty = true;
  }
}
void dataCount(int svc, bool gotReply, size_t reqBytes, size_t rxBody) {   // one request: gotReply = the server answered
  if (svc < 0 || svc >= SVC_N) return;
  dataRoll();
  DataCtr &c = dctr[svc];
  uint64_t tx = gotReply ? (uint64_t)(DATA_REQ_OVERHEAD + DATA_TLS_TX) + reqBytes : (uint64_t)(DATA_TLS_TX / 2);
  uint64_t rx = gotReply ? (uint64_t)(DATA_RESP_OVERHEAD + DATA_TLS_RX) + rxBody : 0;
  c.txD += tx; c.txM += tx; c.txT += tx;
  c.rxD += rx; c.rxM += rx; c.rxT += rx;
  if (gotReply) { c.callsD++; c.callsM++; c.callsT++; }
  dataDirty = true;
}
#define FLY_SAVE_MS 300000UL                       // save the flyover log at most every 5 minutes (and before any update)
extern bool flyDirty; extern uint32_t flySavedAt; void flySave(); void flyTick();
void dataSave() {
  Preferences p; p.begin("dat", false);
  p.putBytes("c", dctr, sizeof dctr); p.putInt("dk", dataDay); p.putInt("mk", dataMon); p.putLong("sn", dataSince);
  p.end(); dataDirty = false; dataSavedAt = millis();
  if (missDirty) missSave();
  if (flyDirty) flySave();
}
void dataLoad() {
  Preferences p; p.begin("dat", false);
  if (p.getBytesLength("c") == sizeof dctr) p.getBytes("c", dctr, sizeof dctr);
  dataDay = p.getInt("dk", 0); dataMon = p.getInt("mk", 0); dataSince = p.getLong("sn", 0);
  p.end();
}
void dataReset() { memset(dctr, 0, sizeof dctr); dataSince = 0; dataRoll(); dataDirty = true; dataSave(); }
void cpuTick();
void dataTick() { cpuTick(); if (dataDirty && millis() - dataSavedAt > DATA_SAVE_MS) dataSave(); if (missDirty && millis() - missSavedAt > MISS_SAVE_MS) missSave(); if (flyDirty && millis() - flySavedAt > FLY_SAVE_MS) flySave(); flyTick(); }
size_t httpRx(HTTPClient &h) { int s = h.getSize(); return s > 0 ? (size_t)s : 0; }   // body size an error answer announced (0 = unknown)
class CountStream : public Stream {                        // hands a stream on unchanged and counts the bytes read
 public:
  Stream &src; uint32_t n;
  CountStream(Stream &s) : src(s), n(0) {}
  int available() { return src.available(); }
  int read() { int c = src.read(); if (c >= 0) n++; return c; }
  int peek() { return src.peek(); }
  size_t readBytes(char *b, size_t len) { size_t r = src.readBytes(b, len); n += (uint32_t)r; return r; }
  size_t write(uint8_t) { return 0; }
  void flush() {}
};
String fmtBytes(uint64_t b) {
  char t[24]; double v = (double)b;
  if (b < 1024ULL) snprintf(t, sizeof t, "%u B", (unsigned)b);
  else if (b < 1048576ULL) snprintf(t, sizeof t, "%.1f KB", v / 1024.0);
  else if (b < 1073741824ULL) snprintf(t, sizeof t, "%.2f MB", v / 1048576.0);
  else snprintf(t, sizeof t, "%.2f GB", v / 1073741824.0);
  return String(t);
}
// ---------- end of Wi-Fi data counter ----------

uint16_t C(uint8_t r, uint8_t g, uint8_t b) {
  if (cfg.depth <= 1) { r = r >= 128 ? 255 : 0; g = g >= 128 ? 255 : 0; b = b >= 128 ? 255 : 0; }   // 1-bit color: each channel fully on or off
  return dma->color565(r, g, b);
}


// ================= FLIGHT DATA LAYER =================
#define MAX_PLANES 24
Plane planes[MAX_PLANES];
int planeCount = 0;           // planes inside the radius, sorted nearest first
int lastHttp = 0;
String lastStatus = "starting";

#define MAX_INFO 50
Info infoCache[MAX_INFO];
int infoNext = 0;

String osToken;
unsigned long osTokenExpiry = 0;
int osCreditsLeft = -1;
int osPolls = 0;                                          // OpenSky checks since boot
unsigned long osNextPoll = 0;
unsigned long aeroLastCall = 0;
unsigned long aeroDayStart = 0;
int aeroCallsToday = 0;
int adsbToday = 0;                                         // free adsbdb route lookups today (resets with the FlightAware counter)
// ---- processor use, worked out from the idle tasks: the busier a core is, the less often its idle task runs ----
static volatile uint32_t cpuIdle[2] = {0, 0};
static bool IRAM_ATTR cpuIdle0() { cpuIdle[0]++; return false; }
static bool IRAM_ATTR cpuIdle1() { cpuIdle[1]++; return false; }
uint8_t cpuPct[2] = {0, 0};
static uint32_t cpuRef[2] = {1, 1};                        // the most idle-task runs per second seen so far = a core with nothing to do
void cpuStart() { esp_register_freertos_idle_hook_for_cpu(cpuIdle0, 0); esp_register_freertos_idle_hook_for_cpu(cpuIdle1, 1); }
void cpuTick() {                                           // every 2 s
  static unsigned long last = 0; static uint32_t prev[2] = {0, 0};
  unsigned long now = millis();
  if (!last) { last = now; prev[0] = cpuIdle[0]; prev[1] = cpuIdle[1]; return; }
  if (now - last < 2000UL) return;
  uint32_t dt = now - last; last = now;
  for (int c = 0; c < 2; c++) {
    uint32_t cur = cpuIdle[c], d = cur - prev[c]; prev[c] = cur;
    uint32_t rate = (uint32_t)((uint64_t)d * 1000 / dt);
    if (rate > cpuRef[c]) cpuRef[c] = rate;
    cpuPct[c] = (uint8_t)(100 - (uint64_t)rate * 100 / cpuRef[c]);
  }
}

String urlEncode(const String &s) {
  String o; char b[4];
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (isalnum((unsigned char)c) || c == '-' || c == '_' || c == '.' || c == '~') o += c;
    else { snprintf(b, sizeof b, "%%%02X", (unsigned char)c); o += b; }
  }
  return o;
}

float distMiles(float lat1, float lon1, float lat2, float lon2) {
  const float R = 3958.8f, d2r = 0.0174533f;
  float dLat = (lat2 - lat1) * d2r, dLon = (lon2 - lon1) * d2r;
  float a = sinf(dLat / 2) * sinf(dLat / 2) +
            cosf(lat1 * d2r) * cosf(lat2 * d2r) * sinf(dLon / 2) * sinf(dLon / 2);
  return 2 * R * asinf(sqrtf(a));
}

void serviceWeb(unsigned long ms) {                        // wait, but keep the web pages and Wi-Fi updates answering
  if (netTaskH && xTaskGetCurrentTaskHandle() == netTaskH) { netDelay(ms); return; }   // the lookup task never runs the web server
  unsigned long t0 = millis();
  while (millis() - t0 < ms) { server.handleClient(); ArduinoOTA.handle(); delay(5); }
}
bool getOpenSkyToken() {
  WiFiClientSecure client; client.setInsecure(); client.setHandshakeTimeout(8);
  HTTPClient http; http.setConnectTimeout(5000);
  http.setTimeout(10000);
  if (!http.begin(client, OPENSKY_TOKEN_URL)) return false;
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");
  String body = String("grant_type=client_credentials&client_id=") + urlEncode(cfg.osId) +
                "&client_secret=" + urlEncode(cfg.osSecret);
  int code = hPOST(http, body);
  if (code < 0) {
    char em[100] = ""; client.lastError(em, sizeof em);
    dbg("Token connect FAILED %d (%s) TLS: %s\n", code, HTTPClient::errorToString(code).c_str(), em);
    dbg("  heap %u, biggest block %u, RSSI %d, DNS %s\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap(),
        WiFi.RSSI(), WiFi.dnsIP().toString().c_str());
    if (ESP.getMaxAllocHeap() < 50000) dbg("  Low memory: set Settings > Color depth to 3 (the default is 4)\n");
    { void *cp[8]; int cn = 0; char cl[100] = "  free blocks (KB):";   // the biggest free pieces of memory, taken one by one and given back
      for (; cn < 8; cn++) { size_t m = heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL); if (m < 2048) break; cp[cn] = heap_caps_malloc(m, MALLOC_CAP_INTERNAL); if (!cp[cn]) break; size_t l = strlen(cl); snprintf(cl + l, sizeof cl - l, " %u", (unsigned)(m / 1024)); }
      for (int i = 0; i < cn; i++) free(cp[i]);
      dbg("%s\n", cl); }
    dataCount(SVC_OPENSKY, false, 0, 0);
    http.end(); client.stop(); serviceWeb(2000);
    if (!http.begin(client, OPENSKY_TOKEN_URL)) return false;
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");
    code = hPOST(http, body);
    if (code < 0) { client.lastError(em, sizeof em); dbg("  token retry failed %d TLS: %s\n", code, em); }
  }
  lastHttp = code;
  { static uint8_t tlsMemFails = 0; static uint32_t tlsMemSince = 0;      // self-heal: a restart gives back the memory that secure connections need
    char em2[100] = ""; if (code < 0) client.lastError(em2, sizeof em2);
    if (code >= 0) tlsMemFails = 0;
    else if (strstr(em2, "Memory allocation")) {
      if (!tlsMemFails) tlsMemSince = millis();
      if (tlsMemFails < 250) tlsMemFails++;
      if (tlsMemFails >= 4 && millis() - tlsMemSince >= 300000UL && millis() >= 7200000UL) {
        logAdd("restart: secure connections cannot get memory (free %u, biggest block %u)", (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
        delay(300); ESP.restart();
      }
    }
  }
  if (code != 200) {
    String eb = hStr(http);
    dataCount(SVC_OPENSKY, code > 0, strlen(OPENSKY_TOKEN_URL) + body.length() + 40, eb.length());
    dbg("OpenSky token FAILED, HTTP %d  %s\n", code, eb.substring(0, 200).c_str());
    http.end(); return false;
  }
  String tb = hStr(http);
  dataCount(SVC_OPENSKY, true, strlen(OPENSKY_TOKEN_URL) + body.length() + 40, tb.length());
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, tb);
  http.end();
  if (err || doc["access_token"].isNull()) { dbg("OpenSky token: bad JSON\n"); return false; }
  osToken = doc["access_token"].as<String>();
  int secs = doc["expires_in"] | 1800;
  osTokenExpiry = millis() + (unsigned long)(secs - 60) * 1000UL;
  dbg("OpenSky token OK (valid ~%d s)\n", secs);
  return true;
}

Info *findInfo(const char *call) {
  for (int i = 0; i < MAX_INFO; i++)
    if (infoCache[i].used && strcmp(infoCache[i].call, call) == 0) return &infoCache[i];
  return nullptr;
}

Info *newInfo(const char *call) {
  Info *p = &infoCache[infoNext];
  infoNext = (infoNext + 1) % MAX_INFO;
  memset(p, 0, sizeof(Info));
  strlcpy(p->call, call, sizeof p->call);
  p->used = true;
  strcpy(p->orig, "?"); strcpy(p->dest, "?"); p->prog = 255;
  return p;
}

static void cityCopy(char *out, size_t n, const char *in) {   // keep plain letters: accents become their base letter, other symbols are dropped
  static const char ACC_LO[] = "aaaaaaaceeeeiiiidnooooo/ouuuuyty", ACC_UP[] = "AAAAAAACEEEEIIIIDNOOOOO/OUUUUYTs";
  char raw[40]; size_t k = 0;
  for (const unsigned char *q = (const unsigned char *)in; *q && k + 1 < sizeof raw; q++) {
    char c = 0;
    if (*q == 0xC3 && q[1]) { unsigned char b = *++q; if (b >= 0xA0 && b <= 0xBF) c = ACC_LO[b - 0xA0]; else if (b >= 0x80 && b < 0xA0) c = ACC_UP[b - 0x80]; }
    else if (*q < 0x80) c = *q == '/' ? '-' : (char)*q;   // Raleigh/Durham -> Raleigh-Durham
    else { while ((q[1] & 0xC0) == 0x80) q++; }          // other multi-byte letters: skip
    if (c == '/') c = 'o';
    if (isalpha((unsigned char)c) || (c == ' ' && k && raw[k - 1] != ' ') || c == '.' || c == '-') raw[k++] = c;
  }
  while (k && raw[k - 1] == ' ') k--;
  raw[k] = 0;
  static const char *const AB[][2] = {{"Fort", "Ft."}, {"Saint", "St."}, {"Sainte", "Ste."}, {"Mount", "Mt."}, {"Port", "Pt."}, {"Point", "Pt."}, {"Heights", "Hts"}, {"Springs", "Spgs"}, {"Spring", "Spg"}, {"Junction", "Jct"}, {"Center", "Ctr"}, {"Beach", "Bch"}, {"Harbor", "Hbr"}, {"Airport", "Apt"}};
  char tmp[40]; size_t m = 0; const char *q = raw;                 // swap whole words only (Fort, not Fortaleza)
  while (*q && m + 1 < sizeof tmp) {
    const char *e = q; while (*e && *e != ' ') e++;
    size_t wl = (size_t)(e - q); const char *rp = nullptr;
    for (auto &a : AB) if (strlen(a[0]) == wl && strncmp(q, a[0], wl) == 0) { rp = a[1]; break; }
    if (rp) { size_t rl = strlen(rp); if (m + rl + 1 >= sizeof tmp) { m = sizeof tmp; break; } memcpy(tmp + m, rp, rl); m += rl; }
    else { if (m + wl + 1 >= sizeof tmp) { memcpy(tmp + m, q, sizeof tmp - 1 - m); m = sizeof tmp - 1; break; } memcpy(tmp + m, q, wl); m += wl; }
    if (*e == ' ') tmp[m++] = ' ';
    q = *e ? e + 1 : e;
  }
  if (m > sizeof tmp - 1) m = sizeof tmp - 1;
  tmp[m] = 0; while (m && tmp[m - 1] == ' ') tmp[--m] = 0;
  strlcpy(out, tmp, n);
}
static void infoExtra(Info &in, JsonObject o) {              // city names and journey progress from one FlightAware flight
  cityCopy(in.ocity, sizeof in.ocity, o["origin"]["city"] | "");
  cityCopy(in.dcity, sizeof in.dcity, o["destination"]["city"] | "");
  in.prog = o["progress_percent"].is<int>() ? (uint8_t)constrain((int)o["progress_percent"], 0, 100) : 255;
  int ete = (int)(o["filed_ete"] | 0) / 60; in.eteMin = ete > 0 && ete < 4000 ? ete : 0;
  time_t t = time(nullptr); in.progAt = t > 1700000000 ? (uint32_t)t : 0;
}
// 0-100 journey progress now, or -1 when unknown. Between lookups it keeps moving from the filed trip time.
float progressNow(const Info *in) {
  if (!in || in->prog > 100) return -1;
  float p = in->prog;
  time_t t = time(nullptr);
  if (in->eteMin > 0 && in->progAt && t > 1700000000 && in->prog < 100 && in->prog > 0 && (uint32_t)t >= in->progAt) p += ((uint32_t)t - in->progAt) / 60.0f / in->eteMin * 100.0f;
  return p > 100 ? 100 : p;
}
// One FlightAware lookup. Marks the entry done either way so we never retry (saves money).
static int aeroLastCode = 0;                              // HTTP status of the last lookup (0 = no answer from FlightAware)
bool aeroFetch(Info *info) {                  // true = got a usable answer (even "no flights")
  aeroLastCode = 0;
  if (!cfg.aeroKey.length() || !(cfg.terms & 2)) return false;
  WiFiClientSecure client; client.setInsecure(); client.setHandshakeTimeout(8);
  HTTPClient http; http.setConnectTimeout(5000);
  http.setTimeout(15000);
  String url = String(AEROAPI_BASE_URL) + "/flights/" + info->call + "?max_pages=1";
  time_t now = time(nullptr);
  if (now > 1700000000) {                                  // clock is set: only recent/upcoming flights
    char sa[24], sb[24]; struct tm t1, t2;
    time_t s0 = now - 6 * 3600, e0 = now + 2 * 3600;
    gmtime_r(&s0, &t1); gmtime_r(&e0, &t2);
    strftime(sa, sizeof sa, "%Y-%m-%dT%H:%M:%SZ", &t1);
    strftime(sb, sizeof sb, "%Y-%m-%dT%H:%M:%SZ", &t2);
    url += String("&start=") + sa + "&end=" + sb;
  }
  if (!http.begin(client, url)) return false;
  http.addHeader("x-apikey", cfg.aeroKey);
  http.addHeader("Accept", "application/json");
  int code = hGET(http);
  aeroLastCode = code;
  if (code != 200) {
    dataCount(SVC_FLIGHTAWARE, code > 0, url.length() + 60, httpRx(http));
    char em[100] = ""; if (code < 0) client.lastError(em, sizeof em);
    dbg("  AeroAPI %s -> HTTP %d %s | heap %u\n", info->call, code, em, ESP.getFreeHeap());
    if (code > 0) dbg("  %s\n", hStr(http).substring(0, 120).c_str());
    http.end(); return false;
  }
  String body = hStr(http);
  http.end();
  dataCount(SVC_FLIGHTAWARE, true, url.length() + 60, body.length());
  dbg("  AeroAPI %s: %d bytes\n", info->call, (int)body.length());
  JsonDocument filter;
  JsonObject f = filter["flights"][0].to<JsonObject>();
  f["ident_iata"] = true; f["operator_iata"] = true; f["aircraft_type"] = true; f["registration"] = true; f["status"] = true;
  f["origin"]["code_iata"] = true; f["destination"]["code_iata"] = true;
  f["origin"]["city"] = true; f["destination"]["city"] = true; f["progress_percent"] = true; f["filed_ete"] = true;
  f["actual_off"] = true; f["actual_on"] = true;
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, body, DeserializationOption::Filter(filter));
  body = "";
  if (err) { dbg("  AeroAPI %s JSON error: %s\n", info->call, err.c_str()); return false; }
  JsonArray fl = doc["flights"].as<JsonArray>();
  if (fl.isNull() || fl.size() == 0) { dbg("  AeroAPI %s: no flights found\n", info->call); return true; }
  JsonObject pick = fl[0];
  for (JsonObject o : fl)                                  // prefer the one in the air right now
    if (!o["actual_off"].isNull() && o["actual_on"].isNull()) { pick = o; break; }
  strlcpy(info->identIata, pick["ident_iata"] | "", sizeof info->identIata);
  strlcpy(info->airline,   pick["operator_iata"] | "", sizeof info->airline);
  strlcpy(info->type,      pick["aircraft_type"] | "", sizeof info->type);
  strlcpy(info->reg,       pick["registration"] | "", sizeof info->reg);
  strlcpy(info->status,    pick["status"] | "", sizeof info->status);
  strlcpy(info->orig, pick["origin"]["code_iata"] | "?", sizeof info->orig);
  strlcpy(info->dest, pick["destination"]["code_iata"] | "?", sizeof info->dest);
  infoExtra(*info, pick);
  return true;
}

void aeroLookup(Info *info) {                 // one try now, one more try 60 s later if it failed
  info->tries++; info->when = millis();
  aeroLastCall = millis();
  bool ok = aeroFetch(info);
  if (aeroLastCode > 0) aeroCallsToday++;                  // a credit is used only when FlightAware answered
  bool rejected = aeroLastCode >= 400 && aeroLastCode < 500 && aeroLastCode != 429;   // a rejected request will not work 60 s later
  info->done = ok || info->tries >= 2 || rejected;
}

// Optional free route lookup (adsbdb.com, terms bit 128). true = adsbdb answered (a route, or "unknown callsign").
static bool adsbFetch(Info *info, float plat, float plon) {
  WiFiClientSecure client; client.setInsecure(); client.setHandshakeTimeout(8);
  HTTPClient http; http.setConnectTimeout(5000); http.setTimeout(10000);
  String url = String("https://api.adsbdb.com/v0/callsign/") + info->call;
  if (!http.begin(client, url)) return false;
  http.addHeader("Accept", "application/json");
  int code = hGET(http);
  if (code != 200) {
    dataCount(SVC_OTHER, code > 0, url.length() + 60, httpRx(http));
    dbg("  adsbdb %s -> HTTP %d\n", info->call, code);
    http.end(); return code == 404;
  }
  String body = hStr(http); http.end();
  dataCount(SVC_OTHER, true, url.length() + 60, body.length());
  JsonDocument filter;
  JsonObject f = filter["response"]["flightroute"].to<JsonObject>();
  f["callsign_iata"] = true; f["airline"]["iata"] = true;
  f["origin"]["iata_code"] = true; f["origin"]["municipality"] = true; f["origin"]["latitude"] = true; f["origin"]["longitude"] = true;
  f["destination"]["iata_code"] = true; f["destination"]["municipality"] = true; f["destination"]["latitude"] = true; f["destination"]["longitude"] = true;
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, body, DeserializationOption::Filter(filter));
  body = "";
  if (err) return false;
  JsonObject r = doc["response"]["flightroute"];
  const char *o = r["origin"]["iata_code"] | "", *d = r["destination"]["iata_code"] | "";
  if (!o[0] || !d[0]) return true;                         // adsbdb knows the callsign but has no route
  // The table is by callsign, and airlines reuse flight numbers, so the route can be another day's. Keep it only if this plane is near the path.
  float pgPct = -1, pgLeg = 0;                            // journey progress worked out from where the plane is (adsbdb gives none)
  if (!r["origin"]["latitude"].isNull() && !r["destination"]["latitude"].isNull() && (plat != 0 || plon != 0)) {
    float oLa = r["origin"]["latitude"], oLo = r["origin"]["longitude"], dLa = r["destination"]["latitude"], dLo = r["destination"]["longitude"];
    float leg = distMiles(oLa, oLo, dLa, dLo), via = distMiles(plat, plon, oLa, oLo) + distMiles(plat, plon, dLa, dLo);
    if (via > leg * 1.25f + 60.0f) { dbg("   adsbdb %s: %s>%s does not fit this plane (%.0f mi via, %.0f mi leg), ignored\n", info->call, o, d, via, leg); return true; }
    float a = distMiles(plat, plon, oLa, oLo), b = distMiles(plat, plon, dLa, dLo);
    if (a + b > 1) { pgPct = 100.0f * a / (a + b); pgLeg = leg; }
  }
  strlcpy(info->orig, o, sizeof info->orig); strlcpy(info->dest, d, sizeof info->dest);
  if (!info->identIata[0]) strlcpy(info->identIata, r["callsign_iata"] | "", sizeof info->identIata);
  if (!info->airline[0]) strlcpy(info->airline, r["airline"]["iata"] | "", sizeof info->airline);
  cityCopy(info->ocity, sizeof info->ocity, r["origin"]["municipality"] | "");
  cityCopy(info->dcity, sizeof info->dcity, r["destination"]["municipality"] | "");
  if (pgPct >= 0) {
    info->prog = (uint8_t)constrain((int)(pgPct + 0.5f), 0, 100); info->eteMin = (uint16_t)constrain((int)(pgLeg / 7.5f), 1, 900);   // trip time guessed at 450 mph so the bar keeps moving
    time_t tn = time(nullptr); info->progAt = tn > 1700000000 ? (uint32_t)tn : 0;
  }
  dbg("   adsbdb %s: %s>%s\n", info->call, info->orig, info->dest);
  return true;
}
static void adsbLookup(Info *in, float plat, float plon) {                          // one try now, one more 60 s later after a network or server error
  in->adsb++; in->when = millis(); aeroLastCall = millis(); adsbToday++;
  bool ok = adsbFetch(in, plat, plon);
  if (ok || in->adsb >= 2) { in->adsb = 2; in->done = true; }
}

int shownCount = 0;                           // planes that pass the route filter, nearest first
int shownIdx[MAX_PLANES];
bool hiddenByType(int i);
bool listHides(int i, bool *pending);                      // defined below, after the airline table
bool hasAirport(const char *c) { return c && c[0] && strcmp(c, "?") != 0; }
// ---- flyover counter: different aircraft shown today, and a 14-day log kept through restarts ----
extern char idleKey[160];
#define FLY_MAX 400
#define FLY_DAYS 14
struct FlyDay { int32_t date; uint16_t n; uint16_t pad; };   // date is yyyymmdd; one slot per day, the oldest is overwritten
static uint32_t flySeen[FLY_MAX]; int flyToday = 0; static int32_t flyDate = 0;
static FlyDay flyLog[FLY_DAYS];
bool flyDirty = false; uint32_t flySavedAt = 0;
static void flyStore(int32_t date, int n) {                  // put one day's count into its slot (or into the oldest slot)
  if (!date) return;
  int k = -1, old = 0;
  for (int i = 0; i < FLY_DAYS; i++) { if (flyLog[i].date == date) { k = i; break; } if (flyLog[i].date < flyLog[old].date) old = i; }
  if (k < 0) k = old;
  flyLog[k].date = date; flyLog[k].n = (uint16_t)(n > 65535 ? 65535 : n);
}
void flySave() {
  flyStore(flyDate, flyToday);
  Preferences p; p.begin("fly", false);
  p.putBytes("d", flyLog, sizeof flyLog); p.putBytes("s", flySeen, sizeof flySeen);
  p.putInt("n", flyToday); p.putInt("dt", flyDate);
  p.end(); flyDirty = false; flySavedAt = millis();
}
void flyLoad() {
  Preferences p; p.begin("fly", true);
  if (p.getBytesLength("d") == sizeof flyLog) p.getBytes("d", flyLog, sizeof flyLog);
  if (p.getBytesLength("s") == sizeof flySeen) p.getBytes("s", flySeen, sizeof flySeen);
  flyToday = p.getInt("n", 0); flyDate = p.getInt("dt", 0);
  p.end();
  if (flyToday < 0) flyToday = 0;
}
static uint32_t flyHash(const char *s) { uint32_t h = 2166136261UL; for (int i = 0; i < 6 && s[i]; i++) { h ^= (uint8_t)s[i]; h *= 16777619UL; } return h ? h : 1; }
static int32_t flyKeyNow() {                                   // today's date as yyyymmdd in the sign's time zone, or 0 before the clock is set
  struct tm t; if (!getLocalTime(&t, 0)) return 0;
  return (t.tm_year + 1900) * 10000 + (t.tm_mon + 1) * 100 + t.tm_mday;
}
static void flyRoll(int32_t key) {                             // new calendar day (or first count since the log was empty): close out the old day and start at zero
  if (key == flyDate) return;
  if (flyDate) flyStore(flyDate, flyToday);
  flyDate = key; flyToday = 0; memset(flySeen, 0, sizeof flySeen); flyDirty = true; idleKey[0] = 0;
}
void flyTick() {                                               // called from the main loop: starts the new day at midnight even when no plane is counted
  static uint32_t last = 0;
  if (millis() - last < 20000UL) return;
  last = millis();
  int32_t k = flyKeyNow(); if (k) flyRoll(k);
}
void flyCount(const char *icao) {
  if (!icao || !icao[0]) return;
  int32_t key = flyKeyNow(); if (!key) return;                 // no clock yet: do not count
  flyRoll(key);
  int n = flyToday < FLY_MAX ? flyToday : FLY_MAX;
  uint32_t hv = flyHash(icao);
  for (int i = 0; i < n; i++) if (flySeen[i] == hv) return;
  if (flyToday < FLY_MAX) flySeen[flyToday] = hv;
  flyToday++; flyDirty = true; idleKey[0] = 0;                 // force the screensaver to redraw
}
String flyLogHtml() {                                          // the last 14 days, newest first, today live
  static const char *mn[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
  FlyDay v[FLY_DAYS + 1]; int c = 0;
  for (int i = 0; i < FLY_DAYS; i++) if (flyLog[i].date && flyLog[i].date != flyDate) v[c++] = flyLog[i];
  if (flyDate) { v[c].date = flyDate; v[c].n = (uint16_t)(flyToday > 65535 ? 65535 : flyToday); c++; }
  for (int i = 1; i < c; i++) { FlyDay x = v[i]; int j = i; while (j > 0 && v[j - 1].date < x.date) { v[j] = v[j - 1]; j--; } v[j] = x; }
  if (c > FLY_DAYS) c = FLY_DAYS;
  if (!c) return String("none logged yet (needs the clock to be set)");
  String h = "<table style='border-collapse:collapse'>"; unsigned tot = 0;
  for (int i = 0; i < c; i++) {
    int m = (v[i].date / 100) % 100; int d = v[i].date % 100;
    h += String("<tr><td style='padding:0 1em 0 0'>") + mn[(m >= 1 && m <= 12) ? m - 1 : 0] + " " + d + (v[i].date == flyDate ? " (today)" : "") + "</td><td align=right><b>" + v[i].n + "</b></td></tr>";
    tot += v[i].n;
  }
  h += String("</table><small>") + c + " days logged, " + tot + " flyovers, about " + (tot / c) + " a day. Kept through restarts; the oldest day is overwritten after 14.</small>";
  return h;
}
void rebuildShown() {
  shownCount = 0;
  for (int i = 0; i < planeCount; i++) {
    if (planes[i].ghost && millis() - planes[i].seenAt > (uint32_t)cfg.holdSec * 1000UL) continue;   // held plane: time is up
    if (hiddenByType(i)) continue;
    { bool pend; listHides(i, &pend); if (pend) continue; }     // include list: wait for the FlightAware answer
    if (cfg.needRoute && !(cfg.emgAlert && planeEmg(planes[i]))) {
      Info *in = planes[i].call[0] ? findInfo(planes[i].call) : nullptr;
      if (!(in && in->done && hasAirport(in->orig) && hasAirport(in->dest))) {
        if (!planes[i].ground && (!in || in->done || aeroCallsToday >= cfg.aeroCap)) flyCount(planes[i].icao);   // no route will come (none found, skipped, or lookup limit used up), but the plane still flew over
        continue;
      }
    }
    shownIdx[shownCount++] = i;
    if (!planes[i].ground) flyCount(planes[i].icao);
  }
  if (cfg.emgAlert) {                                        // an emergency takes over: only the emergency aircraft show
    int e = 0; for (int k = 0; k < shownCount; k++) if (planeEmg(planes[shownIdx[k]])) shownIdx[e++] = shownIdx[k];
    if (e > 0) shownCount = e;
  }
}

void pollOpenSky() {
  if (!(cfg.terms & 1)) { lastStatus = "accept terms"; osNextPoll = millis() + 30000; return; }
  if (!cfg.osId.length() || !cfg.osSecret.length()) { lastStatus = "no OpenSky keys"; osNextPoll = millis() + 30000; return; }
  if (osToken.isEmpty() || millis() > osTokenExpiry) {
    if (!getOpenSkyToken()) { lastStatus = ESP.getMaxAllocHeap() < 50000 ? "low memory" : "token fail"; osNextPoll = millis() + 60000; return; }
  }
  float dLat = cfg.radius / 69.0f;
  float dLon = cfg.radius / (69.17f * cosf(cfg.lat * 0.0174533f));
  float lamin = cfg.lat - dLat, lamax = cfg.lat + dLat, lomin = cfg.lon - dLon, lomax = cfg.lon + dLon;
  if (fenceN >= 3) {                                      // query the box around the drawn fence instead
    lamin = lamax = fenceLat[0]; lomin = lomax = fenceLon[0];
    for (int i = 1; i < fenceN; i++) {
      if (fenceLat[i] < lamin) lamin = fenceLat[i]; if (fenceLat[i] > lamax) lamax = fenceLat[i];
      if (fenceLon[i] < lomin) lomin = fenceLon[i]; if (fenceLon[i] > lomax) lomax = fenceLon[i];
    }
    lamin -= 0.01f; lamax += 0.01f; lomin -= 0.01f; lomax += 0.01f;
  }
  char url[256];
  snprintf(url, sizeof url,
    "%s/api/states/all?lamin=%.4f&lomin=%.4f&lamax=%.4f&lomax=%.4f&extended=1",
    OPENSKY_BASE_URL, lamin, lomin, lamax, lomax);
  osPolls++;

  WiFiClientSecure client; client.setInsecure(); client.setHandshakeTimeout(8);
  HTTPClient http; http.setConnectTimeout(5000);
  http.setTimeout(12000);
  http.useHTTP10(true);
  const char *hdrs[] = {"X-Rate-Limit-Remaining", "X-Rate-Limit-Retry-After-Seconds"};
  if (!http.begin(client, url)) { lastStatus = "begin fail"; return; }
  http.collectHeaders(hdrs, 2);
  http.addHeader("Authorization", String("Bearer ") + osToken);
  int code = hGET(http);
  if (code < 0) {                                        // could not connect: report why, retry once
    char em[100] = ""; client.lastError(em, sizeof em);
    dbg("OpenSky connect FAILED (%d %s) | TLS error: %s | free heap %u, biggest block %u\n",
                  code, HTTPClient::errorToString(code).c_str(), em, ESP.getFreeHeap(), ESP.getMaxAllocHeap());
    dataCount(SVC_OPENSKY, false, 0, 0);
    http.end(); client.stop(); netDelay(1500);
    if (!http.begin(client, url)) { lastStatus = "begin fail"; return; }
    http.collectHeaders(hdrs, 2);
    http.addHeader("Authorization", String("Bearer ") + osToken);
    code = hGET(http);
    if (code < 0) { client.lastError(em, sizeof em); dbg("  retry failed (%d) TLS error: %s\n", code, em); }
  }
  lastHttp = code;
  if (http.hasHeader("X-Rate-Limit-Remaining")) osCreditsLeft = http.header("X-Rate-Limit-Remaining").toInt();
  size_t osReq = strlen(url) + osToken.length() + 60;
  if (code != 200) dataCount(SVC_OPENSKY, code > 0, osReq, httpRx(http));

  if (code == 401) { osToken = ""; lastStatus = "re-auth"; http.end(); osNextPoll = millis() + 2000; return; }
  if (code == 429) {
    int wait = http.hasHeader("X-Rate-Limit-Retry-After-Seconds") ? http.header("X-Rate-Limit-Retry-After-Seconds").toInt() : 300;
    dbg("OpenSky: out of credits, waiting %d s\n", wait);
    lastStatus = "rate limited"; http.end(); osNextPoll = millis() + (unsigned long)wait * 1000UL; return;
  }
  if (code != 200) {
    dbg("OpenSky HTTP %d\n", code);
    lastStatus = "http " + String(code); http.end(); osNextPoll = millis() + 60000; return;
  }
  JsonDocument doc;
  CountStream cs(http.getStream());
  DeserializationError err = NETIO(deserializeJson(doc, cs));
  dataCount(SVC_OPENSKY, true, osReq, cs.n);
  http.end();
  if (err) { dbg("OpenSky JSON error: %s\n", err.c_str()); lastStatus = "json fail"; return; }

  Plane *oldPl = nullptr; int oldN = 0;
  if (cfg.holdSec > 0 && planeCount > 0) { oldPl = (Plane *)malloc(sizeof(Plane) * planeCount); if (oldPl) { memcpy(oldPl, planes, sizeof(Plane) * planeCount); oldN = planeCount; } }
  planeCount = 0;
  JsonArray states = doc["states"].as<JsonArray>();
  if (!states.isNull()) {
    for (JsonArray s : states) {
      if (planeCount >= MAX_PLANES) break;
      if (s[5].isNull() || s[6].isNull()) continue;
      bool ground = s[8] | false;
      if (ground && !cfg.showGround) continue;
      float lat = s[6], lon = s[5];
      float d = distMiles(cfg.lat, cfg.lon, lat, lon);
      if (fenceN >= 3) { if (!insideFence(lat, lon)) continue; }     // drawn fence replaces the circle
      else if (d > cfg.radius) continue;               // the box is square; trim to the circle
      Plane &p = planes[planeCount++];
      strlcpy(p.icao, s[0] | "", sizeof p.icao);
      String cs = String(s[1] | ""); cs.trim();
      strlcpy(p.call, cs.c_str(), sizeof p.call);
      p.lat = lat; p.lon = lon; p.distMi = d; p.ground = ground;
      p.altFt = (s[7].isNull() ? (float)(s[13] | 0.0f) : (float)(s[7] | 0.0f)) * 3.28084f;
      p.mph   = (float)(s[9] | 0.0f) * 2.23694f;
      p.track = s[10] | 0.0f;
      p.vr    = s[11] | 0.0f;
      p.cat   = s[17] | 0;
      p.sq = (uint16_t)atoi(s[14] | "0"); strlcpy(p.ctry, s[2] | "", sizeof p.ctry);
      p.seenAt = millis(); p.ghost = false;
    }
  }
  if (oldPl) {                                           // planes that were here at the last check and are not now: keep them for the hold time
    for (int k = 0; k < oldN && planeCount < MAX_PLANES; k++) {
      if (millis() - oldPl[k].seenAt > (uint32_t)cfg.holdSec * 1000UL) continue;
      bool again = false; for (int i = 0; i < planeCount; i++) if (!strcmp(planes[i].icao, oldPl[k].icao)) { again = true; break; }
      if (again) continue;
      planes[planeCount] = oldPl[k]; planes[planeCount].ghost = true; planeCount++;
    }
    free(oldPl); oldPl = nullptr;
  }
  for (int i = 1; i < planeCount; i++) {                 // sort nearest first
    Plane t = planes[i]; int j = i - 1;
    while (j >= 0 && planes[j].distMi > t.distMi) { planes[j + 1] = planes[j]; j--; }
    planes[j + 1] = t;
  }
  lastStatus = "ok";
  dbg("\n[up %lus] %d aircraft within %.0f mi (%.0f km) | credits left %d | heap %u\n",
                millis() / 1000, planeCount, cfg.radius, cfg.radius * 1.60934f, osCreditsLeft, ESP.getFreeHeap());
  for (int i = 0; i < planeCount; i++) {
    Plane &p = planes[i];
    Info *in = p.call[0] ? findInfo(p.call) : nullptr;
    if (!in && p.call[0]) in = newInfo(p.call);          // queue a one-time lookup
    dbg(" %-8s %-7s %s>%s %-5s %6.0f ft (%.0f m) %4.0f mph (%.0f km/h) hdg %3.0f  %.1f mi (%.1f km)%s\n",
      p.call[0] ? p.call : p.icao,
      (in && in->identIata[0]) ? in->identIata : "-",
      in ? in->orig : "?", in ? in->dest : "?",
      in ? in->type : "",
      p.altFt, p.altFt * 0.3048f, p.mph, p.mph * 1.60934f, p.track, p.distMi, p.distMi * 1.60934f,
      p.ground ? "  [ground]" : "");
  }
}

// Called every loop: does at most one FlightAware lookup, 7+ s apart (limit is 10/min).
void serviceLookups() {
  if (millis() - aeroDayStart > 86400000UL) { aeroDayStart = millis(); aeroCallsToday = 0; adsbToday = 0; }
  if (millis() - aeroLastCall < 7000) return;
  bool cap = aeroCallsToday >= cfg.aeroCap, ab = (cfg.terms & 128) != 0;
  if (cap && !ab) return;
  bool fa = !cap && cfg.aeroKey.length() && (cfg.terms & 2);   // FlightAware can answer right now
  for (int i = 0; i < planeCount; i++) {
    if (hiddenByType(i)) continue;                         // do not spend lookups on hidden flights
    Info *in = planes[i].call[0] ? findInfo(planes[i].call) : nullptr;
    bool priv = in && !cfg.aeroPriv && planes[i].call[0] == 'N' && isdigit((unsigned char)planes[i].call[1]);
    if (in && !in->done && priv) { in->done = true; continue; }   // private N-number: no lookup, no route
    if (in && ab && !priv && in->adsb < 2 && (in->done ? in->orig[0] == '?' : !fa) && (in->adsb == 0 || millis() - in->when > 60000UL)) {
      dbg("  adsbdb lookup %s\n", in->call);
      adsbLookup(in, planes[i].lat, planes[i].lon);
      return;
    }
    if (in && !in->done && !cap && (fa || !ab) && (in->tries == 0 || millis() - in->when > 60000UL)) {
      dbg("  AeroAPI lookup %s (%d today)\n", in->call, aeroCallsToday + 1);
      aeroLookup(in);
      dbg("   -> %s %s %s>%s %s\n", in->identIata, in->airline, in->orig, in->dest, in->type);
      return;
    }
  }
}

void serviceFlights() {
  if (WiFi.status() != WL_CONNECTED) return;
  if (millis() >= osNextPoll) {
    osNextPoll = millis() + cfg.poll * 1000UL;
    pollOpenSky();
  }
  if (!(signTracks() && serviceTracks())) serviceLookups();
}

// ---------- display ----------
// ---- 12 x 6 airplane icon (hand-drawn from your picture), 1 = lit ----
static const char *PLANE_ICON[6] = {
  "..##........",
  "..###.......",
  "...###......",
  "##.####.....",
  "##.#####....",
  ".###########"
};
void drawPlaneIcon(int x, int y, uint16_t col) {
  for (int r = 0; r < 6; r++)
    for (int c = 0; c < 12; c++)
      if (PLANE_ICON[r][c] == '#') dma->drawPixel(x + c, y + r, col);
}

void drawRadar(int cx, int cy, int r) {
  uint16_t ring = C(0, 90, 60), edge = C(0, 150, 100);
  dma->drawCircle(cx, cy, r, edge);
  dma->drawCircle(cx, cy, r * 2 / 3, ring);
  dma->drawCircle(cx, cy, r / 3, ring);
  dma->drawFastHLine(cx - r, cy, 2 * r + 1, ring);
  dma->drawFastVLine(cx, cy - r, 2 * r + 1, ring);
  float ang = (millis() % 4000) / 4000.0f * 6.2832f;
  for (int k = 5; k >= 0; k--) {                         // sweep with a fading tail
    float a = ang - k * 0.14f;
    uint8_t g = 240 - k * 40;
    dma->drawLine(cx, cy, cx + (int)(r * cosf(a)), cy + (int)(r * sinf(a)), C(0, g, g * 2 / 3));
  }
  dma->fillCircle(cx, cy, 1, C(150, 255, 200));
}

// redraw bookkeeping: skip redraws when nothing changed (this is what stops the flicker)
char idleKey[160] = ""; int idlePx = -1, idlePy = -1;
char planeKey[260] = "";
int logSig = -1;
int lastMode = -1;
char previewCode[12] = ""; unsigned long previewUntil = 0; bool previewDrawn = false;   // /logos "show on panel"

// ---- tiny 3 x 5 pixel digits for the IP address (smallest readable size on an LED panel) ----
static const uint8_t MICRO[10][5] = {{7,5,5,5,7},{2,6,2,2,7},{7,1,7,4,7},{7,1,7,1,7},{5,5,7,1,1},
                                     {7,4,7,1,7},{7,4,7,5,7},{7,1,1,2,2},{7,5,7,5,7},{7,5,7,1,7}};
static const uint8_t MICRO_AZ[26][5] = {{2,5,7,5,5},{6,5,6,5,6},{3,4,4,4,3},{6,5,5,5,6},{7,4,6,4,7},{7,4,6,4,4},{3,4,5,5,3},{5,5,7,5,5},{7,2,2,2,7},{1,1,1,5,2},{5,5,6,5,5},{4,4,4,4,7},{5,7,7,5,5},{6,5,5,5,5},{2,5,5,5,2},{6,5,6,4,4},{2,5,5,7,3},{6,5,6,5,5},{3,4,2,1,6},{7,2,2,2,2},{5,5,5,5,7},{5,5,5,5,2},{5,5,7,7,5},{5,5,2,5,5},{5,5,2,2,2},{7,1,2,4,7}};
static int microW(const char *t);
void drawMicro(int x, int y, const char *str, uint16_t col) {
  for (; *str; str++) {
    char ch = *str;
    if (ch >= 'a' && ch <= 'z') ch -= 32;
    if (ch >= 'A' && ch <= 'Z') {                          // 3 x 5 capital letters (the city names)
      for (int r = 0; r < 5; r++)
        for (int c = 0; c < 3; c++)
          if (MICRO_AZ[ch - 'A'][r] & (4 >> c)) dma->drawPixel(x + c, y + r, col);
      x += 4;
    } else if (ch == '-') { dma->drawFastHLine(x, y + 2, 3, col); x += 4; }
    else if (ch >= '0' && ch <= '9') {
      for (int r = 0; r < 5; r++)
        for (int c = 0; c < 3; c++)
          if (MICRO[ch - '0'][r] & (4 >> c)) dma->drawPixel(x + c, y + r, col);
      x += 4;
    } else if (ch == '/') {
      static const uint8_t SL[5] = {1, 1, 2, 4, 4};
      for (int r = 0; r < 5; r++) for (int c = 0; c < 3; c++) if (SL[r] & (4 >> c)) dma->drawPixel(x + c, y + r, col);
      x += 4;
    } else if (ch == '.') { dma->drawPixel(x, y + 4, col); x += 2; }
    else x += 4;                                           // anything else: blank gap
  }
}

uint16_t hexC(uint32_t c) { return C((c >> 16) & 255, (c >> 8) & 255, c & 255); }
static void fwHueRGB(float h, uint8_t &r, uint8_t &g, uint8_t &b) {      // full-strength color for a hue of 0-360
  h = fmodf(h, 360.0f); if (h < 0) h += 360.0f;
  float x = h / 60.0f; int i = (int)x; float f = x - i, q = 1.0f - f, R, G, B;
  switch (i) { case 0: R = 1; G = f; B = 0; break; case 1: R = q; G = 1; B = 0; break; case 2: R = 0; G = 1; B = f; break;
               case 3: R = 0; G = q; B = 1; break; case 4: R = f; G = 0; B = 1; break; default: R = 1; G = 0; B = q; }
  r = (uint8_t)(R * 255); g = (uint8_t)(G * 255); b = (uint8_t)(B * 255);
}
static float fwRgbHue(uint32_t c) {                                      // hue 0-360 of an 0xRRGGBB color
  float r = ((c >> 16) & 255) / 255.0f, g = ((c >> 8) & 255) / 255.0f, b = (c & 255) / 255.0f;
  float mx = max(r, max(g, b)), mn = min(r, min(g, b)), d = mx - mn, h = 0;
  if (d < 0.001f) return 0;
  if (mx == r) h = fmodf((g - b) / d, 6.0f); else if (mx == g) h = (b - r) / d + 2; else h = (r - g) / d + 4;
  h *= 60.0f; return h < 0 ? h + 360.0f : h;
}

void drawBorder() {                                        // frame drawn last, on top of everything; content stays inside it
  int b = cfg.border; if (b <= 0) return;
#ifdef FW_BIGSIGNS
  dma->viewFull();                                         // the frame goes around the whole sign
#endif
  uint16_t c = hexC(cfg.colBorder); int w = dma->width(), h = dma->height();
  dma->fillRect(0, 0, w, b, c); dma->fillRect(0, h - b, w, b, c);
  dma->fillRect(0, b, b, h - 2 * b, c); dma->fillRect(w - b, b, b, h - 2 * b, c);
#ifdef FW_BIGSIGNS
  dma->viewLegacy();
#endif
}
int triWave(unsigned long t, int range) {               // bounces 0..range..0..
  if (range <= 0) return 0;
  int p = (int)(t % (2UL * range));
  return p < range ? p : 2 * range - p;
}

extern bool logoReady;                                     // defined further down
int idleLast = -1;                                         // which screensaver is on the panel now (-1 = redraw from scratch)
// ---- weather for the clock screensaver: Open-Meteo.com, only after the owner accepts its terms (terms bit 8) ----
#define WX_MS 3600000UL                                    // ask once an hour
#define WX_RETRY_MS 600000UL                               // after a failure, try again in 10 minutes
bool wxOk = false; int wxHi = 0, wxLo = 0, wxPop = -1, wxCode = 0; unsigned long wxNext = 0, wxAt = 0;
bool wxOn() { return cfg.wxOn && (cfg.terms & 8); }
void wxFetch() {
  wxNext = millis() + WX_RETRY_MS;
  char url[300];
  snprintf(url, sizeof url, "http://api.open-meteo.com/v1/forecast?latitude=%.3f&longitude=%.3f&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max&temperature_unit=%s&forecast_days=1&timezone=auto",
           cfg.lat, cfg.lon, cfg.units ? "celsius" : "fahrenheit");
  WiFiClient client; HTTPClient http; http.setConnectTimeout(4000); http.setTimeout(6000);   // plain HTTP: no secure-connection memory needed
  if (!http.begin(client, url)) return;
  http.addHeader("Accept", "application/json");
  int code = hGET(http);
  if (code != 200) { dataCount(SVC_OTHER, code > 0, strlen(url) + 60, httpRx(http)); dbg("  Weather -> HTTP %d\n", code); http.end(); return; }
  String body = hStr(http); http.end();
  dataCount(SVC_OTHER, true, strlen(url) + 60, body.length());
  JsonDocument filter; JsonObject f = filter["daily"].to<JsonObject>();
  f["weather_code"] = true; f["temperature_2m_max"] = true; f["temperature_2m_min"] = true; f["precipitation_probability_max"] = true;
  JsonDocument doc;
  if (deserializeJson(doc, body, DeserializationOption::Filter(filter))) return;
  JsonObject d = doc["daily"];
  if (d["temperature_2m_max"][0].isNull() || d["temperature_2m_min"][0].isNull()) return;
  wxHi = (int)lroundf(d["temperature_2m_max"][0].as<float>()); wxLo = (int)lroundf(d["temperature_2m_min"][0].as<float>());
  wxCode = d["weather_code"][0] | 0; wxPop = d["precipitation_probability_max"][0].isNull() ? -1 : (int)d["precipitation_probability_max"][0].as<int>();
  wxOk = true; wxAt = millis(); wxNext = millis() + WX_MS;
  dbg("  Weather: code %d, high %d, low %d, precip %d%%\n", wxCode, wxHi, wxLo, wxPop);
}
void wxTick() {                                            // runs only while the clock screensaver is up, so it never delays a plane
  if (!wxOn() || WiFi.status() != WL_CONNECTED || lastMode != 0 || millis() < 20000UL) return;
  if (wxNext && (long)(millis() - wxNext) < 0) return;
  wxFetch();
}
bool wxFresh() { return wxOk && millis() - wxAt < 3 * WX_MS; }
// 0 sun, 1 partly cloudy, 2 cloud, 3 rain, 4 snow, 5 storm (Open-Meteo uses WMO weather codes)
int wxKind(int c) {
  if (c <= 1) return 0; if (c == 2) return 1; if (c == 3 || c == 45 || c == 48) return 2;
  if (c >= 95) return 5; if ((c >= 71 && c <= 77) || c == 85 || c == 86) return 4;
  return 3;
}
static void wxCloud(int x, int y, uint16_t col) {          // 16 x 9 cloud, top at y + 3
  dma->fillCircle(x + 4, y + 8, 3, col); dma->fillCircle(x + 8, y + 6, 4, col); dma->fillCircle(x + 12, y + 8, 3, col); dma->fillRect(x + 4, y + 8, 9, 4, col);
}
static void wxSun(int x, int y, int r, int ray, uint16_t col) {
  dma->fillCircle(x, y, r, col);
  static const int8_t DX[8] = {1, 1, 0, -1, -1, -1, 0, 1}, DY[8] = {0, 1, 1, 1, 0, -1, -1, -1};
  for (int i = 0; i < 8; i++) { int a = r + 2, b = r + 1 + ray; if (i & 1) { a = (a * 7) / 10; b = (b * 7) / 10; } dma->drawLine(x + DX[i] * a, y + DY[i] * a, x + DX[i] * b, y + DY[i] * b, col); }
}
static void wxMini(int x, int y, int kind) {              // 10 x 10 picture for the 2 panel sign
  uint16_t sun = C(255, 200, 0), cl = C(170, 180, 195), rain = C(60, 140, 255), snow = C(240, 240, 255);
  if (kind == 0) {
    dma->fillCircle(x + 5, y + 5, 2, sun);
    static const int8_t R[8][2] = {{5, 1}, {9, 5}, {5, 9}, {1, 5}, {2, 2}, {8, 2}, {8, 8}, {2, 8}};
    for (int i = 0; i < 8; i++) dma->drawPixel(x + R[i][0], y + R[i][1], sun);
    return;
  }
  int cx = x, cy = y;
  if (kind == 1) { dma->fillCircle(x + 3, y + 3, 2, sun); cx = x + 1; cy = y + 2; }
  dma->fillCircle(cx + 3, cy + 5, 2, cl); dma->fillCircle(cx + 6, cy + 4, 3, cl); dma->fillCircle(cx + 8, cy + 6, 1, cl); dma->fillRect(cx + 3, cy + 5, 6, 3, cl);
  if (kind == 3) { for (int i = 0; i < 3; i++) dma->drawLine(x + 3 + i * 2, y + 8, x + 2 + i * 2, y + 9, rain); }
  else if (kind == 4) { for (int i = 0; i < 3; i++) dma->drawPixel(x + 3 + i * 2, y + 8 + (i & 1), snow); }
  else if (kind == 5) { uint16_t b = C(255, 220, 0); dma->drawPixel(x + 6, y + 7, b); dma->drawPixel(x + 5, y + 8, b); dma->drawPixel(x + 6, y + 8, b); dma->drawPixel(x + 5, y + 9, b); }
}
void drawWxIcon(int x, int y, int kind) {                  // 16 x 16 picture
  uint16_t sun = C(255, 200, 0), cl = C(170, 180, 195), rain = C(60, 140, 255), snow = C(240, 240, 255);
  if (kind == 0) wxSun(x + 8, y + 8, 3, 2, sun);
  else if (kind == 1) { wxSun(x + 5, y + 5, 3, 1, sun); wxCloud(x + 2, y + 3, cl); }
  else {
    wxCloud(x, y, cl);
    if (kind == 3) { for (int i = 0; i < 3; i++) { dma->drawLine(x + 4 + i * 4, y + 13, x + 3 + i * 4, y + 15, rain); } }
    else if (kind == 4) { for (int i = 0; i < 3; i++) { dma->drawPixel(x + 4 + i * 4, y + 13 + (i & 1), snow); dma->drawPixel(x + 4 + i * 4, y + 15 - (i & 1), snow); } }
    else if (kind == 5) { uint16_t b = C(255, 220, 0); dma->drawLine(x + 9, y + 12, x + 6, y + 14, b); dma->drawLine(x + 6, y + 14, x + 9, y + 14, b); dma->drawLine(x + 9, y + 14, x + 7, y + 16, b); }
  }
}
// ======== sports and stock screens (build q): ESPN and MLB score feeds, Twelve Data quotes ========
// All optional and off by default. Each source stays off until its terms box is ticked on the Terms page (terms bits 16 and 32).
struct SpLg { const char *tag, *name, *path; };            // path = ESPN "sport/league"; MLB uses its own feed
static const SpLg SP_LG[] = {
  {"MLB", "MLB", ""}, {"NFL", "NFL", "football/nfl"}, {"NBA", "NBA", "basketball/nba"}, {"NHL", "NHL", "hockey/nhl"},
  {"NCAAF", "College football", "football/college-football"}, {"NCAAM", "College basketball (men)", "basketball/mens-college-basketball"},
  {"NCAAW", "College basketball (women)", "basketball/womens-college-basketball"},
  {"EPL", "Premier League", "soccer/eng.1"}, {"MLS", "MLS", "soccer/usa.1"}, {"LIGA", "La Liga", "soccer/esp.1"}, {"BUND", "Bundesliga", "soccer/ger.1"},
  {"SERIE", "Serie A", "soccer/ita.1"}, {"L1", "Ligue 1", "soccer/fra.1"}, {"UCL", "Champions League", "soccer/uefa.champions"}, {"MX", "Liga MX", "soccer/mex.1"}
};
const int SP_LGN = 15;
struct MlbT { const char *ab; uint16_t id; uint32_t col; };  // MLB's own team numbers, and a team color bright enough for a black panel
static const MlbT MLBT[30] = {
  {"ARI",109,0xA71930},{"ATL",144,0xCE1141},{"BAL",110,0xDF4601},{"BOS",111,0xBD3039},{"CHC",112,0x0E3386},{"CWS",145,0xC4CED4},
  {"CIN",113,0xC6011F},{"CLE",114,0xE31937},{"COL",115,0x6A4FB5},{"DET",116,0xFA4616},{"HOU",117,0xEB6E1F},{"KC",118,0x3A7BD5},
  {"LAA",108,0xBA0021},{"LAD",119,0x005A9C},{"MIA",146,0x00A3E0},{"MIL",158,0xFFC52F},{"MIN",142,0xD31145},{"NYM",121,0xFF5910},
  {"NYY",147,0x5A7FD0},{"ATH",133,0x2A9D6A},{"PHI",143,0xE81828},{"PIT",134,0xFDB827},{"SD",135,0xFFC425},{"SF",137,0xFD5A1E},
  {"SEA",136,0x2AB3A6},{"STL",138,0xC41E3A},{"TB",139,0x8FBCE6},{"TEX",140,0x3A6FD0},{"TOR",141,0x3A8FE0},{"WSH",120,0xAB0003}};

struct SpTeam { int8_t lg; char ab[8]; };
SpTeam spT[4]; int spTN = 0;                               // my teams (league number and abbreviation)
char spSym[5][9]; int spSymN = 0;                          // my stock symbols
SpGame spC[12]; int spCN = 0;                              // every game found by the last check
SpGame spG[4]; int spGN = 0;                               // the one game shown per team
bool spTLive[4], spSeen[4]; bool spLiveCand = false; unsigned long spSkip[4];
char spMsg[110] = "";
struct SpQ { char sym[9]; float px, pc; };
SpQ spQ[5]; int spQN = 0; time_t spQAt = 0;

static void spParseTeams() {                               // cfg.spTeams = "0:KC;2:BOS" -> spT[]
  spTN = 0; const char *s = cfg.spTeams.c_str();
  while (*s && spTN < 4) {
    if (*s < '0' || *s > '9') { while (*s && *s != ';') s++; if (*s == ';') s++; continue; }
    int lg = atoi(s); while (*s && *s != ':' && *s != ';') s++;
    if (*s == ':') {
      s++; char ab[8]; int n = 0;
      while (*s && *s != ';') { char ch = *s++; if (ch >= 'a' && ch <= 'z') ch -= 32; if (((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')) && n < 7) ab[n++] = ch; }
      ab[n] = 0;
      if (lg >= 0 && lg < SP_LGN && n) { spT[spTN].lg = (int8_t)lg; strcpy(spT[spTN].ab, ab); spTN++; }
    }
    if (*s == ';') s++;
  }
  cfg.spTeams = ""; for (int i = 0; i < spTN; i++) { if (i) cfg.spTeams += ";"; cfg.spTeams += String((int)spT[i].lg) + ":" + spT[i].ab; }
}
static void spParseSyms() {                                // cfg.stSyms = "SPY;QQQ" -> spSym[]
  spSymN = 0; const char *s = cfg.stSyms.c_str();
  while (*s && spSymN < 5) {
    char b[9]; int n = 0;
    while (*s && *s != ';' && *s != ',' && *s != ' ') { char ch = *s++; if (ch >= 'a' && ch <= 'z') ch -= 32; if (((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '.' || ch == '-') && n < 8) b[n++] = ch; }
    b[n] = 0; while (*s == ';' || *s == ',' || *s == ' ') s++;
    if (n) strcpy(spSym[spSymN++], b);
  }
  cfg.stSyms = ""; for (int i = 0; i < spSymN; i++) { if (i) cfg.stSyms += ";"; cfg.stSyms += spSym[i]; }
}
static int fwInts(const char *s, int *o, int n) {          // reads up to n whole numbers from a date or time text, any non-digit between them (replaces sscanf, which costs about 16 KB)
  int c = 0;
  while (s && *s && c < n) {
    if (*s < '0' || *s > '9') { s++; continue; }
    int v = 0; while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++; }
    o[c++] = v;
  }
  return c;
}
static time_t spIso(const char *s) {                       // "2026-12-16T01:00Z" (UTC) -> seconds since 1970
  int v[5] = {0, 0, 0, 0, 0}; if (!s || fwInts(s, v, 5) < 3) return 0; int y = v[0], mo = v[1], d = v[2], h = v[3], mi = v[4];
  y -= mo <= 2; long era = (y >= 0 ? y : y - 399) / 400; long yoe = y - era * 400;
  long doy = (153L * (mo + (mo > 2 ? -3 : 9)) + 2) / 5 + d - 1; long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return (time_t)((era * 146097L + doe - 719468L) * 86400L + h * 3600L + mi * 60L);
}
static uint32_t spLift(uint32_t c) {                       // team colors are often too dark for an LED panel: brighten them
  int r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255, m = r > g ? (r > b ? r : b) : (g > b ? g : b);
  if (m < 24) return 0xA0A0A0;
  if (m < 130) { r = r * 130 / m; g = g * 130 / m; b = b * 130 / m; }
  return ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}
static int spInt(JsonVariantConst v) { if (v.is<int>()) return v.as<int>(); const char *s = v.as<const char *>(); return s ? atoi(s) : -1; }
static void spUp(char *d, const char *s, size_t n) { size_t i = 0; for (; s && s[i] && i + 1 < n; i++) d[i] = (s[i] >= 'a' && s[i] <= 'z') ? s[i] - 32 : s[i]; d[i] = 0; }

// ESPN event (one game) -> candidates for my teams in that league
static void spEspnEvent(JsonObject ev, int lg) {
  const char *state = ev["status"]["type"]["state"] | "";
  JsonArray cp = ev["competitions"][0]["competitors"]; if (cp.size() < 2) return;
  int ai = -1, hi = -1;
  for (int i = 0; i < (int)cp.size(); i++) { const char *ha = cp[i]["homeAway"] | ""; if (!strcmp(ha, "away")) ai = i; else if (!strcmp(ha, "home")) hi = i; }
  if (ai < 0 || hi < 0) return;
  for (int t = 0; t < spTN; t++) {
    if (spT[t].lg != lg) continue;
    int tk = -1;
    for (int s = 0; s < 2; s++) { const char *a = cp[s ? hi : ai]["team"]["abbreviation"] | ""; if (!strcasecmp(a, spT[t].ab)) tk = s; }
    if (tk < 0) continue;
    spSeen[t] = true; if (spCN >= 12) continue;
    SpGame &g = spC[spCN++]; memset(&g, 0, sizeof g); g.lg = (uint8_t)lg; g.team = (uint8_t)t; g.tracked = (uint8_t)tk;
    g.state = !strcmp(state, "in") ? 1 : (!strcmp(state, "post") ? 2 : 0);
    g.start = spIso(ev["date"] | "");
    for (int s = 0; s < 2; s++) {
      JsonObject c = cp[s ? hi : ai];
      strlcpy(g.ab[s], c["team"]["abbreviation"] | "?", sizeof g.ab[s]); strlcpy(g.rec[s], c["records"][0]["summary"] | "", sizeof g.rec[s]);
      g.sc[s] = c["score"].isNull() ? -1 : spInt(c["score"]);
      g.col[s] = spLift((uint32_t)strtoul(c["team"]["color"] | "808080", NULL, 16));
    }
    const char *sd = ev["status"]["type"]["shortDetail"] | ""; const char *ck = ev["status"]["displayClock"] | ""; int per = ev["status"]["period"] | 0;
    if (g.state == 2) spUp(g.st, sd[0] ? sd : "Final", sizeof g.st);
    else if (g.state == 1) {
      bool clockOk = ck[0] && strcmp(ck, "0:00") && strcmp(ck, "0.0") && strcmp(ck, "0'");
      if (lg >= 7) { if (strstr(sd, "Half") || !strcmp(sd, "HT")) strcpy(g.clk, "HALF"); else spUp(g.clk, clockOk ? ck : sd, sizeof g.clk); }
      else {
        char L = (lg == 5 || lg == 6) ? 'H' : (lg == 3 ? 'P' : 'Q'); int mp = (lg == 5 || lg == 6) ? 2 : (lg == 3 ? 3 : 4);
        if (per > mp) strcpy(g.st, "OT"); else if (per > 0) snprintf(g.st, sizeof g.st, "%c%d", L, per);
        if (clockOk) spUp(g.clk, ck, sizeof g.clk); else spUp(g.clk, sd, sizeof g.clk);
      }
    }
  }
}
// MLB schedule reply (one team, a few days) -> candidates
static void spMlbParse(JsonDocument &doc, int t) {
  int myId = 0; for (int i = 0; i < 30; i++) if (!strcasecmp(MLBT[i].ab, spT[t].ab)) myId = MLBT[i].id;
  for (JsonObject day : doc["dates"].as<JsonArray>()) for (JsonObject gm : day["games"].as<JsonArray>()) {
    JsonObject tm[2] = {gm["teams"]["away"], gm["teams"]["home"]};
    int id[2] = {tm[0]["team"]["id"] | 0, tm[1]["team"]["id"] | 0};
    int tk = id[1] == myId ? 1 : (id[0] == myId ? 0 : -1); if (tk < 0) continue;
    spSeen[t] = true; if (spCN >= 12) continue;
    const char *dst = gm["status"]["detailedState"] | ""; if (!strncmp(dst, "Postponed", 9) || !strncmp(dst, "Cancel", 6)) continue;
    SpGame &g = spC[spCN++]; memset(&g, 0, sizeof g); g.lg = 0; g.team = (uint8_t)t; g.tracked = (uint8_t)tk; g.start = spIso(gm["gameDate"] | "");
    const char *as = gm["status"]["abstractGameState"] | ""; g.state = !strcmp(as, "Live") ? 1 : (!strcmp(as, "Final") ? 2 : 0);
    for (int s = 0; s < 2; s++) {
      strcpy(g.ab[s], "?"); g.col[s] = 0xA0A0A0;
      for (int i = 0; i < 30; i++) if (MLBT[i].id == id[s]) { strcpy(g.ab[s], MLBT[i].ab); g.col[s] = spLift(MLBT[i].col); }
      if (!tm[s]["leagueRecord"]["wins"].isNull()) snprintf(g.rec[s], sizeof g.rec[s], "%d-%d", (int)(tm[s]["leagueRecord"]["wins"] | 0), (int)(tm[s]["leagueRecord"]["losses"] | 0));
      g.sc[s] = tm[s]["score"].isNull() ? -1 : (int)(tm[s]["score"] | 0);
    }
    if (g.state == 2) strcpy(g.st, "FINAL");
    if (g.state == 1) {
      JsonObject ls = gm["linescore"]; const char *is = ls["inningState"] | "Top"; int inn = ls["currentInning"] | 0;
      snprintf(g.st, sizeof g.st, "%c%d", is[0] == 'B' ? 'B' : (is[0] == 'M' ? 'M' : (is[0] == 'E' ? 'E' : 'T')), inn);
      g.outs = (uint8_t)(ls["outs"] | 0);
      g.bases = (ls["offense"]["first"].isNull() ? 0 : 1) | (ls["offense"]["second"].isNull() ? 0 : 2) | (ls["offense"]["third"].isNull() ? 0 : 4);
    }
  }
}
// pick the best candidate for one of my teams: live, else a game starting within 24 hours, else a game that ended within about 24 hours
static int spBest(int t, time_t now) {
  int best = -1; long bs = -1;
  for (int i = 0; i < spCN; i++) {
    const SpGame &g = spC[i]; if (g.team != t) continue; long dt = (long)(g.start - now), sc;
    if (g.state == 1) sc = 3000000L;
    else if (g.state == 0) { if (dt < -3600L || dt > 86400L) continue; sc = 2000000L - dt; }
    else { if (-dt > 27L * 3600L) continue; sc = 1000000L + dt; }
    if (sc > bs) { bs = sc; best = i; }
  }
  return best;
}
static void spChoose(time_t now) {
  spGN = 0; spLiveCand = false; char *m = spMsg; size_t room = sizeof spMsg; spMsg[0] = 0;
  for (int t = 0; t < spTN; t++) {
    spTLive[t] = false; int b = spBest(t, now); const char *note;
    if (b >= 0) {
      bool dup = false; for (int j = 0; j < spGN; j++) if (spG[j].lg == spC[b].lg && spC[b].start == spG[j].start && !strcmp(spG[j].ab[0], spC[b].ab[0]) && !strcmp(spG[j].ab[1], spC[b].ab[1])) dup = true;
      const SpGame &g = spC[b];
      if (g.state == 1) { spTLive[t] = true; spLiveCand = true; note = "playing now"; }
      else if (g.state == 0) { if (g.start - now < 600) spLiveCand = true; note = "game soon"; }
      else note = "played recently";
      if (!dup && spGN < 4) spG[spGN++] = g;
    } else note = spSeen[t] ? "no game within 24 hours" : "not found in the feed (check the abbreviation)";
    int n = snprintf(m, room, "%s%s %s", t ? "; " : "", spT[t].ab, note); if (n > 0 && (size_t)n < room) { m += n; room -= n; } else break;
  }
}
// ---- stocks: Twelve Data quote reply (one flat object for one symbol, or an object per symbol) ----
static bool spQuoteParse(JsonDocument &doc) {
  spQN = 0; JsonObject root = doc.as<JsonObject>();
  if (!strcmp(root["status"] | "", "error")) return false;
  if (spSymN == 1 && !root["close"].isNull()) { strcpy(spQ[0].sym, spSym[0]); spQ[0].px = atof(root["close"] | "0"); spQ[0].pc = atof(root["percent_change"] | "0"); spQN = 1; return true; }
  for (int i = 0; i < spSymN; i++) {
    JsonObject o = root[spSym[i]]; if (o.isNull() || !strcmp(o["status"] | "", "error") || o["close"].isNull()) continue;
    strcpy(spQ[spQN].sym, spSym[i]); spQ[spQN].px = atof(o["close"] | "0"); spQ[spQN].pc = atof(o["percent_change"] | "0"); spQN++;
  }
  return spQN > 0;
}
// ---- reading one JSON object at a time from a long reply (an ESPN scoreboard is hundreds of KB, but one game is small) ----
class JsonObjStream : public Stream {                      // hands out exactly one {...} from the stream
 public:
  Stream &s; int depth; bool inStr, esc, done;
  JsonObjStream(Stream &src) : s(src), depth(0), inStr(false), esc(false), done(false) {}
  int read() {
    if (done) return -1; int c = s.read(); if (c < 0) { done = true; return -1; }
    if (inStr) { if (esc) esc = false; else if (c == '\\') esc = true; else if (c == '"') inStr = false; }
    else if (c == '"') inStr = true;
    else if (c == '{' || c == '[') depth++;
    else if (c == '}' || c == ']') { depth--; if (depth <= 0) done = true; }
    return c;
  }
  int peek() { return done ? -1 : s.peek(); }
  int available() { return done ? 0 : s.available(); }
  size_t readBytes(char *b, size_t len) { size_t k = 0; while (k < len) { int c = read(); if (c < 0) break; b[k++] = (char)c; } return k; }
  size_t write(uint8_t) { return 0; }
  void flush() {}
};
static bool spSeek(Stream &s, const char *pat) { int k = 0, n = (int)strlen(pat), c; while ((c = s.read()) >= 0) { if (c == pat[k]) { if (++k == n) return true; } else k = (c == pat[0]) ? 1 : 0; } return false; }
static void spEventsFilter(JsonDocument &f) {
  f["date"] = true; f["status"]["type"]["state"] = true; f["status"]["type"]["shortDetail"] = true; f["status"]["displayClock"] = true; f["status"]["period"] = true;
  JsonObject c = f["competitions"][0]["competitors"][0].to<JsonObject>();
  c["homeAway"] = true; c["score"] = true; c["team"]["abbreviation"] = true; c["team"]["color"] = true; c["records"][0]["summary"] = true;
}
static int spEspnScan(Stream &nb, int lg) {                // reads a scoreboard reply, handing each game to spEspnEvent; returns how many games it saw
  int seen = 0;
  if (!spSeek(nb, "\"events\"")) return 0;
  int c; while ((c = nb.read()) >= 0 && c != '[') { if (c == '{' || c == '"') return 0; }
  JsonDocument filter; spEventsFilter(filter);
  while (true) {
    while ((c = nb.peek()) == ',' || c == ' ' || c == '\n' || c == '\r' || c == '\t') nb.read();
    if (c != '{') break;
    JsonObjStream os(nb); JsonDocument doc;
    if (deserializeJson(doc, os, DeserializationOption::Filter(filter)) == DeserializationError::Ok) { spEspnEvent(doc.as<JsonObject>(), lg); seen++; }
    else while (os.read() >= 0) {}
  }
  return seen;
}
// ---- network part: fetching, and the timer that decides when a screen is shown ----
class SpBuf : public Stream {                              // reads the network in 1 KB pieces (much faster than byte by byte) and counts what came in
 public:
  Client &c; uint8_t b[1024]; int i, n; uint32_t total; unsigned long lastRx; bool eof;
  SpBuf(Client &cl) : c(cl), i(0), n(0), total(0), lastRx(millis()), eof(false) {}
  bool fill() {
    if (i < n) return true; if (eof) return false;
    NetFree nf_;                                           // the lock is let go while we wait on the network
    while (true) {
      if (netTaskH && xTaskGetCurrentTaskHandle() == netTaskH) netBeat = millis() | 1;
      int a = c.available();
      if (a > 0) { n = c.read(b, a > (int)sizeof b ? (int)sizeof b : a); i = 0; if (n > 0) { total += (uint32_t)n; lastRx = millis(); return true; } }
      else if (!c.connected()) { eof = true; return false; }
      if (millis() - lastRx > 7000UL) { eof = true; return false; }
      if (total > 2800000UL) { eof = true; return false; }          // safety stop: nothing here should be bigger than this
      delay(2);
    }
  }
  int available() { return (i < n) ? n - i : c.available(); }
  int read() { return fill() ? b[i++] : -1; }
  int peek() { return fill() ? b[i] : -1; }
  size_t readBytes(char *p, size_t len) { size_t k = 0; while (k < len) { int ch = read(); if (ch < 0) break; p[k++] = (char)ch; } return k; }
  size_t write(uint8_t) { return 0; }
  void flush() {}
};
static void spDayStr(time_t t, char *o, bool dash) { struct tm tm; localtime_r(&t, &tm); strftime(o, 12, dash ? "%Y-%m-%d" : "%Y%m%d", &tm); }
static bool spTeamWanted(int t, bool liveOnly) { return !liveOnly || spTLive[t]; }
static bool spSkipped(int t) { return spSkip[t] && (long)(millis() - spSkip[t]) < 0; }
static bool spEspnOne(int lg, int off) {                   // one ESPN scoreboard (today, yesterday or tomorrow) for a league
  char q[80] = "", url[220]; const char *extra = lg == 4 ? "groups=80&limit=400" : ((lg == 5 || lg == 6) ? "groups=50&limit=400" : "");
  if (off) { char d[12]; spDayStr(time(nullptr) + off * 86400L, d, false); snprintf(q, sizeof q, "?dates=%s%s%s", d, *extra ? "&" : "", extra); }
  else if (*extra) snprintf(q, sizeof q, "?%s", extra);
  snprintf(url, sizeof url, "http://site.api.espn.com/apis/site/v2/sports/%s/scoreboard%s", SP_LG[lg].path, q);
  WiFiClient client; HTTPClient http; http.setConnectTimeout(5000); http.setTimeout(8000); http.useHTTP10(true);   // HTTP/1.0: the reply is never chunked, so it can be read straight through
  if (!http.begin(client, url)) return false;
  http.addHeader("Accept", "application/json");
  int code = hGET(http);
  if (code != 200) { dataCount(SVC_OTHER, code > 0, strlen(url) + 60, httpRx(http)); dbg("  %s scores -> HTTP %d\n", SP_LG[lg].tag, code); http.end(); return false; }
  SpBuf nb(http.getStream()); int games = spEspnScan(nb, lg);
  dataCount(SVC_OTHER, true, strlen(url) + 60, nb.total); http.end();
  dbg("  %s scores (%d): %d games, %u bytes\n", SP_LG[lg].tag, off, games, (unsigned)nb.total);
  return true;
}
static bool spMlbOne(int t) {                              // MLB's own feed: one team, yesterday through tomorrow (a few KB)
  int id = 0; for (int i = 0; i < 30; i++) if (!strcasecmp(MLBT[i].ab, spT[t].ab)) id = MLBT[i].id;
  if (!id) return true;
  char d1[12], d2[12], url[260]; time_t now = time(nullptr); spDayStr(now - 86400L, d1, true); spDayStr(now + 86400L, d2, true);
  snprintf(url, sizeof url, "http://statsapi.mlb.com/api/v1/schedule?sportId=1&teamId=%d&startDate=%s&endDate=%s&hydrate=linescore", id, d1, d2);
  WiFiClient client; HTTPClient http; http.setConnectTimeout(5000); http.setTimeout(8000);
  if (!http.begin(client, url)) return false;
  http.addHeader("Accept", "application/json");
  int code = hGET(http);
  if (code != 200) { dataCount(SVC_OTHER, code > 0, strlen(url) + 60, httpRx(http)); dbg("  MLB -> HTTP %d\n", code); http.end(); return false; }
  String body = hStr(http); http.end(); dataCount(SVC_OTHER, true, strlen(url) + 60, body.length());
  JsonDocument filter;
  JsonObject g = filter["dates"][0]["games"][0].to<JsonObject>();
  g["gameDate"] = true; g["status"]["abstractGameState"] = true; g["status"]["detailedState"] = true;
  const char *sd[2] = {"away", "home"};
  for (int s = 0; s < 2; s++) { g["teams"][sd[s]]["score"] = true; g["teams"][sd[s]]["leagueRecord"]["wins"] = true; g["teams"][sd[s]]["leagueRecord"]["losses"] = true; g["teams"][sd[s]]["team"]["id"] = true; }
  g["linescore"]["currentInning"] = true; g["linescore"]["inningState"] = true; g["linescore"]["outs"] = true;
  g["linescore"]["offense"]["first"] = true; g["linescore"]["offense"]["second"] = true; g["linescore"]["offense"]["third"] = true;
  JsonDocument doc;
  if (deserializeJson(doc, body, DeserializationOption::Filter(filter))) return false;
  spMlbParse(doc, t); dbg("  MLB %s: %d games so far\n", spT[t].ab, spCN);
  return true;
}
static bool spLeagueNeeds(int lg, bool liveOnly, time_t now) {   // does a team of this league still lack a usable game?
  for (int t = 0; t < spTN; t++) {
    if (spT[t].lg != lg || !spTeamWanted(t, liveOnly) || spSkipped(t)) continue;
    int b = spBest(t, now); if (b < 0 || (liveOnly && spC[b].state != 1)) return true;
  }
  return false;
}
static bool spFetchSports(bool liveOnly) {
  time_t now = time(nullptr); bool ok = true;
  spCN = 0; memset(spSeen, 0, sizeof spSeen);
  if (liveOnly) for (int i = 0; i < spGN; i++) if (!spTLive[spG[i].team] && spCN < 12) spC[spCN++] = spG[i];   // keep what is already known about the other teams
  for (int t = 0; t < spTN; t++) if (spT[t].lg == 0 && spTeamWanted(t, liveOnly) && !spSkipped(t)) ok &= spMlbOne(t);
  static const int OFF[3] = {0, -1, 1};                    // today first; yesterday and tomorrow only for a team that still has no game
  for (int lg = 1; lg < SP_LGN; lg++)
    for (int k = 0; k < 3 && spLeagueNeeds(lg, liveOnly, now); k++) ok &= spEspnOne(lg, OFF[k]);
  for (int t = 0; t < spTN; t++) {                          // a team with nothing near is left alone for 6 hours (the off-season costs no data)
    if (!spTeamWanted(t, liveOnly) || spSkipped(t)) continue;
    spSkip[t] = spBest(t, now) < 0 ? (millis() + 6UL * 3600UL * 1000UL) | 1UL : 0;
  }
  spChoose(now);
  return ok;
}
static bool spFetchStocks() {
  char url[220]; String syms; for (int i = 0; i < spSymN; i++) { if (i) syms += ","; syms += spSym[i]; }
  bool tls = ESP.getMaxAllocHeap() >= 56000UL;             // keep the key private when there is room for a secure connection; otherwise plain HTTP
  snprintf(url, sizeof url, "%s://api.twelvedata.com/quote?symbol=%s&apikey=%s", tls ? "https" : "http", syms.c_str(), cfg.stKey.c_str());
  HTTPClient http; WiFiClientSecure sc; WiFiClient pc; http.setConnectTimeout(5000); http.setTimeout(8000);
  bool began; if (tls) { sc.setInsecure(); sc.setHandshakeTimeout(8); began = http.begin(sc, url); } else began = http.begin(pc, url);
  if (!began) return false;
  http.addHeader("Accept", "application/json");
  int code = hGET(http);
  if (code != 200) { dataCount(SVC_OTHER, code > 0, strlen(url) + 60, httpRx(http)); dbg("  Stocks -> HTTP %d%s\n", code, tls ? " (secure)" : ""); http.end(); return false; }
  String body = hStr(http); http.end(); dataCount(SVC_OTHER, true, strlen(url) + 60, body.length());
  JsonDocument filter; filter["*"]["close"] = true; filter["*"]["percent_change"] = true; filter["*"]["status"] = true;
  filter["close"] = true; filter["percent_change"] = true; filter["status"] = true; filter["message"] = true;
  JsonDocument doc;
  if (deserializeJson(doc, body, DeserializationOption::Filter(filter))) return false;
  bool ok = spQuoteParse(doc); if (ok) spQAt = time(nullptr);
  dbg("  Stocks: %d quotes%s\n", spQN, tls ? " (secure)" : "");
  return ok;
}

// ---- when to show what ----
#define SP_LIVE_MS 300000UL                                // a live game comes up every 5 minutes
unsigned long spNextSp = 0, spNextSt = 0, spNextLive = 0; uint8_t spForce = 0;
struct SpShow { uint8_t kind; int idx, n; unsigned long until; bool drawn; };   // kind 0 none, 1 scores, 2 stocks
SpShow spShow = {0, 0, 0, 0, false}; uint8_t spPl[4]; int spPlN = 0; uint8_t avPl[12]; int avPlN = 0;   // avPl: the aviation screens in a show (airport number * 4 + screen)
void spResetSched() {                                      // settings or terms changed: start the timers over and drop any screen being shown
  spNextSp = spNextSt = spNextLive = 0; memset(spSkip, 0, sizeof spSkip); spGN = 0; spCN = 0; spMsg[0] = 0; spLiveCand = false;
  if (spShow.kind) { spShow.kind = 0; dma->clearScreen(); lastMode = -1; idleKey[0] = 0; idlePx = -1; planeKey[0] = 0; logSig = -1; idleLast = -1; }
}
#ifdef FW_BIGSIGNS
static int avBigPages();
static void bigAvPage(int code);
#endif
static void spStart(uint8_t kind, int n) {
#ifdef FW_BIGSIGNS
  if (dma->big()) n = kind == 2 ? 1 : (kind == 3 ? avBigPages() : (n + 1) / 2);          // big signs: two sports games at once; airport weather has its own big pages
#endif
  spShow.kind = kind; spShow.idx = 0; spShow.n = n; spShow.until = millis() + (unsigned long)cfg.spDwell * 1000UL; spShow.drawn = false; }
void spTick() {
  if (spShow.kind || WiFi.status() != WL_CONNECTED || time(nullptr) < 1700000000) return;
  if (!spForce && millis() < 30000UL) return;
  bool idle = lastMode == 0, may = cfg.spOver || idle; unsigned long now = millis();
  bool termsSp = (cfg.terms & 16) && spTN > 0, termsSt = (cfg.terms & 32) && cfg.stKey.length() && spSymN > 0;
  if (spForce == 1 && !termsSp) spForce = 0;
  if (spForce == 2 && !termsSt) spForce = 0;
  bool dueSp = termsSp && ((spForce == 1) || (cfg.spEvery > 0 && may && (long)(now - spNextSp) >= 0));
  bool liveOk = (cfg.spLive == 1 && may) || (cfg.spLive == 2 && idle);
  bool dueLv = !dueSp && termsSp && cfg.spEvery > 0 && spLiveCand && liveOk && (long)(now - spNextLive) >= 0;
  bool dueSt = termsSt && ((spForce == 2) || (cfg.stEvery > 0 && may && (long)(now - spNextSt) >= 0));
  if (dueSp || dueLv) {
    bool ok = spFetchSports(!dueSp); unsigned long n2 = millis();
    spNextLive = n2 + SP_LIVE_MS;
    if (dueSp && spForce != 1) spNextSp = n2 + (ok ? (unsigned long)cfg.spEvery * 60000UL : 300000UL);
    if (spForce == 1) spForce = 0;
    spPlN = 0; for (int i = 0; i < spGN; i++) if (dueSp || spG[i].state == 1) spPl[spPlN++] = (uint8_t)i;
    if (spPlN) spStart(1, spPlN);
    return;
  }
  if (dueSt) {
    bool ok = spFetchStocks(); unsigned long n2 = millis();
    if (spForce != 2) spNextSt = n2 + (ok ? (unsigned long)cfg.stEvery * 60000UL : 300000UL);
    if (spForce == 2) spForce = 0;
    if (ok && spQN) spStart(2, (spQN + 2) / 3);
  }
}
// ---- drawing ----
static void spT_(int x, int y, int sz, uint16_t col, const char *s) { dma->setFont(NULL); dma->setTextWrap(false); dma->setTextSize(sz); dma->setTextColor(col); dma->setCursor(x, y); dma->print(s); }
static int spTW(int sz, const char *s) { return (int)strlen(s) * 6 * sz; }
static void spTR(int xr, int y, int sz, uint16_t col, const char *s) { spT_(xr - spTW(sz, s), y, sz, col, s); }
static void spClock(time_t t, char *o, size_t n) { struct tm tm; localtime_r(&t, &tm); int h = tm.tm_hour % 12; if (!h) h = 12; snprintf(o, n, "%d:%02d", h, tm.tm_min); }
static void spTriangle(int x, int y, bool up, uint16_t c) { for (int r = 0; r < 4; r++) { int w = up ? 1 + 2 * r : 7 - 2 * r; dma->drawFastHLine(x + 3 - w / 2, y + r, w, c); } }

static void spDrawGame(const SpGame &g) {
  const int W = dma->width(), b = cfg.border > 0 ? cfg.border : 0, L = b + 2, R = W - b - 2, top = b + 1;
  const bool narrow = W < 150;
  const uint16_t cW = C(255, 255, 255), cG = C(140, 140, 140), cD = C(90, 90, 90), cRed = C(255, 40, 40), cGrn = C(0, 230, 60), cYel = C(255, 210, 0);
  dma->clearScreen();
  // header: league tag, then the state
  spT_(L, top, 1, cG, SP_LG[g.lg].tag); int hx = L + spTW(1, SP_LG[g.lg].tag) + 6;
  if (g.state == 1) { dma->fillRect(hx, top + 2, 4, 4, cRed); spT_(hx + 7, top, 1, cRed, "LIVE"); }
  else if (g.state == 2) spT_(hx, top, 1, cW, g.st[0] ? g.st : "FINAL");
  else {
    time_t now = time(nullptr); struct tm a, c; localtime_r(&g.start, &a); localtime_r(&now, &c);
    bool same = a.tm_yday == c.tm_yday && a.tm_year == c.tm_year;
    spT_(hx, top, 1, cYel, same ? (a.tm_hour >= 17 ? "TONIGHT" : "TODAY") : "TOMORROW");
  }
  const int ys[2] = {top + 10, top + 33};
  int sx = narrow ? R : 112;                                // right edge of the score column
  for (int s = 0; s < 2; s++) {
    int y = ys[s]; bool mine = (s == g.tracked); int big = strlen(g.ab[s]) <= 4 || !narrow;
    dma->fillRect(L, y, 2, 16, hexC(g.col[s]));
    int nsz = strlen(g.ab[s]) > 5 ? 1 : 2; (void)big;
    spT_(L + 5, nsz == 2 ? y : y + 4, nsz, mine ? cW : C(200, 200, 200), g.ab[s]);
    if (g.rec[s][0]) drawMicro(L + 5, y + 18, g.rec[s], cD);
    if (g.state != 0 && g.sc[s] >= 0) {
      char sc[8]; snprintf(sc, sizeof sc, "%d", g.sc[s]);
      bool lose = g.state == 2 && g.sc[1 - s] > g.sc[s];
      spTR(sx, y, 2, lose ? cD : cW, sc);
    }
  }
  if (g.state == 0) {                                       // upcoming: the start time
    char tb[10]; spClock(g.start, tb, sizeof tb); struct tm a; localtime_r(&g.start, &a); const char *ap = a.tm_hour >= 12 ? "PM" : "AM";
    if (narrow) { spTR(R, top + 18, 2, cW, tb); spTR(R, top + 36, 1, cG, ap); }
    else { int tx = R - spTW(2, tb) - 2 - spTW(1, ap); if (tx > 124) tx = 124; spT_(tx, top + 18, 2, cW, tb); spT_(tx + spTW(2, tb) + 2, top + 26, 1, cG, ap); }
    return;
  }
  if (g.state == 2) {                                       // final: a big W, L or T
    if (g.sc[0] < 0 || g.sc[1] < 0) return;
    int mine = g.sc[g.tracked], oth = g.sc[1 - g.tracked];
    char r[2] = {mine > oth ? 'W' : (mine < oth ? 'L' : 'T'), 0}; uint16_t rc = mine > oth ? cGrn : (mine < oth ? cRed : cG);
    if (narrow) { spT_(hx + spTW(1, g.st[0] ? g.st : "FINAL") + 6, top, 1, rc, r); }
    else spT_(138, top + 12, 4, rc, r);
    return;
  }
  if (narrow) {                                             // live on 2 panels: status goes in the header, right side
    char s2[28]; snprintf(s2, sizeof s2, "%s %s", g.st, g.clk);
    if (g.lg == 0) { snprintf(s2, sizeof s2, "%c%s", g.st[0], g.st + 1); spTR(R, top, 1, cW, s2); }
    else spTR(R, top, 1, cW, s2);
    return;
  }
  if (g.lg == 0) {                                          // baseball: diamond, inning and outs
    const char *half = g.st[0] == 'T' ? "TOP" : (g.st[0] == 'B' ? "BOT" : (g.st[0] == 'M' ? "MID" : "END"));
    int cx = 136, cy = top + 32;
    uint16_t on = cYel, off = C(70, 70, 70);
    dma->fillRect(cx - 1, cy - 9, 3, 3, (g.bases & 2) ? on : off);   // second base (top)
    dma->fillRect(cx + 7, cy - 1, 3, 3, (g.bases & 1) ? on : off);    // first base (right)
    dma->fillRect(cx - 9, cy - 1, 3, 3, (g.bases & 4) ? on : off);    // third base (left)
    for (int o = 0; o < 3; o++) dma->fillRect(cx - 7 + o * 7, cy + 12, 4, 4, o < g.outs ? cRed : C(50, 50, 50));
    spT_(152, top + 12, 1, cG, half); spT_(152, top + 24, 2, cW, g.st + 1);
    return;
  }
  if (g.st[0]) { spT_(124, top + 12, 2, cW, g.st); spT_(124, top + 32, 2, cYel, g.clk); }   // basketball, football, hockey: Q3 and the clock
  else spT_(124, top + 22, 2, cYel, g.clk);                                              // soccer: minute
}
static void spDrawStocks(int page) {
  const int W = dma->width(), b = cfg.border > 0 ? cfg.border : 0, L = b + 2, R = W - b - 2, top = b + 1;
  const bool narrow = W < 150;
  const uint16_t cW = C(255, 255, 255), cG = C(140, 140, 140), cUp = C(0, 230, 60), cDn = C(255, 50, 50);
  dma->clearScreen();
  spT_(L, top, 1, cG, "MARKETS");
  if (spQAt > 1700000000) { char tb[10]; spClock(spQAt, tb, sizeof tb); struct tm a; localtime_r(&spQAt, &a); char t2[16]; snprintf(t2, sizeof t2, "%s%s", tb, a.tm_hour >= 12 ? "P" : "A"); spTR(R, top, 1, cG, t2); }
  for (int r = 0; r < 3; r++) {
    int i = page * 3 + r; if (i >= spQN) break;
    int y = top + 9 + r * ((narrow && b >= 2) ? 15 : 17); const SpQ &q = spQ[i];
    uint16_t c = q.pc > 0.004f ? cUp : (q.pc < -0.004f ? cDn : cG);
    char px[12], pc[12], sy[7]; strlcpy(sy, q.sym, narrow ? 5 : 6);
    snprintf(px, sizeof px, q.px >= 10000 ? "%.0f" : (q.px >= 1000 ? "%.1f" : (q.px >= 10 ? "%.2f" : "%.3f")), q.px);
    snprintf(pc, sizeof pc, fabsf(q.pc) >= 10 ? "%+.1f%%" : "%+.2f%%", q.pc);
    spT_(L + 1, y, 2, cW, sy);
    if (narrow) { spT_(L + 54, y, 1, cW, px); spT_(L + 54, y + 8, 1, c, pc); spTriangle(R - 8, y + 5, q.pc >= 0, c); }
    else { spTR(R - 50, y, 2, cW, px); spTriangle(R - 46, y + 5, q.pc >= 0, c); spT_(R - 38, y + 4, 1, c, pc); }
  }
}
static void avDrawPage(int code);
#ifdef FW_BIGSIGNS
static void bigAvPage(int code);
static int avBigPages();
static void bigDrawShow() {                                  // big signs: sports and stocks show two screens at once; airport weather has its own big pages
  if (spShow.kind == 3) { dma->viewFull(); if (spShow.idx < avPlN) bigAvPage(avPl[spShow.idx]); dma->viewLegacy(); return; }
  dma->subBegin();
  for (int part = 0; part < 2; part++) {
    dma->setPart(part);
    int j = spShow.idx * 2 + part;
    if (spShow.kind == 1) { if (j < spPlN) { int k = spPl[j]; if (k < spGN) spDrawGame(spG[k]); } }
    else if (spShow.kind == 2) { if (part * 3 < spQN) spDrawStocks(part); }
    else { if (j < avPlN) avDrawPage(avPl[j]); }
  }
  dma->subEnd();
}
#endif
static bool spShowDraw() {                                  // true while a sports or stock screen owns the panel
  if (!spShow.kind) return false;
  unsigned long now = millis();
  if ((long)(now - spShow.until) >= 0) {
    spShow.idx++;
    if (spShow.idx >= spShow.n) { spShow.kind = 0; dma->clearScreen(); lastMode = -1; idleKey[0] = 0; idlePx = -1; planeKey[0] = 0; logSig = -1; idleLast = -1; return false; }
    spShow.until = now + (unsigned long)cfg.spDwell * 1000UL; spShow.drawn = false;
  }
  if (!spShow.drawn) {
#ifdef FW_BIGSIGNS
    if (dma->big()) bigDrawShow(); else
#endif
    {
      if (spShow.kind == 1) { int k = spPl[spShow.idx]; if (k < spGN) spDrawGame(spG[k]); }
      else if (spShow.kind == 2) spDrawStocks(spShow.idx);
      else avDrawPage(avPl[spShow.idx]);
    }
    spShow.drawn = true;
  }
  return true;
}
// ---- the team picker script (served from flash at /sports.js, so the Settings page itself stays small) ----
static const char SP_JS[] PROGMEM = R"JS(
(function(){
var TAG=['MLB','NFL','NBA','NHL','NCAAF','NCAAM','NCAAW','EPL','MLS','LIGA','BUND','SERIE','L1','UCL','MX'];
var NAME=['MLB','NFL','NBA','NHL','College football','College basketball (men)','College basketball (women)','Premier League','MLS','La Liga','Bundesliga','Serie A','Ligue 1','Champions League','Liga MX'];
var PATH=['','football/nfl','basketball/nba','hockey/nhl','football/college-football','basketball/mens-college-basketball','basketball/womens-college-basketball','soccer/eng.1','soccer/usa.1','soccer/esp.1','soccer/ger.1','soccer/ita.1','soccer/fra.1','soccer/uefa.champions','soccer/mex.1'];
var B=[
'ARI Arizona Diamondbacks,ATL Atlanta Braves,BAL Baltimore Orioles,BOS Boston Red Sox,CHC Chicago Cubs,CWS Chicago White Sox,CIN Cincinnati Reds,CLE Cleveland Guardians,COL Colorado Rockies,DET Detroit Tigers,HOU Houston Astros,KC Kansas City Royals,LAA Los Angeles Angels,LAD Los Angeles Dodgers,MIA Miami Marlins,MIL Milwaukee Brewers,MIN Minnesota Twins,NYM New York Mets,NYY New York Yankees,ATH Athletics,PHI Philadelphia Phillies,PIT Pittsburgh Pirates,SD San Diego Padres,SF San Francisco Giants,SEA Seattle Mariners,STL St. Louis Cardinals,TB Tampa Bay Rays,TEX Texas Rangers,TOR Toronto Blue Jays,WSH Washington Nationals',
'ARI Cardinals,ATL Falcons,BAL Ravens,BUF Bills,CAR Panthers,CHI Bears,CIN Bengals,CLE Browns,DAL Cowboys,DEN Broncos,DET Lions,GB Packers,HOU Texans,IND Colts,JAX Jaguars,KC Chiefs,LV Raiders,LAC Chargers,LAR Rams,MIA Dolphins,MIN Vikings,NE Patriots,NO Saints,NYG Giants,NYJ Jets,PHI Eagles,PIT Steelers,SF 49ers,SEA Seahawks,TB Buccaneers,TEN Titans,WSH Commanders',
'ATL Hawks,BOS Celtics,BKN Nets,CHA Hornets,CHI Bulls,CLE Cavaliers,DAL Mavericks,DEN Nuggets,DET Pistons,GS Warriors,HOU Rockets,IND Pacers,LAC Clippers,LAL Lakers,MEM Grizzlies,MIA Heat,MIL Bucks,MIN Timberwolves,NO Pelicans,NY Knicks,OKC Thunder,ORL Magic,PHI 76ers,PHX Suns,POR Trail Blazers,SAC Kings,SA Spurs,TOR Raptors,UTAH Jazz,WSH Wizards',
'ANA Ducks,BOS Bruins,BUF Sabres,CGY Flames,CAR Hurricanes,CHI Blackhawks,COL Avalanche,CBJ Blue Jackets,DAL Stars,DET Red Wings,EDM Oilers,FLA Panthers,LA Kings,MIN Wild,MTL Canadiens,NSH Predators,NJ Devils,NYI Islanders,NYR Rangers,OTT Senators,PHI Flyers,PIT Penguins,SJ Sharks,SEA Kraken,STL Blues,TB Lightning,TOR Maple Leafs,UTAH Mammoth,VAN Canucks,VGK Golden Knights,WPG Jets,WSH Capitals'];
var h=document.getElementById('spt'),L=document.getElementById('spL'),S=document.getElementById('spS'),A=document.getElementById('spA'),C=document.getElementById('spC'),M=document.getElementById('spM');
if(!h||!L)return;
var cur=[];
(h.value||'').split(';').forEach(function(t){var p=t.split(':');if(p.length==2&&TAG[+p[0]])cur.push([+p[0],p[1]]);});
function save(){h.value=cur.map(function(x){return x[0]+':'+x[1];}).join(';');}
function draw(){C.innerHTML='';cur.forEach(function(x,i){var s=document.createElement('span');s.style.cssText='display:inline-block;background:#eef;border:1px solid #99c;border-radius:12px;padding:.2em .7em;margin:.2em .3em .2em 0';s.textContent=TAG[x[0]]+' '+x[1]+'  \u2715';s.style.cursor='pointer';s.onclick=function(){cur.splice(i,1);save();draw();};C.appendChild(s);});save();}
L.innerHTML='';NAME.forEach(function(n,i){var o=document.createElement('option');o.value=i;o.textContent=n;L.appendChild(o);});
function fill(list){S.innerHTML='';var o=document.createElement('option');o.value='';o.textContent=list.length?'Pick a team...':'(type the abbreviation below)';S.appendChild(o);list.forEach(function(t){var q=document.createElement('option');q.value=t[0];q.textContent=t[0]+'  '+t[1];S.appendChild(q);});}
function load(){var i=+L.value;M.textContent='';if(i<4){var a=B[i].split(',').map(function(s){var k=s.indexOf(' ');return [s.slice(0,k),s.slice(k+1)];});fill(a);return;}
fill([]);M.textContent='Loading the team list...';
fetch('http://site.api.espn.com/apis/site/v2/sports/'+PATH[i]+'/teams?limit=500').then(function(r){return r.json();}).then(function(j){var t=((((j.sports||[])[0]||{}).leagues||[])[0]||{}).teams||[];var a=t.map(function(x){return [x.team.abbreviation,x.team.displayName];}).sort(function(p,q){return p[1]<q[1]?-1:1;});fill(a);M.textContent=a.length?'':'No list came back. Type the abbreviation below.';}).catch(function(){M.textContent='Could not load the list (your browser may block it). Type the abbreviation below.';});}
function add(ab){ab=(ab||'').toUpperCase().replace(/[^A-Z0-9]/g,'');if(!ab)return;if(cur.length>=4){M.textContent='Up to 4 teams.';return;}var l=+L.value;for(var i=0;i<cur.length;i++)if(cur[i][0]==l&&cur[i][1]==ab)return;cur.push([l,ab]);draw();}
L.onchange=load;S.onchange=function(){if(S.value){add(S.value);S.value='';}};
document.getElementById('spAdd').onclick=function(){add(A.value);A.value='';};
draw();load();
})();
)JS";

// ======== aviation weather screens (build s): METAR, TAF, runway winds and sunrise/sunset from NOAA's Aviation Weather Center ========
AvApt av[3]; int avN = 0; char avMsg[110] = ""; bool avTls = false, avForce = false; unsigned long avNext = 0; bool infoHave[3] = {false, false, false}, infoShown = false; unsigned long infoDue_[3] = {0, 0, 0}; uint8_t infoRot = 0; int infoMsgId = -1;

void avParseIds() {                                         // cfg.avIds = "KMCI;KOJC" -> av[].id
  avN = 0; memset(av, 0, sizeof av); const char *s = cfg.avIds.c_str();
  while (*s && avN < 3) {
    char b[5]; int n = 0;
    while (*s && *s != ';' && *s != ',' && *s != ' ') { char ch = *s++; if (ch >= 'a' && ch <= 'z') ch -= 32; if (((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')) && n < 4) b[n++] = ch; }
    b[n] = 0; while (*s == ';' || *s == ',' || *s == ' ') s++;
    if (n >= 3) { bool dupe = false; if (n == 3) { char kb[5] = {'K', b[0], b[1], b[2], 0}; for (int q = 0; q < avN; q++) if (!strcmp(av[q].id, kb)) dupe = true; } else for (int q = 0; q < avN; q++) if (!strcmp(av[q].id, b)) dupe = true; if (dupe) continue; if (n == 3) { b[4] = 0; for (int k = 3; k > 0; k--) b[k] = b[k - 1]; b[0] = 'K'; b[4] = 0; n = 4; } strcpy(av[avN++].id, b); }   // US airports are often typed without the K (MCI -> KMCI)
  }
  cfg.avIds = ""; for (int i = 0; i < avN; i++) { if (i) cfg.avIds += ";"; cfg.avIds += av[i].id; }
}
static int avFind(const char *id) { for (int i = 0; i < avN; i++) if (!strcasecmp(av[i].id, id)) return i; return -1; }
static void avFillMetar(AvApt &a, JsonObject o) {
  a.ok = true; a.obs = (time_t)(o["obsTime"] | 0L);
  a.temp = o["temp"] | NAN; a.dewp = o["dewp"] | NAN; a.altim = o["altim"] | NAN;
  JsonVariantConst w = o["wdir"]; a.vrb = w.is<const char *>(); a.wdir = a.vrb ? -1 : (int)(w | 0);
  a.wspd = o["wspd"] | 0; a.wgst = o["wgst"] | 0;
  JsonVariantConst v = o["visib"]; a.visPlus = false;
  if (v.is<const char *>()) { const char *s = v.as<const char *>(); a.visib = atof(s); a.visPlus = strchr(s, '+') != NULL; } else a.visib = v.isNull() ? -1.0f : v.as<float>();
  strlcpy(a.cat, o["fltCat"] | "", sizeof a.cat);
  a.nCloud = 0; for (JsonObject c : o["clouds"].as<JsonArray>()) { if (a.nCloud >= 3) break; strlcpy(a.cloud[a.nCloud], c["cover"] | "", 4); a.cloudBase[a.nCloud] = c["base"] | 0; a.nCloud++; }
  if (!isnan(o["lat"] | NAN)) { a.lat = o["lat"] | 0.0f; a.lon = o["lon"] | 0.0f; }
}
static void avFillTaf(AvApt &a, JsonObject o, time_t now) {
  a.tn = 0;
  for (JsonObject f : o["fcsts"].as<JsonArray>()) {
    if (a.tn >= 4) break;
    const char *ch = f["fcstChange"] | ""; if (!strcmp(ch, "TEMPO") || !strcmp(ch, "PROB")) continue;
    time_t to = (time_t)(f["timeTo"] | 0L); if (to && to <= now) continue;
    AvTaf &t = a.tf[a.tn++]; memset(&t, 0, sizeof t);
    t.from = (time_t)(f["timeFrom"] | 0L); t.to = to;
    JsonVariantConst w = f["wdir"]; t.vrb = w.is<const char *>(); t.wdir = t.vrb ? -1 : (int)(w | 0); t.wspd = f["wspd"] | 0; t.wgst = f["wgst"] | 0;
    JsonVariantConst v = f["visib"];
    if (v.is<const char *>()) { const char *s = v.as<const char *>(); t.vis = atof(s); t.visPlus = strchr(s, '+') != NULL; } else t.vis = v.isNull() ? -1.0f : v.as<float>();
    t.base = 0; strcpy(t.cov, "CLR");
    for (JsonObject c : f["clouds"].as<JsonArray>()) { const char *cv = c["cover"] | ""; int b = c["base"] | 0; if (!strcmp(cv, "BKN") || !strcmp(cv, "OVC") || !strcmp(cv, "VV")) { strlcpy(t.cov, cv, 4); t.base = b; break; } if (!strcmp(t.cov, "CLR")) { strlcpy(t.cov, cv, 4); t.base = b; } }
  }
}
static void avFillAirport(AvApt &a, JsonObject o) {
  if (!a.lat && !a.lon) { a.lat = o["lat"] | 0.0f; a.lon = o["lon"] | 0.0f; }
  a.rn = 0;
  for (JsonObject r : o["runways"].as<JsonArray>()) {
    if (a.rn >= 4) break; const char *id = r["id"] | ""; const char *sl = strchr(id, '/'); if (!sl) continue;
    AvRwy &w = a.rw[a.rn]; memset(&w, 0, sizeof w);
    size_t n1 = sl - id; if (n1 >= sizeof w.a) continue; memcpy(w.a, id, n1); w.a[n1] = 0; strlcpy(w.b, sl + 1, sizeof w.b);
    w.ha = atoi(w.a) * 10; w.hb = atoi(w.b) * 10; if (w.ha <= 0 || w.hb <= 0) continue;
    const char *dm = r["dimension"] | ""; w.len = atoi(dm);
    a.rn++;
  }
  a.rwOk = a.rn > 0; a.rwAt = time(nullptr);
}
// the flight category from visibility (statute miles) and ceiling (feet): used when a TAF period has none
static const char *avCatOf(float vis, int ceil) {
  if ((vis >= 0 && vis < 1) || (ceil > 0 && ceil < 500)) return "LIFR";
  if ((vis >= 0 && vis < 3) || (ceil > 0 && ceil < 1000)) return "IFR";
  if ((vis >= 0 && vis <= 5) || (ceil > 0 && ceil <= 3000)) return "MVFR";
  return "VFR";
}
static void avSky(const AvApt &a, char *o, size_t n) {      // lowest ceiling (broken or overcast), else the lowest layer, else clear
  int pick = -1; for (int i = 0; i < a.nCloud; i++) if (!strcmp(a.cloud[i], "BKN") || !strcmp(a.cloud[i], "OVC") || !strcmp(a.cloud[i], "VV")) { pick = i; break; }
  if (pick < 0 && a.nCloud) pick = 0;
  if (pick < 0 || !strcmp(a.cloud[pick], "CLR") || !strcmp(a.cloud[pick], "SKC") || !strcmp(a.cloud[pick], "CAVOK")) snprintf(o, n, "CLR"); else snprintf(o, n, "%s%03d", a.cloud[pick], a.cloudBase[pick] / 100);
}
static int avCeil(const AvApt &a) { for (int i = 0; i < a.nCloud; i++) if (!strcmp(a.cloud[i], "BKN") || !strcmp(a.cloud[i], "OVC") || !strcmp(a.cloud[i], "VV")) return a.cloudBase[i]; return 0; }
static void avWind(bool vrb, int dir, int spd, int gst, char *o, size_t n, bool kt) {
  if (spd <= 0) { snprintf(o, n, "CALM"); return; }
  char d[5]; if (vrb || dir < 0) snprintf(d, sizeof d, "VRB"); else snprintf(d, sizeof d, "%03d", dir);
  if (gst > spd) snprintf(o, n, "%s/%02dG%02d%s", d, spd, gst, kt ? "KT" : ""); else snprintf(o, n, "%s/%02d%s", d, spd, kt ? "KT" : "");
}
static void avVis(float vis, bool plus, char *o, size_t n) {
  if (vis < 0) { snprintf(o, n, "--"); return; }
  const char *pl = plus ? "+" : "";
  if (cfg.units == 1) { float k = vis * 1.609f; if (k < 10) snprintf(o, n, "%.1f%sKM", k, pl); else snprintf(o, n, "%.0f%sKM", k, pl); }
  else if (vis == (int)vis) snprintf(o, n, "%d%sSM", (int)vis, pl);
  else if (vis > 0.2f && vis < 0.3f) snprintf(o, n, "1/4SM");
  else if (vis > 0.45f && vis < 0.55f) snprintf(o, n, "1/2SM");
  else if (vis > 0.7f && vis < 0.8f) snprintf(o, n, "3/4SM");
  else snprintf(o, n, "%.1f%sSM", vis, pl);
}
// runway wind components: the end with the better headwind wins. Wind direction is true and runway numbers are magnetic, so this is approximate (a few degrees)
static void avRunwayWind(const AvApt &a, const AvRwy &r, bool &endB, int &head, int &cross) {
  float s = a.wspd > a.wgst ? a.wspd : a.wgst; float d1 = (a.wdir - r.ha) * 0.0174533f, d2 = (a.wdir - r.hb) * 0.0174533f;
  float h1 = s * cosf(d1), h2 = s * cosf(d2); endB = h2 > h1; float dd = endB ? d2 : d1;
  head = (int)lroundf(endB ? h2 : h1); cross = (int)lroundf(fabsf(s * sinf(dd)));
}
// ---- sun: NOAA's sunrise equation. Returns UTC times for the local day of t; false when the sun does not rise or set that day (polar) ----
static bool avSunAt(double lat, double lon, time_t noon, double h0, time_t &rise, time_t &set) {
  double jd = noon / 86400.0 + 2440587.5, n = ceil(jd - 2451545.0 + 0.0008), js = n - lon / 360.0;
  double M = fmod(357.5291 + 0.98560028 * js, 360.0), Mr = M * M_PI / 180.0;
  double C = 1.9148 * sin(Mr) + 0.02 * sin(2 * Mr) + 0.0003 * sin(3 * Mr), lam = fmod(M + C + 180.0 + 102.9372, 360.0), lr = lam * M_PI / 180.0;
  double jt = 2451545.0 + js + 0.0053 * sin(Mr) - 0.0069 * sin(2 * lr), sd = sin(lr) * sin(23.4397 * M_PI / 180.0), cd = cos(asin(sd));
  double la = lat * M_PI / 180.0, cw = (sin(h0 * M_PI / 180.0) - sin(la) * sd) / (cos(la) * cd);
  if (cw < -1 || cw > 1) return false;
  double w = acos(cw) * 180.0 / M_PI;
  rise = (time_t)llround((jt - w / 360.0 - 2440587.5) * 86400.0); set = (time_t)llround((jt + w / 360.0 - 2440587.5) * 86400.0);
  return true;
}
static void avSunDay(const AvApt &a, time_t now, bool &ok, time_t &sr, time_t &ss, time_t &cr, time_t &cs) {
  struct tm t; localtime_r(&now, &t); t.tm_hour = 12; t.tm_min = 0; t.tm_sec = 0; time_t noon = mktime(&t);
  double lat = (a.lat || a.lon) ? a.lat : cfg.lat, lon = (a.lat || a.lon) ? a.lon : cfg.lon;
  ok = avSunAt(lat, lon, noon, -0.833, sr, ss) && avSunAt(lat, lon, noon, -6.0, cr, cs);
}
void avReset() { avNext = 0; avForce = false; avMsg[0] = 0; memset(infoHave, 0, sizeof infoHave); infoShown = false; infoMsgId = -1; infoRot = 0; }
static bool avGet(const char *path, JsonDocument &filter, JsonDocument &doc) {
  for (int pass = 0; pass < 2; pass++) {
    bool tls = avTls;
    if (tls && ESP.getMaxAllocHeap() < 56000UL) { snprintf(avMsg, sizeof avMsg, "needs a secure connection and memory is too low (%u)", (unsigned)ESP.getMaxAllocHeap()); return false; }
    char url[200]; snprintf(url, sizeof url, "%s://aviationweather.gov%s", tls ? "https" : "http", path);
    HTTPClient http; WiFiClientSecure sc; WiFiClient pc; http.setConnectTimeout(5000); http.setTimeout(8000); http.useHTTP10(true);
    bool began; if (tls) { sc.setInsecure(); sc.setHandshakeTimeout(8); began = http.begin(sc, url); } else began = http.begin(pc, url);
    if (!began) { snprintf(avMsg, sizeof avMsg, "could not start the request"); return false; }
    http.addHeader("Accept", "application/json");
    int code = hGET(http);
    if ((code == 301 || code == 302 || code == 307 || code == 308) && !tls) { http.end(); avTls = true; dbg("  aviation: switching to a secure connection\n"); continue; }
    if (code != 200 && code != 204) { dataCount(SVC_OTHER, code > 0, strlen(url) + 60, httpRx(http)); snprintf(avMsg, sizeof avMsg, "NOAA answered HTTP %d", code); dbg("  aviation -> HTTP %d\n", code); http.end(); return false; }
    SpBuf nb(http.getStream());
    DeserializationError er = code == 204 ? DeserializationError::EmptyInput : deserializeJson(doc, nb, DeserializationOption::Filter(filter));
    dataCount(SVC_OTHER, true, strlen(url) + 60, nb.total); http.end();
    dbg("  aviation %s: %u bytes%s\n", path, (unsigned)nb.total, tls ? " (secure)" : "");
    if (er) { snprintf(avMsg, sizeof avMsg, er == DeserializationError::EmptyInput ? "NOAA had no report for these airports" : "reply not understood (%s)", er.c_str()); return false; }
    return true;
  }
  return false;
}
static String avIdList() { String s; for (int i = 0; i < avN; i++) { if (i) s += ","; s += av[i].id; } return s; }
static bool avFetchAll() {
  time_t now = time(nullptr); avMsg[0] = 0; char path[140]; String ids = avIdList(); bool any = false;
  {
    JsonDocument f, d; JsonObject o = f[0].to<JsonObject>();
    o["icaoId"] = true; o["obsTime"] = true; o["temp"] = true; o["dewp"] = true; o["altim"] = true; o["wdir"] = true; o["wspd"] = true; o["wgst"] = true; o["visib"] = true; o["fltCat"] = true; o["lat"] = true; o["lon"] = true;
    o["clouds"][0]["cover"] = true; o["clouds"][0]["base"] = true;
    snprintf(path, sizeof path, "/api/data/metar?ids=%s&format=json", ids.c_str());
    for (int i = 0; i < avN; i++) av[i].ok = false;
    if (!avGet(path, f, d)) return false;
    for (JsonObject m : d.as<JsonArray>()) { int i = avFind(m["icaoId"] | ""); if (i >= 0) { avFillMetar(av[i], m); any = true; } }
    if (!any) { snprintf(avMsg, sizeof avMsg, "no METAR found for %s (check the ICAO codes)", ids.c_str()); return false; }
  }
  if (cfg.avModes & 2) {
    JsonDocument f, d; JsonObject o = f[0].to<JsonObject>(); o["icaoId"] = true;
    JsonObject p = o["fcsts"][0].to<JsonObject>(); p["timeFrom"] = true; p["timeTo"] = true; p["fcstChange"] = true; p["wdir"] = true; p["wspd"] = true; p["wgst"] = true; p["visib"] = true; p["clouds"][0]["cover"] = true; p["clouds"][0]["base"] = true;
    snprintf(path, sizeof path, "/api/data/taf?ids=%s&format=json", ids.c_str());
    for (int i = 0; i < avN; i++) av[i].tn = 0;
    if (avGet(path, f, d)) for (JsonObject t : d.as<JsonArray>()) { int i = avFind(t["icaoId"] | ""); if (i >= 0) avFillTaf(av[i], t, now); }
  }
  bool needRw = false; for (int i = 0; i < avN; i++) if (av[i].ok && (!av[i].rwOk || now - av[i].rwAt > 86400L)) needRw = true;
  if ((cfg.avModes & 4) && needRw) {
    JsonDocument f, d; JsonObject o = f[0].to<JsonObject>(); o["icaoId"] = true; o["lat"] = true; o["lon"] = true; o["runways"][0]["id"] = true; o["runways"][0]["dimension"] = true;
    snprintf(path, sizeof path, "/api/data/airport?ids=%s&format=json", ids.c_str());
    if (avGet(path, f, d)) for (JsonObject a : d.as<JsonArray>()) { int i = avFind(a["icaoId"] | ""); if (i >= 0) avFillAirport(av[i], a); }
  }
  return true;
}
void avTick() {
  if (spShow.kind || WiFi.status() != WL_CONNECTED || time(nullptr) < 1700000000) return;
  if (!avForce && millis() < 30000UL) return;
  bool idle = lastMode == 0, may = cfg.spOver || idle; unsigned long now = millis();
  bool terms = (cfg.terms & 64) && avN > 0 && (cfg.avModes & 15);
  if (avForce && !terms) avForce = false;
  if (!terms || !(avForce || (cfg.avEvery > 0 && may && (long)(now - avNext) >= 0))) return;
  bool ok = avFetchAll(); bool wasForce = avForce; avForce = false;
  avNext = millis() + (ok ? (unsigned long)cfg.avEvery * 60000UL : 300000UL);
  if (wasForce && cfg.avEvery == 0) avNext = 0;
  if (!ok) return;
  avPlN = 0;
  for (int i = 0; i < avN; i++) if (av[i].ok) for (int m = 0; m < 4; m++) if ((cfg.avModes & (1 << m)) && avPlN < 12) {
    if (m == 1 && !av[i].tn) continue; if (m == 2 && !av[i].rwOk) continue;
    avPl[avPlN++] = (uint8_t)(i * 4 + m);
  }
  if (avPlN) spStart(3, avPlN); else snprintf(avMsg, sizeof avMsg, "nothing to show yet for the screens you ticked");
}
// ---- aviation drawing ----
static uint16_t avCatCol(const char *c) { return !strcmp(c, "VFR") ? C(0, 200, 50) : (!strcmp(c, "MVFR") ? C(60, 130, 255) : (!strcmp(c, "IFR") ? C(255, 50, 50) : (!strcmp(c, "LIFR") ? C(255, 60, 255) : C(120, 120, 120)))); }
static void avHdr(const AvApt &a, const char *tag, const char *tag2, int L, int R, int top, const char *chip) {
  spT_(L, top, 2, C(255, 255, 255), a.id);
  if (chip && chip[0]) {
    if (dma->width() < 150) { int x = L + 4 * 12 + 4, w = (int)strlen(chip) * 6 + 3; dma->fillRect(x, top + 3, w, 9, avCatCol(chip)); spT_(x + 2, top + 4, 1, C(0, 0, 0), chip); }   // 2 panels: a smaller chip, so it does not run into the tag and time
    else { int x = L + 4 * 12 + 8, w = (int)strlen(chip) * 12 + 4; dma->fillRect(x, top, w, 16, avCatCol(chip)); spT_(x + 2, top, 2, C(0, 0, 0), chip); }
  }
  if (tag) spTR(R, top, 1, C(140, 140, 140), tag);
  if (tag2) spTR(R, top + 9, 1, C(140, 140, 140), tag2);
}
static void avClockStr(time_t t, char *o, size_t n) { char b[10]; spClock(t, b, sizeof b); struct tm a; localtime_r(&t, &a); snprintf(o, n, "%s%s", b, a.tm_hour >= 12 ? "P" : "A"); }
static void avDrawMetar(const AvApt &a, int L, int R, int top, bool narrow) {
  char t1[24], t2[24], t3[32], sk[12], vs[14]; avClockStr(a.obs, t2, sizeof t2);
  const char *cat = a.cat[0] ? a.cat : avCatOf(a.visib, avCeil(a));
  avHdr(a, "METAR", t2, L, R, top, cat);
  avWind(a.vrb, a.wdir, a.wspd, a.wgst, t1, sizeof t1, !narrow); spT_(L, top + 19, 2, C(127, 178, 255), t1);
  avSky(a, sk, sizeof sk); avVis(a.visib, a.visPlus, vs, sizeof vs);
  snprintf(t2, sizeof t2, "VIS %s  %s", vs, sk); spT_(L, top + 39, 1, C(95, 220, 120), t2);
  char tp[10] = "--", dp[10] = "--", al[12] = "--";
  if (!isnan(a.temp)) snprintf(tp, sizeof tp, "%d%s", (int)lroundf(cfg.units == 1 ? a.temp : a.temp * 1.8f + 32), cfg.units == 1 ? "C" : "F");
  if (!isnan(a.dewp)) snprintf(dp, sizeof dp, "%d%s", (int)lroundf(cfg.units == 1 ? a.dewp : a.dewp * 1.8f + 32), cfg.units == 1 ? "C" : "F");
  if (!isnan(a.altim)) { if (cfg.units == 1) snprintf(al, sizeof al, "%dHPA", (int)lroundf(a.altim)); else snprintf(al, sizeof al, "%.2f", a.altim * 0.02953f); }
  if (narrow) snprintf(t3, sizeof t3, "T%s D%s %s", tp, dp, al); else snprintf(t3, sizeof t3, "T %s D %s  A %s", tp, dp, al);
  spT_(L, top + 49, 1, C(255, 160, 64), t3);
}
static void avDrawTaf(const AvApt &a, int L, int R, int top, bool narrow) {
  char tg[12] = "TAF"; avHdr(a, "TAF", NULL, L, R, top, NULL);
  for (int i = 0; i < a.tn && i < 4; i++) {
    const AvTaf &t = a.tf[i]; int y = top + 18 + i * 10;
    char w[16], vs[12], sk[12], ln[40], h1[6], h2[6]; struct tm g1, g2; time_t f = t.from ? t.from : time(nullptr), e = t.to ? t.to : f; gmtime_r(&f, &g1); gmtime_r(&e, &g2);
    avWind(t.vrb, t.wdir, t.wspd, t.wgst, w, sizeof w, false);
    if (!strcmp(t.cov, "CLR") || !t.base) snprintf(sk, sizeof sk, "CLR"); else snprintf(sk, sizeof sk, "%s%03d", t.cov, t.base / 100);
    avVis(t.vis, t.visPlus, vs, sizeof vs); snprintf(h1, sizeof h1, "%02d", g1.tm_hour); snprintf(h2, sizeof h2, "%02d", g2.tm_hour);
    if (narrow) snprintf(ln, sizeof ln, "%sZ %s %s", h1, w, sk); else snprintf(ln, sizeof ln, "%s-%sZ %s %s %s", h1, h2, w, vs, sk);
    int ceil = (!strcmp(t.cov, "BKN") || !strcmp(t.cov, "OVC") || !strcmp(t.cov, "VV")) ? t.base : 0;
    dma->fillRect(L, y + 1, 4, 5, avCatCol(avCatOf(t.vis, ceil)));
    { int mx = (R - (L + 7)) / 6;                            // never run past the right edge: shorten the line step by step
      if ((int)strlen(ln) > mx) { char *z = strchr(ln, 'Z'); if (z) memmove(z, z + 1, strlen(z)); }              // 1. drop the Z after the hour
      if ((int)strlen(ln) > mx) { char *p = strstr(ln, "SCT0"); if (!p) p = strstr(ln, "BKN0"); if (!p) p = strstr(ln, "OVC0"); if (!p) p = strstr(ln, "FEW0"); if (!p) p = strstr(ln, "VV0"); if (p) { char *q = p + (p[0] == 'V' ? 2 : 3); memmove(q, q + 1, strlen(q)); } }   // 2. SCT013 -> SCT13
      if ((int)strlen(ln) > mx) ln[mx] = 0; }                                                                          // 3. cut
    spT_(L + 7, y, 1, C(230, 230, 230), ln);
  }
  (void)tg;
}
static void avDrawRwy(const AvApt &a, int L, int R, int top, bool narrow) {
  char w[16]; avWind(a.vrb, a.wdir, a.wspd, a.wgst, w, sizeof w, true); avHdr(a, "RUNWAYS", w, L, R, top, NULL);
  if (a.wspd <= 0 || a.vrb || a.wdir < 0) { spT_(L, top + 26, 2, C(95, 220, 120), a.wspd <= 0 ? "CALM WIND" : "VARIABLE"); return; }
  int n = a.rn < ((cfg.border >= 2) ? 2 : 3) ? a.rn : ((cfg.border >= 2) ? 2 : 3);
  int order[4] = {0, 1, 2, 3};                              // longest runways first
  for (int i = 0; i < a.rn; i++) for (int j = i + 1; j < a.rn; j++) if (a.rw[order[j]].len > a.rw[order[i]].len) { int t = order[i]; order[i] = order[j]; order[j] = t; }
  for (int k = 0; k < n; k++) {
    const AvRwy &r = a.rw[order[k]]; bool eb; int hd, cr; avRunwayWind(a, r, eb, hd, cr);
    int y = top + 16 + k * 15; const char *id = eb ? r.b : r.a; char ln[32];
    uint16_t c = cr > 15 ? C(255, 50, 50) : (cr > 10 ? C(255, 210, 0) : C(95, 220, 120));
    spT_(L, y, 2, C(255, 255, 255), id); int x = L + (int)strlen(id) * 12 + 6;
    if (narrow) snprintf(ln, sizeof ln, "H%d X%dKT", hd, cr); else snprintf(ln, sizeof ln, "H %d  X %dKT  %dFT", hd, cr, cfg.units == 1 ? (int)(r.len * 0.3048f) : r.len);
    if (cfg.units == 1 && !narrow) snprintf(ln, sizeof ln, "H %d  X %dKT  %dM", hd, cr, (int)(r.len * 0.3048f));
    spT_(x, y + 4, 1, c, ln);
  }
}
static void avDrawSun(const AvApt &a, int L, int R, int top, bool narrow) {
  avHdr(a, "SUN", NULL, L, R, top, NULL);
  bool ok; time_t sr, ss, cr, cs, now = time(nullptr); avSunDay(a, now, ok, sr, ss, cr, cs);
  if (!ok) { spT_(L, top + 26, 2, C(255, 210, 0), "NO SUN CYCLE"); return; }
  char b[12], b2[12]; avClockStr(sr, b, sizeof b); avClockStr(ss, b2, sizeof b2);
  int sz = (narrow && (strlen(b) > 5 || strlen(b2) > 5 || cfg.border >= 3)) ? 1 : 2;     // 2 panels and a long time such as 10:05A: smaller digits so they do not collide
  int w2 = spTW(sz, b2) > 36 ? spTW(sz, b2) : 36;           // 36 = the width of the word SUNSET
  int x2 = narrow ? R - w2 : 100; if (!narrow && x2 + w2 > R) x2 = R - w2;
  spT_(L, top + 18, 1, C(154, 154, 154), "SUNRISE"); spT_(L, top + 27, sz, C(255, 160, 64), b);
  spT_(x2, top + 18, 1, C(154, 154, 154), "SUNSET"); spT_(x2, top + 27, sz, C(138, 125, 255), b2);
  char c1[10], c2[10], ln[40]; avClockStr(cr, c1, sizeof c1); avClockStr(cs, c2, sizeof c2);
  snprintf(ln, sizeof ln, narrow ? "CIVIL %s-%s" : "CIVIL %s - %s", c1, c2); if (cfg.border < 2) spT_(L, top + 45, 1, C(154, 154, 154), ln);   // a thick border leaves no room for this line
  long d; const char *lab;
  if (now < cr) { d = cr - now; lab = "LIGHT IN"; } else if (now < cs) { d = cs - now; lab = "DARK IN"; } else { d = cr + 86400L - now; lab = "LIGHT IN"; }
  snprintf(ln, sizeof ln, "%s %ldH%02ldM", lab, d / 3600, (d % 3600) / 60); spT_(L, cfg.border < 2 ? top + 53 : top + 46, 1, C(255, 210, 60), ln);
}
#ifdef FW_BIGSIGNS
// ---- big signs: airport weather laid out for the whole sign ----
// 4 panels (256 x 64): one wide screen each for METAR, TAF, RUNWAYS and SUN, with larger type and more on the line.
// 6 panels (192 x 128): two tall screens per airport. NOW = METAR on top and the TAF under it. RUNWAYS + SUN = runways on top and the sun times under them.
static int avBigPages() {                                   // 6 panels: METAR and TAF share a page, RUNWAYS and SUN share a page
  if (!dma->tall()) return avPlN;
  uint8_t o[12]; int n = 0;
  for (int k = 0; k < avPlN; k++) {
    int i = avPl[k] / 4, m = avPl[k] % 4, pg = i * 4 + (m < 2 ? 0 : 2); bool dup = false;
    for (int j = 0; j < n; j++) if (o[j] == pg) dup = true;
    if (!dup && n < 12) o[n++] = (uint8_t)pg;
  }
  memcpy(avPl, o, n); avPlN = n; return n;
}
static void bigTafLine(const AvTaf &t, char *ln, size_t n, int mx) {   // one forecast line, shortened step by step so it never runs off the edge
  char w[16], vs[12], sk[12], h1[6], h2[6]; struct tm g1, g2; time_t f = t.from ? t.from : time(nullptr), e = t.to ? t.to : f; gmtime_r(&f, &g1); gmtime_r(&e, &g2);
  avWind(t.vrb, t.wdir, t.wspd, t.wgst, w, sizeof w, true);
  if (!strcmp(t.cov, "CLR") || !t.base) snprintf(sk, sizeof sk, "CLR"); else snprintf(sk, sizeof sk, "%s%03d", t.cov, t.base / 100);
  avVis(t.vis, t.visPlus, vs, sizeof vs); snprintf(h1, sizeof h1, "%02d", g1.tm_hour); snprintf(h2, sizeof h2, "%02d", g2.tm_hour);
  snprintf(ln, n, "%s-%sZ  %s  %s  %s", h1, h2, w, vs, sk);
  if ((int)strlen(ln) > mx) snprintf(ln, n, "%s-%sZ %s %s %s", h1, h2, w, vs, sk);
  if ((int)strlen(ln) > mx) { avWind(t.vrb, t.wdir, t.wspd, t.wgst, w, sizeof w, false); snprintf(ln, n, "%s-%sZ %s %s %s", h1, h2, w, vs, sk); }
  if ((int)strlen(ln) > mx) snprintf(ln, n, "%sZ %s %s", h1, w, sk);
  if ((int)strlen(ln) > mx) ln[mx] = 0;
}
static uint16_t bigTafCol(const AvTaf &t) { int ceil = (!strcmp(t.cov, "BKN") || !strcmp(t.cov, "OVC") || !strcmp(t.cov, "VV")) ? t.base : 0; return avCatCol(avCatOf(t.vis, ceil)); }
static void bigTemps(const AvApt &a, char *tp, char *dp, char *al, size_t n) {
  strcpy(tp, "--"); strcpy(dp, "--"); strcpy(al, "--");
  if (!isnan(a.temp)) snprintf(tp, n, "%d%s", (int)lroundf(cfg.units == 1 ? a.temp : a.temp * 1.8f + 32), cfg.units == 1 ? "C" : "F");
  if (!isnan(a.dewp)) snprintf(dp, n, "%d%s", (int)lroundf(cfg.units == 1 ? a.dewp : a.dewp * 1.8f + 32), cfg.units == 1 ? "C" : "F");
  if (!isnan(a.altim)) { if (cfg.units == 1) snprintf(al, n, "%dHPA", (int)lroundf(a.altim)); else snprintf(al, n, "%.2f", a.altim * 0.02953f); }
}
static void bigHdr(const AvApt &a, const char *tag, const char *tag2, int L, int R, int top, const char *chip) {   // airport code at size 3, flight category chip at size 2
  spT_(L, top, 3, C(255, 255, 255), a.id);
  if (chip && chip[0]) { int x = L + 4 * 18 + 6, w = (int)strlen(chip) * 12 + 4; dma->fillRect(x, top + 3, w, 16, avCatCol(chip)); spT_(x + 2, top + 4, 2, C(0, 0, 0), chip); }
  if (tag) spTR(R, top, 1, C(140, 140, 140), tag);
  if (tag2) spTR(R, top + 9, 1, C(140, 140, 140), tag2);
}
static void bigMetarBlock(const AvApt &a, int L, int R, int top, bool tall) {   // wind at size 3, then the rest; `tall` has room for a second row of figures
  char t1[24], t2[24], sk[12], vs[14], tp[10], dp[10], al[12]; avClockStr(a.obs, t2, sizeof t2);
  const char *cat = a.cat[0] ? a.cat : avCatOf(a.visib, avCeil(a));
  bigHdr(a, "METAR", t2, L, R, top, cat);
  avSky(a, sk, sizeof sk); avVis(a.visib, a.visPlus, vs, sizeof vs); bigTemps(a, tp, dp, al, sizeof tp);
  if (!tall) {
    avWind(a.vrb, a.wdir, a.wspd, a.wgst, t1, sizeof t1, true); spT_(L, top + 25, 3, C(127, 178, 255), t1);
    spTR(R, top + 28, 2, C(255, 160, 64), tp);
    snprintf(t2, sizeof t2, "VIS %s  %s", vs, sk); spT_(L, top + 50, 1, C(95, 220, 120), t2);
    snprintf(t2, sizeof t2, "DEW %s  ALT %s", dp, al); spTR(R, top + 50, 1, C(255, 160, 64), t2);
  } else {
    avWind(a.vrb, a.wdir, a.wspd, a.wgst, t1, sizeof t1, false); spT_(L, top + 25, 3, C(127, 178, 255), t1);
    if (a.wspd > 0) spT_(L + spTW(3, t1) + 3, top + 39, 1, C(127, 178, 255), "KT");
    snprintf(t2, sizeof t2, "VIS %s", vs); spT_(L, top + 50, 2, C(95, 220, 120), t2); spTR(R, top + 50, 2, C(95, 220, 120), sk);
    char alp[14]; snprintf(t2, sizeof t2, "T%s D%s", tp, dp); snprintf(alp, sizeof alp, "A%s", al);
    if (spTW(2, t2) + spTW(2, alp) + 6 > R - L) {            // too wide (metric): drop the unit letters
      int n1 = (int)strlen(tp), n2 = (int)strlen(dp); if (n1 > 1) tp[n1 - 1] = 0; if (n2 > 1) dp[n2 - 1] = 0;
      char *h = strstr(al, "HPA"); if (h) *h = 0;
      snprintf(t2, sizeof t2, "T%s D%s", tp, dp); snprintf(alp, sizeof alp, "A%s", al);
    }
    spT_(L, top + 67, 2, C(255, 160, 64), t2); spTR(R, top + 67, 2, C(255, 160, 64), alp);
  }
}
static void bigTafBlock(const AvApt &a, int L, int R, int top, int last, bool withId) {   // the forecast lines that fit between `top` and `last`
  int y0 = top;
  if (withId) { bigHdr(a, "TAF", NULL, L, R, top, NULL); y0 = top + 24; }
  else { spT_(L, y0, 1, C(140, 140, 140), "TAF"); dma->drawFastHLine(L + 22, y0 + 3, R - L - 22, C(60, 60, 60)); y0 += 10; }
  const int pitch = withId ? 10 : 9; int nl = a.tn < 4 ? a.tn : 4;
  while (nl > 0 && y0 + (nl - 1) * pitch + 6 > last) nl--;
  for (int i = 0; i < nl; i++) {
    char ln[48]; bigTafLine(a.tf[i], ln, sizeof ln, (R - (L + 7)) / 6); int y = y0 + i * pitch;
    dma->fillRect(L, y + 1, 4, 5, bigTafCol(a.tf[i])); spT_(L + 7, y, 1, C(230, 230, 230), ln);
  }
}
static void bigRwyRows(const AvApt &a, int L, int R, int y0, int maxn, bool cols, int last) {   // runway lines, longest first; `cols` puts them side by side
  int n = a.rn < maxn ? a.rn : maxn; int order[4] = {0, 1, 2, 3};
  for (int i = 0; i < a.rn; i++) for (int j = i + 1; j < a.rn; j++) if (a.rw[order[j]].len > a.rw[order[i]].len) { int t = order[i]; order[i] = order[j]; order[j] = t; }
  for (int k = 0; k < n; k++) {
    const AvRwy &r = a.rw[order[k]]; bool eb; int hd, cr; avRunwayWind(a, r, eb, hd, cr);
    const char *id = eb ? r.b : r.a; char ln[32], l2[20];
    uint16_t c = cr > 15 ? C(255, 50, 50) : (cr > 10 ? C(255, 210, 0) : C(95, 220, 120));
    int len = cfg.units == 1 ? (int)(r.len * 0.3048f) : r.len;
    if (cols) {
      int cw = (R - L + 1) / (n < 3 ? 3 : n), x = L + k * cw;
      spT_(x, y0, 2, C(255, 255, 255), id);
      snprintf(ln, sizeof ln, "H %d  X %dKT", hd, cr); spT_(x, y0 + 17, 1, c, ln);
      snprintf(l2, sizeof l2, "%d%s", len, cfg.units == 1 ? "M" : "FT"); if (y0 + 27 + 6 <= last) spT_(x, y0 + 27, 1, C(140, 140, 140), l2);
    } else {
      int y = y0 + k * 16; if (y + 13 > last) break;
      spT_(L, y, 2, C(255, 255, 255), id); int x = L + (int)strlen(id) * 12 + 6;
      snprintf(ln, sizeof ln, "H %d X %dKT %d%s", hd, cr, len, cfg.units == 1 ? "M" : "FT"); spT_(x, y + 4, 1, c, ln);
    }
  }
}
static void bigSunRows(const AvApt &a, int L, int R, int y0, int sz, bool civil, int last) {
  bool ok; time_t sr, ss, cr, cs, now = time(nullptr); avSunDay(a, now, ok, sr, ss, cr, cs);
  if (!ok) { spT_(L, y0 + 8, 2, C(255, 210, 0), "NO SUN CYCLE"); return; }
  char b[12], b2[12], c1[10], c2[10], ln[40]; avClockStr(sr, b, sizeof b); avClockStr(ss, b2, sizeof b2); avClockStr(cr, c1, sizeof c1); avClockStr(cs, c2, sizeof c2);
  spT_(L, y0, 1, C(154, 154, 154), "SUNRISE"); spT_(L, y0 + 9, sz, C(255, 160, 64), b);
  spTR(R, y0, 1, C(154, 154, 154), "SUNSET"); spTR(R, y0 + 9, sz, C(138, 125, 255), b2);
  long d; const char *lab;
  if (now < cr) { d = cr - now; lab = "LIGHT IN"; } else if (now < cs) { d = cs - now; lab = "DARK IN"; } else { d = cr + 86400L - now; lab = "LIGHT IN"; }
  int y2 = y0 + 9 + 7 * sz + 4;
  if (y2 + 6 <= last) { snprintf(ln, sizeof ln, "%s %ldH%02ldM", lab, d / 3600, (d % 3600) / 60); spT_(L, y2, 1, C(255, 210, 60), ln); }
  if (civil && y2 + 6 <= last) { snprintf(ln, sizeof ln, "CIVIL %s-%s", c1, c2); spTR(R, y2, 1, C(154, 154, 154), ln); }
}
static void bigAvPage(int code) {
  int i = code / 4, m = code % 4; if (i >= avN || !av[i].ok) return;
  const AvApt &a = av[i];
  const int W = dma->width(), H = dma->height(), b = cfg.border > 0 ? cfg.border : 0, L = b + 2, R = W - b - 2, top = b + 1, last = H - b - 2;
  dma->clearScreen();
  if (!dma->tall()) {                                        // 4 panels: one wide screen each
    if (m == 0) bigMetarBlock(a, L, R, top, false);
    else if (m == 1) bigTafBlock(a, L, R, top, last, true);
    else if (m == 2) {
      char w[16]; avWind(a.vrb, a.wdir, a.wspd, a.wgst, w, sizeof w, true); bigHdr(a, "RUNWAYS", w, L, R, top, NULL);
      if (a.wspd <= 0 || a.vrb || a.wdir < 0) spT_(L, top + 28, 3, C(95, 220, 120), a.wspd <= 0 ? "CALM WIND" : "VARIABLE");
      else bigRwyRows(a, L, R, top + 25, 3, true, last);
    } else { bigHdr(a, "SUN", NULL, L, R, top, NULL); bigSunRows(a, L, R, top + 24, 3, true, last); }
    return;
  }
  if (m == 0) {                                              // 6 panels, page NOW: METAR on top, TAF under it
    bigMetarBlock(a, L, R, top, true);
    if (cfg.avModes & 2) bigTafBlock(a, L, R, top + 86, last, false);
  } else {                                                   // 6 panels, page RUNWAYS + SUN
    char w[16]; avWind(a.vrb, a.wdir, a.wspd, a.wgst, w, sizeof w, true); bigHdr(a, "RUNWAYS", w, L, R, top, NULL);
    if (a.rwOk && (cfg.avModes & 4)) {
      if (a.wspd <= 0 || a.vrb || a.wdir < 0) spT_(L, top + 30, 2, C(95, 220, 120), a.wspd <= 0 ? "CALM WIND" : "VARIABLE");
      else bigRwyRows(a, L, R, top + 26, 3, false, top + 78);
    }
    if (cfg.avModes & 8) bigSunRows(a, L, R, top + 82, 2, false, last);
  }
}
#endif
static void avDrawPage(int code) {
  int i = code / 4, m = code % 4; if (i >= avN || !av[i].ok) return;
  const int W = dma->width(), b = cfg.border > 0 ? cfg.border : 0, L = b + 2, R = W - b - 2, top = b + 1; const bool narrow = W < 150;
  dma->clearScreen();
  if (m == 0) avDrawMetar(av[i], L, R, top, narrow); else if (m == 1) avDrawTaf(av[i], L, R, top, narrow); else if (m == 2) avDrawRwy(av[i], L, R, top, narrow); else avDrawSun(av[i], L, R, top, narrow);
}

// ---- information board mode: no planes, the sports, stock and aviation screens run all the time in turn ----
static bool infoSpOk() { return (cfg.infoSrc & 1) && (cfg.terms & 16) && spTN > 0; }
static bool infoStOk() { return (cfg.infoSrc & 2) && (cfg.terms & 32) && cfg.stKey.length() && spSymN > 0; }
static bool infoAvOk() { return (cfg.infoSrc & 4) && (cfg.terms & 64) && avN > 0 && (cfg.avModes & 15); }
static bool infoConfigured() { return infoSpOk() || infoStOk() || infoAvOk(); }
static unsigned long infoIv(int src) { int m = src == 0 ? cfg.spEvery : (src == 1 ? cfg.stEvery : cfg.avEvery); return (unsigned long)(m > 0 ? m : 15) * 60000UL; }   // Off means every 15 minutes here
static bool infoDue(int src, unsigned long now) { return !infoHave[src] || (long)(now - infoDue_[src]) >= 0; }
static void infoMark(int src, bool ok, unsigned long iv) { infoHave[src] = true; infoDue_[src] = millis() + (ok ? iv : 300000UL); }
static inline bool planeInterrupts() { return (cfg.signMode == 2 && (shownCount > 0 || trkActN > 0)) || (cfg.signMode == 1 && trkActN > 0); }
void infoTick() {
  if (spShow.kind || WiFi.status() != WL_CONNECTED || time(nullptr) < 1700000000 || millis() < 10000UL) return;
  if (planeInterrupts()) return;   // a plane is on the display: wait
  bool tSp = infoSpOk(), tSt = infoStOk(), tAv = infoAvOk();
  if (!(tSp || tSt || tAv)) return;
  for (int k = 0; k < 3; k++) {
    int src = (infoRot + k) % 3; unsigned long now = millis();
    if (src == 0 && tSp) {
      bool full = infoDue(0, now), lv = !full && cfg.spLive != 0 && spLiveCand && (long)(now - spNextLive) >= 0;
      if (full || lv) { bool ok = spFetchSports(lv); spNextLive = millis() + SP_LIVE_MS; if (full) infoMark(0, ok, infoIv(0)); }
      spPlN = 0; for (int i = 0; i < spGN; i++) spPl[spPlN++] = (uint8_t)i;
      if (spPlN) { infoRot = 1; infoShown = true; infoMsgId = -1; spStart(1, spPlN); return; }
    } else if (src == 1 && tSt) {
      if (infoDue(1, now)) { bool ok = spFetchStocks(); infoMark(1, ok, infoIv(1)); }
      if (spQN) { infoRot = 2; infoShown = true; infoMsgId = -1; spStart(2, (spQN + 2) / 3); return; }
    } else if (src == 2 && tAv) {
      if (infoDue(2, now)) { bool ok = avFetchAll(); infoMark(2, ok, infoIv(2)); }
      avPlN = 0;
      for (int i = 0; i < avN; i++) if (av[i].ok) for (int m = 0; m < 4; m++) if ((cfg.avModes & (1 << m)) && avPlN < 12) { if (m == 1 && !av[i].tn) continue; if (m == 2 && !av[i].rwOk) continue; avPl[avPlN++] = (uint8_t)(i * 4 + m); }
      if (avPlN) { infoRot = 0; infoShown = true; infoMsgId = -1; spStart(3, avPlN); return; }
    }
    infoRot = (src + 1) % 3;
  }
}
static void drawInfoIdle() {                                // what the sign shows between screens, or when there is nothing to show
  int id = !infoConfigured() ? 2 : (infoShown ? 0 : (millis() > 90000UL ? 3 : 1));
  if (id == infoMsgId) return; infoMsgId = id;
  dma->clearScreen(); if (!id) return;
  const int b = cfg.border > 0 ? cfg.border : 0, L = b + 3, top = b + 4; const uint16_t cW = C(255, 255, 255), cG = C(140, 140, 140);
  if (id == 1) { spT_(L, top + 14, 2, cW, "LOADING"); return; }
  if (id == 3) { spT_(L, top, 1, cW, "NO DATA YET"); spT_(L, top + 12, 1, cG, "SEE LAST CHECK ON"); spT_(L, top + 22, 1, cG, "THE SETTINGS PAGE"); spT_(L, top + 40, 1, C(95, 220, 120), WiFi.localIP().toString().c_str()); return; }
  spT_(L, top, 1, cW, "INFORMATION BOARD"); spT_(L, top + 12, 1, cG, "NOTHING SET UP YET"); spT_(L, top + 22, 1, cG, "SEE SETTINGS TAB 4"); spT_(L, top + 34, 1, cG, "ACCEPT THE TERMS");
  spT_(L, top + 46, 1, C(95, 220, 120), WiFi.localIP().toString().c_str());
}

#ifdef FW_MINER
// ---- Bitcoin miner (optional, ESP32-S3 builds only). The core above follows NerdMiner v2 (GPL-3.0, github.com/BitMaker-hub/NerdMiner_v2). ----
struct MnStats {
  volatile uint32_t hps = 0, totalK = 0, shares = 0, rejects = 0;
  volatile float best = 0, poolDiff = 0;
  volatile int state = 0;                                // 0 off, 1 connecting or waiting, 2 mining, 3 problem
  char msg[28] = "off";
} mnS;
volatile bool mnReconnect = false;
void mnMsg(const char *s, int state) { strlcpy(mnS.msg, s, sizeof mnS.msg); mnS.state = state; }
bool mnAllowed() { return cfg.mOn && (cfg.terms & 256) && cfg.mAddr.length() > 0; }
String mnCleanText(String v, bool addr) {                // keep only characters a pool name or a Bitcoin address can hold
  String o; v.trim();
  for (unsigned i = 0; i < v.length(); i++) { char c = v[i]; if (isalnum((unsigned char)c) || c == '.' || c == '-' || c == '_' || (!addr && c == ':')) o += c; }
  return o;
}
class MnLink : public mn::Link {
  WiFiClient c; std::string buf;
 public:
  bool open(const char *host, uint16_t port) override { buf.clear(); if (!c.connect(host, port, 6000)) return false; c.setNoDelay(true); return true; }
  void write(const std::string &s) override { c.write((const uint8_t *)s.data(), s.size()); }
  int readLine(std::string &line) override {
    while (c.available()) {
      int ch = c.read();
      if (ch == '\n') { line = buf; buf.clear(); return 1; }
      if (ch != '\r' && buf.size() < 6000) buf += (char)ch;
    }
    return c.connected() ? 0 : -1;
  }
  void shut() override { c.stop(); }
};
static void mnLog(const char *what, const String &why) {      // one log line per 5 minutes at most, so a pool that is down does not fill the log
  static uint32_t last = 0; if (last && millis() - last < 300000UL) return; last = millis();
  dbg("miner: %s %s:%u - %s | wifi rssi %d\n", what, cfg.mHost.c_str(), (unsigned)cfg.mPort, why.c_str(), (int)WiFi.RSSI());
}
void mnTask(void *) {
  static MnLink link;
  mn::Work wk; uint8_t target[32]; uint32_t hits[6];
  uint32_t backoff = 5000;
  for (;;) {
    if (!mnAllowed()) { mnS.hps = 0; mnMsg(!cfg.mOn ? "off" : (cfg.terms & 256) ? "no address" : "accept terms", cfg.mOn ? 3 : 0); vTaskDelay(1000 / portTICK_PERIOD_MS); continue; }
    if (millis() < 60000UL) { mnMsg("starting", 1); vTaskDelay(1000 / portTICK_PERIOD_MS); continue; }   // let the sign settle after power-up
    if (WiFi.status() != WL_CONNECTED || (WiFi.getMode() & WIFI_AP)) { mnMsg("no Wi-Fi", 3); vTaskDelay(2000 / portTICK_PERIOD_MS); continue; }
    mnMsg("connecting", 1); mnReconnect = false;
    mn::Stratum st; st.lk = &link; st.user = std::string(cfg.mAddr.c_str()); st.pass = "x"; st.suggest = cfg.mDiff;
    uint32_t upSince = 0, ct0 = millis();
    if (st.connect(cfg.mHost.c_str(), (uint16_t)cfg.mPort)) {
      mn::diffToTarget(st.diff, target);
      uint64_t en2 = 0; uint32_t nonce = 0, ft = 0xFFFF; bool have = false;
      uint32_t rateAt = millis(), since = 0, carry = 0; uint8_t slow = 0;
      while (st.poll()) {
        if (mnReconnect || !mnAllowed()) break;           // settings changed: start over with the new ones
        if (st.diffChanged) { mn::diffToTarget(st.diff, target); ft = max(mn::top32(target), (uint32_t)0xFFFF); st.diffChanged = false; mnS.poolDiff = (float)st.diff; }
        if (st.newJob) { mn::buildWork(st.job, st.en1, st.en2size, ++en2, wk); nonce = 0; st.newJob = false; have = true; }
        if (!have || st.state != 3) { mnMsg(st.state == 3 ? "waiting for work" : "logging in", 1); vTaskDelay(30 / portTICK_PERIOD_MS); continue; }
        if (!upSince) upSince = millis();
        if (cfg.mPause && shownCount > 0) { mnMsg("paused (planes)", 1); mnS.hps = 0; since = 0; rateAt = millis(); vTaskDelay(200 / portTICK_PERIOD_MS); continue; }   // plane screens first
        mnMsg("mining", 2);
        const uint32_t BATCH = 256;
        uint32_t t0 = micros();
        int n = mn::scan(wk, nonce, BATCH, ft, hits, 6);
        nonce += BATCH; since += BATCH;
        for (int i = 0; i < n; i++) {
          uint8_t h[32]; mn::fullHash(wk, hits[i], h);
          float d = (float)mn::hashToDiff(h); if (d > mnS.best) mnS.best = d;
          if (mn::lessEq(h, target)) st.submit(wk, hits[i]);
        }
        mnS.shares = st.accepted; mnS.rejects = st.rejected;
        if (nonce > 0xFFFFFF00u) { mn::buildWork(st.job, st.en1, st.en2size, ++en2, wk); nonce = 0; }
        uint32_t now = millis();
        if (now - rateAt >= 1000) { mnS.hps = (uint32_t)((uint64_t)since * 1000 / (now - rateAt)); carry += since; mnS.totalK += carry / 1000; carry %= 1000; since = 0; rateAt = now; }
        uint32_t busy = micros() - t0;                    // CPU throttle: rest for the rest of the duty cycle
        if (cfg.mDuty < 100) { uint32_t restMs = (uint32_t)((uint64_t)busy * (100 - cfg.mDuty) / cfg.mDuty / 1000); vTaskDelay(max<uint32_t>(1, restMs) / portTICK_PERIOD_MS); }
        else if ((++slow & 15) == 0) vTaskDelay(1);       // even at 100 % let the idle task breathe
      }
      link.shut();
      if (mnAllowed() && !mnReconnect) { mnMsg(st.err.empty() ? "connection lost" : st.err.c_str(), 3); mnLog("connection lost", String(st.err.empty() ? "pool closed the link" : st.err.c_str()) + (upSince ? ", after " + String((millis() - upSince) / 1000UL) + " s of mining" : ", before mining started")); }
    } else {
      mnMsg("pool unreachable", 3);
      uint32_t took = millis() - ct0; IPAddress pip; bool dnsOk = WiFi.hostByName(cfg.mHost.c_str(), pip);
      String why = !dnsOk ? String("the pool name did not resolve (DNS)") : String("resolved to ") + pip.toString() + ", " + (took < 3000 ? "refused or reset after " + String(took / 1000.0f, 1) + " s (port closed or blocked, or the pool is full)" : "no answer in " + String(took / 1000.0f, 1) + " s (blocked, or the pool is down)");
      mnLog("pool unreachable", why);
    }
    mnS.hps = 0;
    if (mnReconnect) { backoff = 5000; continue; }
    if (upSince && millis() - upSince > 30000) backoff = 5000;
    vTaskDelay(backoff / portTICK_PERIOD_MS);
    backoff = min<uint32_t>(backoff * 2, 60000);
  }
}
void startMiner() { xTaskCreatePinnedToCore(mnTask, "miner", 10240, nullptr, 1, nullptr, cfg.mCore == 1 ? 1 : 0); }
String mnFmtDiff(double v) {                               // 0.001 / 12.3 / 345K / 1.2M
  const char *u = ""; if (v >= 1e12) { v /= 1e12; u = "T"; } else if (v >= 1e9) { v /= 1e9; u = "G"; } else if (v >= 1e6) { v /= 1e6; u = "M"; } else if (v >= 1e3) { v /= 1e3; u = "K"; }
  return String(v, *u ? (v >= 100 ? 0 : 1) : (v >= 100 ? 0 : v >= 1 ? 1 : 3)) + u;
}
String mnFmtRate(uint32_t h) { return h >= 1000 ? String(h / 1000.0, h < 100000 ? 1 : 0) : String(h); }
String mnSummary() {
  if (!cfg.mOn) return "off";
  if (mnS.state != 2) return String(mnS.msg);
  return String("mining ") + mnFmtRate(mnS.hps) + (mnS.hps >= 1000 ? " KH/s" : " H/s") + " at " + cfg.mDuty + "% duty, shares " + mnS.shares + " accepted / " + mnS.rejects + " rejected, best difficulty " + mnFmtDiff(mnS.best) + ", " + mnFmtDiff(mnS.totalK * 1000.0) + " hashes tried";
}
void mnClockText(char *out, size_t n) {                    // the line under the clock: Scanning for 5 s, then mining speed for 5 s, then shares and best for 5 s
  out[0] = 0;
  if (!(mnAllowed() && cfg.mClk)) return;
  static unsigned long lastP = ~0UL; static char snap[28];
  unsigned long pn = millis() / 5000UL; int ph = (int)(pn % 3);
  if (pn != lastP) {                                       // the numbers are read once per step, so the clock block is not redrawn every second
    lastP = pn; snap[0] = 0;
    if (mnS.state == 2) {
      if (ph == 1) snprintf(snap, sizeof snap, "Mining %s %s", mnFmtRate(mnS.hps).c_str(), mnS.hps >= 1000 ? "KH/s" : "H/s");
      else if (ph == 2) snprintf(snap, sizeof snap, "Sh %u  Best %s", (unsigned)mnS.shares, mnFmtDiff(mnS.best).c_str());
    } else if (ph == 1) snprintf(snap, sizeof snap, "Miner: %s", mnS.msg);
  }
  strlcpy(out, ph == 0 ? "" : snap, n);
}
void drawIdleMiner() {                                     // its own screensaver: a moving block, like the clock
  const int W = 96, H = 54; static int lastKeyBx = -1;
  int bx, by;
  if (cfg.hopSec > 0) {
    unsigned long step = millis() / (cfg.hopSec * 1000UL);
    bx = cfg.border + triWave(step * cfg.hopPx, dma->width() - W - 2 * cfg.border);
    by = cfg.border + triWave((step * cfg.hopPx * 3) / 5 + 11, dma->height() - H - 2 * cfg.border);
  } else {
    bx = cfg.border + triWave(millis() / cfg.moveX, dma->width() - W - 2 * cfg.border);
    by = cfg.border + triWave(millis() / cfg.moveY + 11, dma->height() - H - 2 * cfg.border);
  }
  char key[96];
  snprintf(key, sizeof key, "M%d,%d,%d,%lu,%u", bx, by, mnS.state, (unsigned long)(millis() / 3000UL), (unsigned)cfg.mDuty);
  if (strcmp(key, idleKey) == 0) return;
  (void)lastKeyBx;
  if (idlePx >= 0) dma->fillRect(idlePx, idlePy, W + 1, H + 1, 0);
  strcpy(idleKey, key); idlePx = bx; idlePy = by;
  const uint16_t org = C(255, 140, 0);
  dma->setTextWrap(false); dma->setTextSize(1);
  dma->setTextColor(org); dma->setCursor(bx, by); dma->print("BTC MINER");
  if (mnS.state == 2) {
    dma->setTextColor(C(160, 160, 160)); dma->setCursor(bx + 66, by); dma->printf("%d%%", cfg.mDuty);
    dma->setTextSize(2); dma->setTextColor(C(255, 255, 255)); dma->setCursor(bx, by + 10); dma->print(mnFmtRate(mnS.hps));
    dma->setTextSize(1); dma->setTextColor(C(160, 160, 160)); dma->setCursor(bx + 66, by + 17); dma->print(mnS.hps >= 1000 ? "KH/s" : "H/s");
    dma->setTextColor(C(0, 255, 120)); dma->setCursor(bx, by + 29); dma->printf("Sh %u  Rej %u", (unsigned)(mnS.shares % 100000), (unsigned)(mnS.rejects % 1000));
    dma->setTextColor(C(255, 200, 80)); dma->setCursor(bx, by + 38); dma->print("Best " + mnFmtDiff(mnS.best));
    dma->setTextColor(C(110, 200, 255)); dma->setCursor(bx, by + 47); dma->print("Hashes " + mnFmtDiff(mnS.totalK * 1000.0));
  } else {
    String m = mnS.msg; String l1 = m.substring(0, 16), l2 = m.length() > 16 ? m.substring(16) : String("");
    dma->setTextColor(mnS.state == 3 ? C(255, 90, 60) : C(255, 200, 80));
    dma->setCursor(bx, by + 14); dma->print(l1); dma->setCursor(bx, by + 24); dma->print(l2);
  }
  dma->setTextWrap(true);
}
#endif
void drawIdleClock() {
  struct tm t;
  bool haveTime = getLocalTime(&t, 0);
  const bool wxWant = wxOn() && wxFresh(), cp2 = cfg.panels == 2;
  const int radarW = (cfg.showRadar && !(cp2 && wxWant)) ? 22 : 0;   // 2 panels: the radar gives way to the weather
  static const GFXfont *const TFONTS[] = {nullptr, &FWSansBold12, &FWSans12, &FWSansBold9, &FWMonoBold12, &FWSerifBold12};
  int tf = cfg.timeFont; if (tf < 0 || tf > 5) tf = DEF_TIME_FONT;
  if (cp2 && (tf == 1 || tf == 2 || tf == 4 || tf == 5)) tf = 3;   // 2 panels: the 12 point fonts are too big, use the 9 point one
  const int stk = (!cfg.clk24 && cfg.apStack) ? 8 : 0;      // stacked AM/PM: one 6 px letter and a 2 px gap instead of " MM"
  const char *worst = cfg.clk24 ? "00:00" : (stk ? "00:00" : "00:00 MM");     // widest the time can get, so the block never changes size
  int tw = 12 * (int)strlen(worst) + stk, th = 16, tbase = 0;      // width, digit height, baseline offset (blocky font: size 2 = 12 x 16 per character)
  for (int pass = 0; pass < 3 && tf != 0; pass++) {
    int16_t fx, fy; uint16_t fw, fh;
    dma->setFont(TFONTS[tf]); dma->setTextSize(1); dma->setTextWrap(false);   // wrap off, or a long string measures as two lines
    dma->getTextBounds(worst, 0, 0, &fx, &fy, &fw, &fh); tw = (int)fw + 2 + stk;
    if (tw <= dma->width() - 2 * cfg.border - radarW - 2) { dma->getTextBounds("0123456789AMP:", 0, 0, &fx, &fy, &fw, &fh); th = (int)fh; tbase = -(int)fy; break; }
    tf = (tf != 3) ? 3 : 0;                                  // too wide for this panel: try the small bold font, then the blocky one
    if (tf == 0) { tw = 12 * (int)strlen(worst) + stk; th = 16; tbase = 0; }
  }
  dma->setFont(NULL); dma->setTextWrap(true);
  if (th < 8 || th > 26) { th = 16; tbase = 0; tf = 0; tw = 12 * (int)strlen(worst) + stk; }   // a size that cannot be right: use the blocky font
  const int sh = th - 16;                                    // the lines under the time move with its height
  const int W0 = ((cfg.idleFly ? 108 : 96) > tw ? (cfg.idleFly ? 108 : 96) : tw) + radarW;
  const int WXW = 44;                                        // weather column (3 or more panels): 16 px icon, chance beside it, high and low under it
  const bool wxCol = wxWant && !cp2 && W0 + WXW + 2 * cfg.border + 2 <= dma->width();
  const int H0 = 43 + (cfg.idleFly ? 9 : 0) + sh;
  const bool wxRow = wxWant && cp2 && H0 + 11 <= dma->height() - 2 * cfg.border;   // 2 panels: the weather gets its own row under the date
  const int wy = wxRow ? 11 : 0;
  const int W = W0 + (wxCol ? WXW : 0), H = H0 + wy;   // size of the moving block
  int bx, by;
  if (cfg.hopSec > 0) {                                    // jump mode: stay put, hop every hopSec seconds
    unsigned long step = millis() / (cfg.hopSec * 1000UL);
    bx = cfg.border + triWave(step * cfg.hopPx, dma->width() - W - 2 * cfg.border);
    by = cfg.border + triWave((step * cfg.hopPx * 3) / 5 + 11, dma->height() - H - 2 * cfg.border);
  } else {                                                 // glide mode: 1 px at a time
    bx = cfg.border + triWave(millis() / cfg.moveX, dma->width() - W - 2 * cfg.border);
    by = cfg.border + triWave(millis() / cfg.moveY + 11, dma->height() - H - 2 * cfg.border);
  }

  String ipStr = WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : String("no wifi");
  char mnTxt[28]; mnClockText(mnTxt, sizeof mnTxt);
  char key[160];
  snprintf(key, sizeof key, "%s,%d,%d,%d,%d,%s,%s,%lu,%d,%d,%d,%d,%d", mnTxt, bx, by, haveTime ? t.tm_hour : -1, haveTime ? t.tm_min : -1,
           lastStatus.c_str(), ipStr.c_str(), radarW ? millis() / 250 : (unsigned long)(cfg.idleFly ? flyToday : 0), (wxCol || wxRow) ? wxCode * 2 : -1, wxHi * 7 + wxLo, wxPop, cfg.units, (cfg.colonBlink && haveTime) ? (t.tm_sec & 1) : 2);
  if (strcmp(key, idleKey) == 0) return;                   // nothing changed: leave the panel alone
  static int idleW = 0, idleH = 0;
  if (idlePx >= 0) dma->fillRect(idlePx, idlePy, (idleW > W ? idleW : W) + 1, (idleH > H ? idleH : H) + 1, 0);   // erase only the old block
  strcpy(idleKey, key); idlePx = bx; idlePy = by; idleW = W; idleH = H;
  if (radarW) drawRadar(bx + 10, by + 18, 10);
  int tx = bx + radarW;
  char buf[24];
  uint32_t tcol = cfg.colTime;
  if (cfg.clkRot && haveTime) {                            // optional: a new color every hour
    static const uint32_t PAL[12] = {0xFF3030, 0xFF8000, 0xFFD000, 0x90FF00, 0x20FF40, 0x00FFB0, 0x00D0FF, 0x2080FF, 0x6060FF, 0xB040FF, 0xFF40E0, 0xFF4090};
    tcol = PAL[cfg.clkRot == 1 ? t.tm_hour % 12 : (unsigned)((((unsigned long)(t.tm_yday * 24 + t.tm_hour + 3)) * 2654435761UL) >> 20) % 12];
  }
  dma->setTextColor(hexC(tcol));
  if (tf == 0) { dma->setTextSize(2); dma->setCursor(tx, by); }
  if (haveTime) {
    if (cfg.clk24) snprintf(buf, sizeof buf, "%02d:%02d", t.tm_hour, t.tm_min);
    else { int h = t.tm_hour % 12; if (h == 0) h = 12; snprintf(buf, sizeof buf, "%d:%02d %s", h, t.tm_min, t.tm_hour >= 12 ? "PM" : "AM"); }
  } else strcpy(buf, "--:--");
  const bool apSplit = haveTime && !cfg.clk24 && (cfg.apStack || cfg.apOwn);
  if (haveTime && (cfg.timeGrad || cfg.colonBlink || apSplit)) {   // color effect, blinking colon or split AM/PM: draw the time into a 1-bit canvas, then color each lit pixel
    char tb[24]; strlcpy(tb, buf, sizeof tb); char apS[4] = "";
    if (apSplit) { char *sp = strchr(tb, ' '); if (sp) { strlcpy(apS, sp + 1, sizeof apS); *sp = 0; } }
    int16_t fx = 0, fy = 0; uint16_t fw, fh;
    if (tf != 0) { dma->setFont(TFONTS[tf]); dma->setTextSize(1); dma->setTextWrap(false); dma->getTextBounds(tb, 0, 0, &fx, &fy, &fw, &fh); dma->setFont(NULL); dma->setTextWrap(true); }
    else { fw = 12 * (uint16_t)strlen(tb) - 2; fh = 16; }
    int cw = dma->width() - tx; if (cw < 1) cw = 1; if (cw > 192) cw = 192;
    int ch = (tf != 0) ? tbase + (int)fy + (int)fh + 3 : 16; if (ch < 16) ch = 16; if (ch > 40) ch = 40;
    int ex = (int)fw;
    GFXcanvas1 *cv = new GFXcanvas1(cw, ch);
    if (cv && cv->getBuffer()) {
      cv->fillScreen(0); cv->setTextColor(1); cv->setTextWrap(false);
      if (tf != 0) { cv->setFont(TFONTS[tf]); cv->setTextSize(1); cv->setCursor(-fx, tbase); } else { cv->setFont(NULL); cv->setTextSize(2); cv->setCursor(0, 0); }
      const char *kc = strchr(tb, ':');
      if (cfg.colonBlink && (t.tm_sec & 1) && kc) {         // colon off: it keeps its space, so the digits never move
        char pre[12]; size_t n = kc - tb; if (n > 10) n = 10; memcpy(pre, tb, n); pre[n] = 0; cv->print(pre);
        int16_t x0 = cv->getCursorX(), y0 = cv->getCursorY(); cv->print(":"); int16_t x1 = cv->getCursorX();
        cv->fillRect(x0, 0, x1 - x0, ch, 0); cv->setCursor(x1, y0); cv->print(kc + 1);
      } else cv->print(tb);
      ex = cv->getCursorX();
      int iy0 = (tf != 0) ? tbase + fy : 0; if (iy0 < 0) iy0 = 0;
      uint8_t r0 = (tcol >> 16) & 255, g0 = (tcol >> 8) & 255, b0 = tcol & 255;
      uint32_t endc = cfg.colTimeEnd; float hue0 = 0;
      if (cfg.clkRot) { hue0 = fwRgbHue(tcol); uint8_t rr, gg, bb; fwHueRGB(hue0 + 140, rr, gg, bb); endc = ((uint32_t)rr << 16) | ((uint32_t)gg << 8) | bb; }
      uint8_t r1 = (endc >> 16) & 255, g1 = (endc >> 8) & 255, b1 = endc & 255;
      uint16_t solid = C(r0, g0, b0);
      for (int y = 0; y < ch; y++) for (int x = 0; x < cw; x++) {
        if (!cv->getPixel(x, y)) continue;
        uint16_t col = solid;
        if (cfg.timeGrad) {
          float f = cfg.timeGrad == 2 ? (fh > 1 ? (float)(y - iy0) / (fh - 1) : 0) : (fw > 1 ? (float)x / (fw - 1) : 0);
          f = f < 0 ? 0 : (f > 1 ? 1 : f);
          if (cfg.timeGrad == 3) { uint8_t r, g, b; fwHueRGB(hue0 + 300.0f * f, r, g, b); col = C(r, g, b); }
          else col = C((uint8_t)(r0 + (r1 - r0) * f), (uint8_t)(g0 + (g1 - g0) * f), (uint8_t)(b0 + (b1 - b0) * f));
        }
        dma->drawPixel(tx + x, by + y, col);
      }
      if (apS[0]) {                                         // AM/PM, drawn straight onto the panel after the time
        uint16_t apc = hexC(cfg.apOwn ? cfg.colAp : tcol);
        if (cfg.apStack) {                                  // A or P over M, beside the minutes
          int yt = by + iy0; dma->setFont(NULL); dma->setTextSize(1); dma->setTextColor(apc);
          dma->setCursor(tx + ex + 2, yt); dma->print(apS[0]);
          dma->setCursor(tx + ex + 2, yt + th - 7); dma->print(apS[1]);
        } else {
          char sfx[6]; snprintf(sfx, sizeof sfx, " %s", apS);
          if (tf != 0) { dma->setFont(TFONTS[tf]); dma->setTextSize(1); dma->setTextWrap(false); dma->setCursor(tx + ex, by + tbase); }
          else { dma->setTextSize(2); dma->setCursor(tx + ex, by); }
          dma->setTextColor(apc); dma->print(sfx); dma->setFont(NULL); dma->setTextWrap(true);
        }
      }
    }
    delete cv;
  } else if (tf != 0) {                                             // smooth font: place the ink at the block's left edge, digits' top at the block's top
    int16_t fx, fy; uint16_t fw, fh;
    dma->setFont(TFONTS[tf]); dma->setTextSize(1); dma->setTextWrap(false);
    dma->getTextBounds(buf, 0, 0, &fx, &fy, &fw, &fh);
    dma->setCursor(tx - fx, by + tbase);
    dma->print(buf);
    dma->setFont(NULL); dma->setTextWrap(true);
  } else dma->print(buf);

  dma->setTextSize(1);
  dma->setTextColor(hexC(cfg.colDate));
  dma->setCursor(tx, by + 18 + sh);
  if (haveTime) {
    static const char *const DF[] = {"%a %b %d %Y", "%a %d %b %Y", "%Y-%m-%d", "%d/%m/%Y", "%m/%d/%Y"};
    strftime(buf, sizeof buf, DF[(cfg.dateFmt >= 0 && cfg.dateFmt < 5) ? cfg.dateFmt : 0], &t); dma->print(buf);
  }

  dma->setFont(&FWTiny); dma->setCursor(tx, by + 32 + sh + wy);                // small font: the cursor is the baseline (bottom of capital letters)
  if (lastStatus != "ok" && lastStatus != "starting") {
    char sb[24]; strlcpy(sb, lastStatus.c_str(), sizeof sb);
    int maxCh = (W - radarW) / 6; if (maxCh < 1) maxCh = 1; if (maxCh < (int)sizeof sb - 1) sb[maxCh] = 0;   // never wider than the block that gets erased
    if (sb[0] >= 'a' && sb[0] <= 'z') sb[0] -= 32;
    dma->setTextColor(C(220, 80, 50)); dma->print(sb);
  } else if (mnTxt[0]) {                                   // mining progress takes the line for 10 s in every 15
    char mb[28]; strlcpy(mb, mnTxt, sizeof mb); int maxM = (W - radarW) / 6; if (maxM < 1) maxM = 1; if (maxM < (int)sizeof mb - 1) mb[maxM] = 0;
    dma->setTextColor(hexC(cfg.colMine)); dma->print(mb);   // green unless you chose another color
  } else {
    dma->setTextColor(hexC(cfg.colScan)); if (fenceN >= 3) dma->print("Scanning fence"); else if (cfg.units) dma->printf("Scanning %d km", (int)(cfg.radius * 1.60934f + 0.5f)); else dma->printf("Scanning %d mi", (int)cfg.radius);
  }
  int ipy = by + 37 + sh + wy;
  if (cfg.idleFly) {
    dma->setTextColor(hexC(cfg.colDate)); dma->setCursor(tx, by + 41 + sh + wy);
    dma->printf(flyToday == 1 ? "%d Flyover today" : "%d Flyovers today", flyToday);
    ipy = by + 46 + sh + wy;
  }
  dma->setFont(NULL);
  if (cfg.idleIp) drawMicro(tx, ipy, WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString().c_str() : "no wifi", C(70, 70, 70));
  if (wxRow) {                                             // 2 panels: small icon, high, low and the chance of rain, under the date
    int ry = by + 27 + sh;
    wxMini(tx, ry, wxKind(wxCode));
    dma->setTextSize(1); dma->setTextWrap(false); dma->setCursor(tx + 13, ry + 1);
    dma->setTextColor(C(255, 150, 40)); dma->printf("H%d ", wxHi);
    dma->setTextColor(C(110, 200, 255)); dma->printf("L%d", wxLo);
    if (wxPop >= 0) { dma->setTextColor(C(60, 140, 255)); dma->printf(" %d%%", wxPop); }
    dma->setTextWrap(true);
  }
  if (wxCol) {                                             // weather column to the right of the clock block
    int wx = bx + W0 + 2;
    drawWxIcon(wx, by, wxKind(wxCode));
    dma->setTextSize(1); dma->setTextWrap(false);
    if (wxPop >= 0) { dma->setTextColor(C(60, 140, 255)); dma->setCursor(wx + 18, by + 4); dma->printf("%d%%", wxPop); }
    dma->setTextColor(C(255, 150, 40)); dma->setCursor(wx, by + 19); dma->printf("H%d", wxHi);
    dma->setTextColor(C(110, 200, 255)); dma->setCursor(wx, by + 28); dma->printf("L%d", wxLo);
    dma->setTextWrap(true);
  }
}

// ---- other screensavers: blank screen, bouncing airline logo ----
static unsigned long mixBits(unsigned long x) { x *= 2654435761UL; x ^= x >> 13; x *= 1274126177UL; return x ^ (x >> 16); }
int idleChoice() {                                         // 1 clock, 2 blank, 4 logo; several chosen = take turns
  int ids[4], n = 0;
  for (int b = 1; b <= 8; b <<= 1) if ((cfg.idleMask & b) && (b != 8 || mnAllowed())) ids[n++] = b;
  if (n == 0) return 1;
  if (n == 1) return ids[0];
  unsigned long per = millis() / ((unsigned long)(cfg.idleCycle < 10 ? 10 : cfg.idleCycle) * 1000UL);
  return cfg.idleRand ? ids[(mixBits(per + 7) >> 3) % n] : ids[per % n];
}
int ipOx = -1, ipOy = -1, ipOw = 0;
void drawIdleIp(bool always) {                             // small dim IP address that wanders slowly (no burn-in)
  char b[20]; String ip = WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : String("no wifi");
  strlcpy(b, ip.c_str(), sizeof b);
  int w = (int)strlen(b) * 4;
  int ix = cfg.border + triWave(millis() / 4000UL + 7, dma->width() - w - 2 * cfg.border), iy = cfg.border + triWave(millis() / 6000UL + 3, dma->height() - 6 - 2 * cfg.border);
  if (!always && ix == ipOx && iy == ipOy) return;
  if (ipOx >= 0 && (ix != ipOx || iy != ipOy)) dma->fillRect(ipOx, ipOy, ipOw + 1, 6, 0);
  drawMicro(ix, iy, b, C(70, 70, 70)); ipOx = ix; ipOy = iy; ipOw = w;
}
static char lgCodes[40][6]; static int lgN = 0; static unsigned long lgScanAt = 0;
static uint16_t lgBuf[48 * 48]; static char lgCur[6] = ""; static bool lgOk = false; int lgX = -1, lgY = -1;

#define LOGO_RAW 4608                                      // stored logo, full color: 48 x 48 RGB565
#define LOGO_PAL 2368                                      // stored logo, 32 colors: 32 RGB565 palette entries (64 bytes) + 2304 one-byte indices; one flash block instead of two
static bool logoSizeOk(size_t n) { return n == LOGO_RAW || n == LOGO_PAL; }
static bool logoRead(File &f, uint16_t *dst) {             // either stored format -> 2304 RGB565 pixels
  if (f.size() == LOGO_RAW) return f.read((uint8_t *)dst, LOGO_RAW) == LOGO_RAW;
  if (f.size() != LOGO_PAL) return false;
  uint16_t pal[32]; if (f.read((uint8_t *)pal, 64) != 64) return false;
  uint8_t ck[256]; int i = 0;
  while (i < 2304) { int n = f.read(ck, 2304 - i < 256 ? 2304 - i : 256); if (n <= 0) return false; for (int k = 0; k < n; k++) dst[i + k] = pal[ck[k] & 31]; i += n; }
  return true;
}
void scanLogos() {                                         // which logos are saved on the board
  lgN = 0;
  if (!logoReady) return;
  File d = LittleFS.open("/logos");
  if (!d || !d.isDirectory()) return;
  while (lgN < 40) {
    File f = d.openNextFile(); if (!f) break;
    String nm = f.name(); int sl = nm.lastIndexOf('/'); if (sl >= 0) nm = nm.substring(sl + 1);
    int dot = nm.indexOf('.');
    if (dot > 0 && dot < 6 && nm.endsWith(".bin") && logoSizeOk(f.size())) strlcpy(lgCodes[lgN++], nm.substring(0, dot).c_str(), 6);
    f.close();
  }
  d.close();
}
bool loadLogoRam(const char *code) {
  char path[24]; snprintf(path, sizeof path, "/logos/%s.bin", code);
  File f = LittleFS.open(path, "r");
  if (!f || !logoSizeOk(f.size())) { if (f) f.close(); return false; }
  bool ok = logoRead(f, lgBuf);
  f.close(); return ok;
}
void drawIdleLogo() {
  if (lgScanAt == 0 || millis() - lgScanAt > 600000UL) { scanLogos(); lgScanAt = millis() | 1; }
  unsigned long per = millis() / ((unsigned long)(cfg.idleCycle < 10 ? 10 : cfg.idleCycle) * 1000UL);
  const char *code = "";
  if (lgN > 0) code = lgCodes[cfg.idleRand ? (mixBits(per + 3) >> 3) % lgN : per % lgN];
  if (strcmp(lgCur, code) != 0 || (lgX < 0)) {              // a new logo (or first frame): start clean
    if (strcmp(lgCur, code) != 0) { strlcpy(lgCur, code, sizeof lgCur); lgOk = code[0] && loadLogoRam(code); dma->clearScreen(); lgX = -2; ipOx = -1; }
  }
  int px = cfg.border + triWave(millis() / 55UL, dma->width() - 48 - 2 * cfg.border), py = cfg.border + triWave(millis() / 75UL + 9, dma->height() - 48 - 2 * cfg.border);
  if (px == lgX && py == lgY) return;
  if (lgX >= 0 && (abs(px - lgX) > 1 || abs(py - lgY) > 1)) dma->fillRect(lgX - 1, lgY - 1, 50, 50, 0);
  for (int y = -1; y <= 48; y++) for (int x = -1; x <= 48; x++) {   // logo plus a 1 px dark ring: leaves no trail
    int sx = px + x, sy = py + y;
    if (sx < 0 || sy < 0 || sx >= dma->width() || sy >= dma->height()) continue;
    uint16_t c = 0;
    if (lgOk && x >= 0 && x < 48 && y >= 0 && y < 48) { c = lgBuf[y * 48 + x]; if (c == 0xF81F) c = 0; }
    else if (!lgOk && x >= 2 && x < 46 && y >= 2 && y < 46) c = C(24, 95, 165);
    dma->drawPixel(sx, sy, c);
  }
  if (!lgOk) { dma->setTextSize(1); dma->setTextColor(C(255, 255, 255)); dma->setCursor(px + 15, py + 14); dma->print("FLY"); dma->setCursor(px + 12, py + 26); dma->print("WALL"); }
  lgX = px; lgY = py;
}
void drawIdle() {
  int id = idleChoice();
  if (id != idleLast) { idleLast = id; dma->clearScreen(); idleKey[0] = 0; idlePx = -1; lgX = -1; lgCur[0] = 0; lgOk = false; lgN = 0; lgScanAt = 0; ipOx = -1; }
  if (id == 1) drawIdleClock();
  else if (id == 2) { if (cfg.idleIp) drawIdleIp(false); }
  else if (id == 8) { drawIdleMiner(); }   // no wandering IP address here: the miner block fills the panel
  else { drawIdleLogo(); if (cfg.idleIp) drawIdleIp(true); }
}

void drawLog() {                              // last 8 rows x 32 chars of the log (big signs: the whole sign)
  int sig = logHead * 100 + logCount;
  if (sig == logSig) return;
  logSig = sig;
  int cols = 32, nrows = 8;
#ifdef FW_BIGSIGNS
  if (dma->big()) { dma->viewFull(); cols = dma->width() / 6; nrows = dma->height() / 8; if (cols > 42) cols = 42; if (nrows > 16) nrows = 16; }
#endif
  dma->clearScreen();
  char rows[16][43]; uint8_t bad[16];
  int r = nrows - 1;
  for (int i = 0; i < logCount && r >= 0; i++) {
    const char *ln = logLine(i);
    int L = strlen(ln), chunks = (L + cols - 1) / cols;
    bool isBad = strstr(ln, "FAIL") || strstr(ln, "fail") || strstr(ln, "rror");
    for (int c = chunks - 1; c >= 0 && r >= 0; c--, r--) {
      strlcpy(rows[r], ln + c * cols, cols + 1); bad[r] = isBad;
    }
  }
  dma->setTextSize(1);
  for (int k = r + 1; k < nrows; k++) {
    dma->setTextColor(bad[k] ? C(255, 90, 60) : C(120, 200, 150));
    dma->setCursor(0, k * 8);
    dma->print(rows[k]);
  }
#ifdef FW_BIGSIGNS
  dma->viewLegacy();
#endif
}

// ---- airline names (callsign prefix = ICAO code). Add a line to support another airline. ----
static const Airline AIRLINES[] = {
  {"AAL","AA","American","AMERICAN"}, {"DAL","DL","Delta","DELTA"}, {"UAL","UA","United","UNITED"},
  {"SWA","WN","Southwest","SOUTH|WEST"}, {"ASA","AS","Alaska","ALASKA"}, {"JBU","B6","JetBlue","JETBLUE"},
  {"NKS","NK","Spirit","SPIRIT"}, {"FFT","F9","Frontier","FRONTIER"}, {"AAY","G4","Allegiant","ALLEGI|ANT"},
  {"HAL","HA","Hawaiian","HAWAIIAN"}, {"SCX","SY","Sun Country","SUN|COUNTRY"}, {"VXP","XP","Avelo","AVELO"},
  {"SKW","OO","SkyWest","SKYWEST"}, {"ENY","MQ","Envoy","ENVOY"}, {"RPA","YX","Republic","REPUBLIC"},
  {"PDT","PT","Piedmont","PIEDMONT"}, {"JIA","OH","PSA","PSA"}, {"CPZ","CP","Compass","COMPASS"},
  {"EDV","DL","Delta","DELTA"}, {"GJS","G7","GoJet","GOJET"}, {"ASH","YV","Mesa","MESA"},
  {"ARW","ZW","Air Wisconsin","AIR|WISC."}, {"QXE","QX","Horizon","HORIZON"}, {"ASQ","EV","ExpressJet","EXPRESS|JET"},
  {"UCA","C5","CommuteAir","COMMUTE|AIR"},
  {"ACA","AC","Air Canada","AIR|CANADA"}, {"ROU","RV","Air Canada","AIR|CANADA"}, {"WJA","WS","WestJet","WESTJET"}, {"POE","PD","Porter","PORTER"}, {"BZE","MX","Breeze","BREEZE"},
  {"TSC","TS","Air Transat","AIR|TRANSAT"},
  {"FDX","FX","FedEx","FEDEX"}, {"UPS","5X","UPS","UPS"}, {"GTI","5Y","Atlas Air","ATLAS|AIR"},
  {"ABX","GB","ABX Air","ABX|AIR"}, {"CLX","CV","Cargolux","CARGO|LUX"}, {"PAC","PO","Polar","POLAR"},
  {"AMF","AMF","Ameriflight","AMERI|FLIGHT"}, {"KFS","KFS","Kalitta","KALITTA"}, {"CKS","K4","Kalitta Air","KALITTA"},
  {"EJA","EJA","NetJets","NETJETS"}, {"EJM","EJA","NetJets","NETJETS"}, {"LXJ","LXJ","Flexjet","FLEXJET"}, {"JSX","XE","JSX","JSX"},
  {"RCH","RCH","USAF Reach","USAF"},
  {"BAW","BA","British Airways","BRITISH"}, {"AFR","AF","Air France","AIR|FRANCE"}, {"DLH","LH","Lufthansa","LUFT|HANSA"},
  {"KLM","KL","KLM","KLM"}, {"VIR","VS","Virgin Atlantic","VIRGIN"}, {"UAE","EK","Emirates","EMIRATES"},
  {"QTR","QR","Qatar","QATAR"}, {"ETD","EY","Etihad","ETIHAD"}, {"THY","TK","Turkish","TURKISH"},
  {"ICE","FI","Icelandair","ICELAND"}, {"AMX","AM","Aeromexico","AERO|MEXICO"}, {"VOI","Y4","Volaris","VOLARIS"},
  {"CMP","CM","Copa","COPA"}, {"AVA","AV","Avianca","AVIANCA"}, {"JAL","JL","Japan Air","JAPAN|AIR"},
  {"ANA","NH","ANA","ANA"}, {"KAL","KE","Korean Air","KOREAN|AIR"}, {"EVA","BR","EVA Air","EVA|AIR"},
  {"CPA","CX","Cathay","CATHAY"}, {"SIA","SQ","Singapore","SINGA|PORE"}, {"QFA","QF","Qantas","QANTAS"},
  {"ELY","LY","El Al","EL AL"}, {"ETH","ET","Ethiopian","ETHIOP|IAN"}, {"SAS","SK","SAS","SAS"},
  {"TAP","TP","TAP","TAP"}, {"IBE","IB","Iberia","IBERIA"}, {"SWR","LX","Swiss","SWISS"},
  {"AUA","OS","Austrian","AUSTRIAN"}, {"EIN","EI","Aer Lingus","AER|LINGUS"}, {"FIN","AY","Finnair","FINNAIR"},
  {"WZZ","W6","Wizz Air","WIZZ|AIR"}, {"RYR","FR","Ryanair","RYANAIR"}, {"EZY","U2","easyJet","EASYJET"}
};
static const Airline PRIVATE_AC = {"N","N","Private","PRIVATE"};

const Airline *findAirlineBuiltin(const char *call, const char *iata) {
  if (call && call[0]) {
    if (call[0] == 'N' && isdigit((unsigned char)call[1])) return &PRIVATE_AC;     // N-number = US private aircraft
    if (strlen(call) >= 4 && isalpha((unsigned char)call[0]) && isalpha((unsigned char)call[1]) &&
        isalpha((unsigned char)call[2]) && isdigit((unsigned char)call[3]))
      for (size_t i = 0; i < sizeof(AIRLINES) / sizeof(AIRLINES[0]); i++)
        if (strncmp(AIRLINES[i].icao, call, 3) == 0) return &AIRLINES[i];
  }
  if (iata && iata[0])
    for (size_t i = 0; i < sizeof(AIRLINES) / sizeof(AIRLINES[0]); i++)
      if (strcmp(AIRLINES[i].iata, iata) == 0) return &AIRLINES[i];
  return nullptr;
}

// ---- your own airline rules (edited on /airlines, saved in flash). They win over the built-in table. ----
#define MAX_UAL 40
static char uIcao[MAX_UAL][6], uIata[MAX_UAL][4], uName[MAX_UAL][24], uBox[MAX_UAL][18];
static Airline uAl[MAX_UAL];
int uCount = 0;
void parseAlias(const String &txt) {                       // "OPERATOR,CODE,Name,LABEL" per line
  uCount = 0;
  int pos = 0, n = txt.length();
  while (pos <= n && uCount < MAX_UAL) {
    int e = txt.indexOf('\n', pos); if (e < 0) e = n;
    String line = txt.substring(pos, e); pos = e + 1;
    line.trim();
    if (!line.length() || line[0] == '#') continue;
    String f[4]; int k = 0, st = 0;
    for (int i = 0; i <= (int)line.length() && k < 4; i++)
      if (i == (int)line.length() || line[i] == ',') { f[k++] = line.substring(st, i); st = i + 1; }
    if (k < 3) continue;
    for (int i = 0; i < k; i++) f[i].trim();
    f[0].toUpperCase(); f[1].toUpperCase();
    if (!f[0].length() || !f[1].length() || !f[2].length()) continue;
    if (k < 4 || !f[3].length()) { f[3] = f[2]; f[3].toUpperCase(); }
    strlcpy(uIcao[uCount], f[0].c_str(), sizeof uIcao[0]); strlcpy(uIata[uCount], f[1].c_str(), sizeof uIata[0]);
    strlcpy(uName[uCount], f[2].c_str(), sizeof uName[0]); strlcpy(uBox[uCount], f[3].c_str(), sizeof uBox[0]);
    uAl[uCount].icao = uIcao[uCount]; uAl[uCount].iata = uIata[uCount]; uAl[uCount].name = uName[uCount]; uAl[uCount].box = uBox[uCount];
    uCount++;
  }
}
const Airline *findAirline(const char *call, const char *iata) {
  bool nnum = call && call[0] == 'N' && isdigit((unsigned char)call[1]);
  if (!nnum) {
    if (call && strlen(call) >= 4 && isalpha((unsigned char)call[0]) && isalpha((unsigned char)call[1]) && isalpha((unsigned char)call[2]) && isdigit((unsigned char)call[3]))
      for (int i = 0; i < uCount; i++) if (strncmp(uIcao[i], call, strlen(uIcao[i]) < 3 ? 3 : strlen(uIcao[i])) == 0) return &uAl[i];
    if (iata && iata[0])
      for (int i = 0; i < uCount; i++) if (strcmp(uIata[i], iata) == 0) return &uAl[i];
  }
  return findAirlineBuiltin(call, iata);
}

bool isMilitary(const Plane &p) {                           // US military address block (AE0000-AFFFFF) or a well-known military callsign
  if ((p.icao[0] == 'a' || p.icao[0] == 'A') && (p.icao[1] == 'e' || p.icao[1] == 'E' || p.icao[1] == 'f' || p.icao[1] == 'F')) return true;
  static const char *const MIL[] = {"RCH", "REACH", "CNV", "PAT", "SPAR", "SAM", "EXEC", "NAVY", "ARMY", "RRR", "CFC", "AIO"};
  for (size_t i = 0; i < sizeof(MIL) / sizeof(MIL[0]); i++) {
    size_t n = strlen(MIL[i]);
    if (strncmp(p.call, MIL[i], n) == 0 && (isdigit((unsigned char)p.call[n]) || p.call[n] == 0)) return true;
  }
  return false;
}
bool patEq(const FRule &r, const char *v) {
  if (!v || !v[0]) return false;
  return r.wild ? strncmp(v, r.pat, strlen(r.pat)) == 0 : strcmp(v, r.pat) == 0;
}
int ruleMatch(const FRule &r, const Plane &p, const Info *in) {   // 1 matches, 0 does not, -1 not known yet (FlightAware has not answered)
  bool have = (in && in->done) || !p.call[0];
  const char *typ = in ? in->type : "", *org = in ? in->orig : "", *dst = in ? in->dest : "";
  switch (r.kind) {
    case 1: {
      char cs3[4] = {p.call[0], p.call[1], p.call[2], 0};
      if (p.call[0] && isalpha((unsigned char)p.call[0]) && patEq(r, cs3)) return 1;            // 3-letter code at the start of the callsign
      const Airline *al = findAirline(p.call, (in && in->airline[0]) ? in->airline : "");
      if (al && (patEq(r, al->iata) || patEq(r, al->icao))) return 1;
      if (in && in->done) { char c2[3] = {in->identIata[0], in->identIata[1], 0}; if (patEq(r, c2) || patEq(r, in->airline)) return 1; }
      return have ? 0 : -1;
    }
    case 2: return !have ? -1 : (patEq(r, typ) ? 1 : 0);
    case 3: return !have ? -1 : ((patEq(r, org) || patEq(r, dst)) ? 1 : 0);
    case 4: return !have ? -1 : (patEq(r, org) ? 1 : 0);
    case 5: return !have ? -1 : (patEq(r, dst) ? 1 : 0);
    default: return patEq(r, p.call) ? 1 : 0;
  }
}
static bool guidedHides(int i, bool *pending);
static bool listHidesAdv(int i, bool *pending);
bool listHides(int i, bool *pending) {                      // the guided filters (Settings, Which flights) and then the include and exclude lists
  *pending = false;
  if (cfg.emgAlert && planeEmg(planes[i])) return false;         // an emergency always shows
  bool gp = false, ap = false;
  if (guidedHides(i, &gp)) return true;
  if (listHidesAdv(i, &ap)) return true;
  *pending = gp || ap; return false;
}
static bool listHidesAdv(int i, bool *pending) {                      // true = hidden for good; *pending = hidden for now, waiting for FlightAware
  *pending = false;
  if (excN == 0 && incN == 0) return false;
  const Plane &p = planes[i];
  Info *in = p.call[0] ? findInfo(p.call) : nullptr;
  for (int k = 0; k < excN; k++) if (ruleMatch(excR[k], p, in) == 1) return true;           // exclude always wins
  if (incN == 0) return false;
  bool unknown = false;
  for (int k = 0; k < incN; k++) { int m = ruleMatch(incR[k], p, in); if (m == 1) return false; if (m < 0) unknown = true; }
  if (unknown) { *pending = true; return false; }
  return true;
}
static bool guidedHides(int i, bool *pending) {
  *pending = false;
  const Plane &p = planes[i];
  if (cfg.fltMode == 3) return !planeEmg(p);
  if (cfg.fltMode == 2 && ctN > 0) {
    char u[24]; strlcpy(u, p.ctry, sizeof u); for (char *q = u; *q; q++) *q = toupper((unsigned char)*q);
    bool hit = false; for (int k = 0; k < ctN && !hit; k++) hit = strncmp(u, ctL[k].c_str(), ctL[k].length()) == 0;
    if (!hit) return true;
  }
  Info *in = p.call[0] ? findInfo(p.call) : nullptr;
  if (gapN > 0) {                                            // to or from one of the airports: needs the FlightAware route
    bool unknown = false, hit = false;
    for (int k = 0; k < gapN && !hit; k++) { int m = ruleMatch(gapR[k], p, in); if (m == 1) hit = true; else if (m < 0) unknown = true; }
    if (!hit) { if (unknown) { *pending = true; return false; } return true; }
  }
  if (gfN > 0) {                                             // only these aircraft types or airlines
    bool unknown = false, hit = false;
    for (int k = 0; k < gfN && !hit; k++) { int m = ruleMatch(gfR[k], p, in); if (m == 1) hit = true; else if (m < 0) unknown = true; }
    if (!hit) { if (unknown) { *pending = true; return false; } return true; }
  }
  return false;
}
int catGroup(int c) {                                      // OpenSky emitter category -> one of 6 groups
  if (c >= 4 && c <= 6) return 0;                          // large, high-vortex large (B757), heavy
  if (c == 3) return 1;                                    // small: 15,500-75,000 lb
  if (c == 2) return 2;                                    // light: under 15,500 lb
  if (c == 8) return 3;                                    // rotorcraft
  if (c == 7) return 4;                                    // high performance
  return 5;                                                // unknown, gliders, balloons, ultralights, drones, other
}
bool hiddenByType(int i) {
  const Plane &p = planes[i];
  if (cfg.emgAlert && planeEmg(p)) return false;          // emergencies skip every filter
  if (cfg.hideMil && isMilitary(p)) return true;
  if (cfg.hidePriv && p.call[0] == 'N' && isdigit((unsigned char)p.call[1])) return true;   // N-number = US private aircraft
  if (!(cfg.catMask & (1 << catGroup(p.cat)))) return true;                                  // kind of aircraft switched off
  if (!p.ground) {                                                                           // altitude and speed limits (airborne only)
    if (cfg.maxAlt > 0 && p.altFt > cfg.maxAlt) return true;
    if (cfg.minAlt > 0 && p.altFt < cfg.minAlt) return true;
    if (cfg.maxMph > 0 && p.mph > cfg.maxMph) return true;
    if (cfg.minMph > 0 && p.mph < cfg.minMph) return true;
  }
  if (cfg.hideComm && !isMilitary(p)) {
    Info *in = p.call[0] ? findInfo(p.call) : nullptr;
    const Airline *al = findAirline(p.call, (in && in->airline[0]) ? in->airline : "");
    if (al && al != &PRIVATE_AC) return true;               // an airline we know, or FlightAware named an operator
  }
  bool pend; return listHides(i, &pend);
}

// ================= tracked flights (see /track) =================
time_t localEpoch(const char *date, const char *hhmm, int defH) {     // "2026-12-20" + "15:30" in the board's time zone
  int hh = defH, mm = 0, v[3];
  if (fwInts(date, v, 3) != 3) return 0;
  int y = v[0], m = v[1], d = v[2];
  if (hhmm && hhmm[0]) { int w[2] = {hh, mm}; int k = fwInts(hhmm, w, 2); if (k > 0) hh = w[0]; if (k > 1) mm = w[1]; }
  struct tm t; memset(&t, 0, sizeof t);
  t.tm_year = y - 1900; t.tm_mon = m - 1; t.tm_mday = d; t.tm_hour = hh; t.tm_min = mm; t.tm_isdst = -1;
  return mktime(&t);
}
time_t isoToEpoch(const char *s) {                         // "2026-12-20T15:30:00Z" -> UTC epoch seconds, 0 if it does not parse
  int v[6];
  if (!s || fwInts(s, v, 6) != 6) return 0;
  int y = v[0], mo = v[1], d = v[2], h = v[3], mi = v[4], se = v[5];
  y -= (mo <= 2);
  long era = (y >= 0 ? y : y - 399) / 400; unsigned yoe = (unsigned)(y - era * 400);
  unsigned doy = (153 * (mo + (mo > 2 ? -3 : 9)) + 2) / 5 + d - 1; unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  long days = era * 146097L + (long)doe - 719468L;
  return (time_t)(days * 86400L + h * 3600L + mi * 60L + se);
}
time_t startOf(const Track &t) { return t.schedOut ? t.schedOut : localEpoch(t.date, t.hhmm, 0); }
bool trkActive(const Track &t, time_t now) {               // is this flight inside the time window you picked?
  if (!t.used) return false;
  if (t.state == 3) return (long)(now - (t.actOn ? t.actOn : now)) <= 3600;   // stays one hour after landing
  time_t st = startOf(t);
  if (!st) return false;
  if (t.state == 4) return (long)(now - st) <= 3600;
  if (t.state == 2) return true;                           // in the air: always
  if ((long)(now - st) > 6 * 3600L) return false;          // never found / long past
  if (cfg.trkWinH == 0) {                                  // same day
    struct tm a, b; localtime_r(&st, &a); localtime_r(&now, &b);
    return now >= st || (a.tm_year == b.tm_year && a.tm_yday == b.tm_yday);
  }
  return (long)(st - now) <= (long)cfg.trkWinH * 3600L;
}
void trkDerive(Track &t) {                                 // the callsign style OpenSky and FlightAware use, from the number you typed
  strlcpy(t.inf.call, t.ident, sizeof t.inf.call);
  if (strlen(t.ident) >= 3 && isalpha((unsigned char)t.ident[0]) && isalnum((unsigned char)t.ident[1]) && isdigit((unsigned char)t.ident[2])) {
    char mk[3] = {t.ident[0], t.ident[1], 0};              // 2-character airline code + number, e.g. DL2170
    const Airline *a = findAirline("", mk);
    if (a && a != &PRIVATE_AC) snprintf(t.inf.call, sizeof t.inf.call, "%s%s", a->icao, t.ident + 2);
    strlcpy(t.inf.identIata, t.ident, sizeof t.inf.identIata);
  }
  strlcpy(t.inf.orig, t.orig[0] ? t.orig : "?", sizeof t.inf.orig);
  strlcpy(t.inf.dest, t.dest[0] ? t.dest : "?", sizeof t.inf.dest);
  t.inf.used = true; t.inf.done = t.orig[0] && t.dest[0]; t.inf.prog = 255;
}
void parseTracks() {
  memset(trk, 0, sizeof trk);
  const String &s = cfg.trkList; int i = 0, L = s.length(), n = 0, ln = 0;
  while (i < L && n < TRK_MAX) {
    int e = s.indexOf(';', i); if (e < 0) e = L;
    String line = s.substring(i, e); i = e + 1; ln++;
    String f[5]; int k = 0, a = 0, ll = line.length();
    for (int j = 0; j <= ll && k < 5; j++) if (j == ll || line[j] == '|') { f[k++] = line.substring(a, j); a = j + 1; }
    if (k < 2 || f[0].length() < 3 || f[1].length() != 10) continue;
    Track &t = trk[n++];
    t.used = true; t.src = (uint8_t)(ln - 1);
    strlcpy(t.ident, f[0].c_str(), sizeof t.ident); strlcpy(t.date, f[1].c_str(), sizeof t.date);
    if (k > 2) strlcpy(t.hhmm, f[2].c_str(), sizeof t.hhmm);
    if (k > 3) strlcpy(t.orig, f[3].c_str(), sizeof t.orig);
    if (k > 4) strlcpy(t.dest, f[4].c_str(), sizeof t.dest);
    trkDerive(t);
  }
}
void trkNearby(Track &t) {                                 // the same flight is also in your area scan: that data is fresher and free
  for (int i = 0; i < planeCount; i++)
    if (planes[i].call[0] && strcmp(planes[i].call, t.inf.call) == 0) {
      Plane &p = planes[i];
      t.lat = p.lat; t.lon = p.lon; t.altFt = p.altFt; t.mph = p.mph; t.trackDeg = p.track; t.vr = p.vr; t.vrFake = false;
      t.vs = p.vr > 1.0f ? 1 : (p.vr < -1.0f ? -1 : 0); t.fixOk = true; t.nextPos = millis() + (unsigned long)cfg.trkLiveMin * 60000UL;
      return;
    }
}
void rebuildTracks() {
  trkActN = 0;
  if (!signTracks()) return;
  time_t now = time(nullptr);
  if (now < 1700000000) return;
  for (int i = 0; i < TRK_MAX; i++) {
    if (!trk[i].used) continue;
    if (trk[i].state == 2) trkNearby(trk[i]);
    if (trkActive(trk[i], now)) trkAct[trkActN++] = i;
  }
  for (int a = 1; a < trkActN; a++) {                      // earliest departure first
    int v = trkAct[a], b = a - 1;
    while (b >= 0 && startOf(trk[trkAct[b]]) > startOf(trk[v])) { trkAct[b + 1] = trkAct[b]; b--; }
    trkAct[b + 1] = v;
  }
}
bool aeroTrackStatus(Track &t) {                           // one FlightAware call: schedule, status, route, times
  if (!cfg.aeroKey.length() || !(cfg.terms & 2)) return false;
  time_t now = time(nullptr), st = startOf(t);
  time_t s0 = t.hhmm[0] ? st - 6 * 3600L : st - 3 * 3600L, e0 = t.hhmm[0] ? st + 6 * 3600L : st + 27 * 3600L;
  if (s0 < now - 9 * 86400L) s0 = now - 9 * 86400L;
  if (e0 > now + 47 * 3600L) e0 = now + 47 * 3600L;        // FlightAware only knows flights about 2 days ahead
  if (e0 <= s0) return false;
  char sa[24], sb[24]; struct tm t1, t2; gmtime_r(&s0, &t1); gmtime_r(&e0, &t2);
  strftime(sa, sizeof sa, "%Y-%m-%dT%H:%M:%SZ", &t1); strftime(sb, sizeof sb, "%Y-%m-%dT%H:%M:%SZ", &t2);
  String url = String(AEROAPI_BASE_URL) + "/flights/" + t.inf.call + "?max_pages=1&start=" + sa + "&end=" + sb;
  WiFiClientSecure client; client.setInsecure(); client.setHandshakeTimeout(8);
  HTTPClient http; http.setConnectTimeout(5000); http.setTimeout(15000);
  if (!http.begin(client, url)) return false;
  http.addHeader("x-apikey", cfg.aeroKey); http.addHeader("Accept", "application/json");
  int code = hGET(http);
  if (code != 200) { dataCount(SVC_FLIGHTAWARE, code > 0, url.length() + 60, httpRx(http)); dbg("  Track %s -> HTTP %d\n", t.ident, code); http.end(); return false; }
  String body = hStr(http); http.end();
  dataCount(SVC_FLIGHTAWARE, true, url.length() + 60, body.length());
  JsonDocument filter; JsonObject f = filter["flights"][0].to<JsonObject>();
  f["ident_iata"] = true; f["operator_iata"] = true; f["aircraft_type"] = true; f["registration"] = true; f["status"] = true; f["fa_flight_id"] = true; f["cancelled"] = true;
  f["origin"]["code_iata"] = true; f["destination"]["code_iata"] = true; f["gate_origin"] = true;
  f["origin"]["city"] = true; f["destination"]["city"] = true; f["progress_percent"] = true; f["filed_ete"] = true;
  f["scheduled_out"] = true; f["estimated_out"] = true; f["actual_off"] = true; f["actual_on"] = true; f["scheduled_in"] = true; f["estimated_in"] = true;
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, body, DeserializationOption::Filter(filter));
  body = "";
  if (err) { dbg("  Track %s JSON error: %s\n", t.ident, err.c_str()); return false; }
  JsonArray fl = doc["flights"].as<JsonArray>();
  JsonObject pick; long best = 0x7fffffff;
  if (!fl.isNull()) for (JsonObject o : fl) {              // the flight whose route matches yours and whose departure is nearest your date
    const char *oc = o["origin"]["code_iata"] | "", *dc = o["destination"]["code_iata"] | "";
    if (t.orig[0] && oc[0] && strcmp(oc, t.orig) != 0) continue;
    if (t.dest[0] && dc[0] && strcmp(dc, t.dest) != 0) continue;
    time_t so = isoToEpoch(o["scheduled_out"] | "");
    long diff = so ? labs((long)(so - st)) : 1000000L;
    if (diff < best) { best = diff; pick = o; }
  }
  if (pick.isNull()) { dbg("  Track %s: no matching flight found\n", t.ident); return true; }
  strlcpy(t.faId, pick["fa_flight_id"] | "", sizeof t.faId);
  strlcpy(t.inf.airline, pick["operator_iata"] | "", sizeof t.inf.airline);
  strlcpy(t.inf.type, pick["aircraft_type"] | "", sizeof t.inf.type);
  strlcpy(t.inf.reg, pick["registration"] | "", sizeof t.inf.reg);
  strlcpy(t.inf.status, pick["status"] | "", sizeof t.inf.status);
  if (pick["ident_iata"].is<const char *>()) strlcpy(t.inf.identIata, pick["ident_iata"] | "", sizeof t.inf.identIata);
  if (pick["origin"]["code_iata"].is<const char *>()) strlcpy(t.inf.orig, pick["origin"]["code_iata"] | "?", sizeof t.inf.orig);
  if (pick["destination"]["code_iata"].is<const char *>()) strlcpy(t.inf.dest, pick["destination"]["code_iata"] | "?", sizeof t.inf.dest);
  strlcpy(t.gate, pick["gate_origin"] | "", sizeof t.gate);
  infoExtra(t.inf, pick);
  t.inf.done = true;
  t.schedOut = isoToEpoch(pick["scheduled_out"] | ""); t.estOut = isoToEpoch(pick["estimated_out"] | "");
  t.schedIn = isoToEpoch(pick["scheduled_in"] | "");   t.estIn = isoToEpoch(pick["estimated_in"] | "");
  bool canc = pick["cancelled"] | false, off = !pick["actual_off"].isNull(), on = !pick["actual_on"].isNull();
  if (on) { t.actOn = isoToEpoch(pick["actual_on"] | ""); if (!t.actOn) t.actOn = now; }
  t.state = canc ? 4 : (on ? 3 : (off ? 2 : 1));
  dbg("  Track %s: state %d, %s>%s, %s\n", t.ident, t.state, t.inf.orig, t.inf.dest, t.inf.status);
  return true;
}
bool aeroTrackPos(Track &t) {                              // one FlightAware call: where the plane is now
  String url = String(AEROAPI_BASE_URL) + "/flights/" + t.faId + "/position";
  WiFiClientSecure client; client.setInsecure(); client.setHandshakeTimeout(8);
  HTTPClient http; http.setConnectTimeout(5000); http.setTimeout(15000);
  if (!http.begin(client, url)) return false;
  http.addHeader("x-apikey", cfg.aeroKey); http.addHeader("Accept", "application/json");
  int code = hGET(http);
  if (code != 200) { dataCount(SVC_FLIGHTAWARE, code > 0, url.length() + 60, httpRx(http)); dbg("  Track %s position -> HTTP %d\n", t.ident, code); http.end(); return false; }
  String body = hStr(http); http.end();
  dataCount(SVC_FLIGHTAWARE, true, url.length() + 60, body.length());
  JsonDocument filter; JsonObject f = filter["last_position"].to<JsonObject>();
  f["latitude"] = true; f["longitude"] = true; f["altitude"] = true; f["groundspeed"] = true; f["heading"] = true; f["altitude_change"] = true;
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, body, DeserializationOption::Filter(filter));
  body = "";
  if (err || doc["last_position"].isNull() || doc["last_position"]["latitude"].isNull()) return false;
  JsonObject lp = doc["last_position"];
  t.lat = lp["latitude"]; t.lon = lp["longitude"];
  t.altFt = (float)(lp["altitude"] | 0) * 100.0f;          // FlightAware gives hundreds of feet
  t.mph = (float)(lp["groundspeed"] | 0) * 1.15078f;       // knots
  t.trackDeg = lp["heading"] | 0;
  const char *ac = lp["altitude_change"] | "-";
  t.vs = ac[0] == 'C' ? 1 : (ac[0] == 'D' ? -1 : 0); t.vr = t.vs * 2.5f; t.vrFake = true; t.fixOk = true;
  dbg("  Track %s position %.3f,%.3f %.0f ft\n", t.ident, t.lat, t.lon, t.altFt);
  return true;
}
bool serviceTracks() {                                     // at most one FlightAware call per pass; true = the call slot was used
  time_t now = time(nullptr);
  if (now < 1700000000 || cfg.trkList.length() == 0) return false;
  if (millis() - aeroLastCall < 7000 || aeroCallsToday >= cfg.aeroCap) return false;
  for (int i = 0; i < TRK_MAX; i++) {
    Track &t = trk[i];
    if (!t.used || t.state == 3 || t.state == 4 || !trkActive(t, now)) continue;
    time_t st = startOf(t);
    bool known = (long)(st - now) <= 46 * 3600L;           // FlightAware only has flights about 2 days ahead
    if (known && millis() >= t.nextStatus) {
      aeroLastCall = millis(); aeroCallsToday++;
      bool ok = aeroTrackStatus(t);
      long dt = (long)(st - now);
      unsigned long mins = !ok ? 5 : (t.state == 2 ? 20 : (dt > 6 * 3600L ? 120 : (dt > 3600L ? 30 : 10)));
      t.nextStatus = millis() + mins * 60000UL;
      return true;
    }
    if (t.state == 2 && t.faId[0] && millis() >= t.nextPos) {
      aeroLastCall = millis(); aeroCallsToday++;
      aeroTrackPos(t);
      t.nextPos = millis() + (unsigned long)cfg.trkLiveMin * 60000UL;
      return true;
    }
  }
  return false;
}

// ---- airline logos: /logos/<CODE>.bin, 48x48 RGB565 (4608 bytes), uploaded from the /logos page ----
bool logoReady = false;
bool logoVerbose = false;                                  // set during a /logos preview so failures show in the log
int logoSz = 48, logoX = 8, logoY = 8;                       // where the next logo goes (the 2-panel layout draws it smaller)
bool drawLogoFile(const char *code) {
  if (!logoReady || !code || !code[0]) { if (logoVerbose) dbg("logo: storage %s, code '%s'\n", logoReady ? "ok" : "NOT ready", code ? code : "(null)"); return false; }
  char path[24]; snprintf(path, sizeof path, "/logos/%s.bin", code);
  if (!LittleFS.exists(path)) { if (logoVerbose) dbg("logo: no file %s\n", path); return false; }
  File f = LittleFS.open(path, "r");
  if (!f || !logoSizeOk(f.size())) { if (logoVerbose) dbg("logo: %s has %d bytes, need 4608 or 2368\n", path, f ? (int)f.size() : -1); if (f) f.close(); return false; }
  if (logoSz != 48) {                                      // smaller logo: average blocks of the 48 x 48 picture
    if (!logoRead(f, lgBuf)) { f.close(); return false; }
    f.close(); lgCur[0] = 0;                               // the bouncing-logo copy in memory was just overwritten
    for (int oy = 0; oy < logoSz; oy++) for (int ox = 0; ox < logoSz; ox++) {
      int x0 = ox * 48 / logoSz, x1 = ((ox + 1) * 48 + logoSz - 1) / logoSz, y0 = oy * 48 / logoSz, y1 = ((oy + 1) * 48 + logoSz - 1) / logoSz;
      int n = 0, op = 0, r = 0, g = 0, b = 0;
      for (int yy = y0; yy < y1 && yy < 48; yy++) for (int xx = x0; xx < x1 && xx < 48; xx++) {
        uint16_t v = lgBuf[yy * 48 + xx]; n++;
        if (v == 0xF81F) continue;
        op++; r += (v >> 11) & 31; g += (v >> 5) & 63; b += v & 31;
      }
      if (n == 0 || op * 2 < n) continue;                  // mostly see-through: stays dark
      dma->drawPixel(logoX + ox, logoY + oy, (uint16_t)(((r / op) << 11) | ((g / op) << 5) | (b / op)));
    }
    return true;
  }
  if (!logoRead(f, lgBuf)) { if (logoVerbose) dbg("logo: read failed\n"); f.close(); return false; }
  lgCur[0] = 0;                                            // the bouncing-logo copy in memory was just overwritten
  for (int y = 0; y < 48; y++) for (int x = 0; x < 48; x++) { uint16_t v = lgBuf[y * 48 + x]; if (v != 0xF81F) dma->drawPixel(logoX + x, logoY + y, v); }   // 0xF81F = transparent (stays dark)
  f.close();
  return true;
}
bool drawLogo(const char *iata, const char *icao3) {
  return drawLogoFile(iata) || drawLogoFile(icao3);
}

const char *compassFrom(float lat, float lon) {          // which way the plane is from your coordinates (N, NE, E ...)
  const float D = 0.0174533f;
  float dl = (lon - cfg.lon) * D, p1 = cfg.lat * D, p2 = lat * D;
  float y = sinf(dl) * cosf(p2), x = cosf(p1) * sinf(p2) - sinf(p1) * cosf(p2) * cosf(dl);
  float b = atan2f(y, x) / D; if (b < 0) b += 360;
  static const char *const N8[] = {"N", "NE", "E", "SE", "S", "SW", "W", "NW"};
  return N8[(int)((b + 22.5f) / 45.0f) % 8];
}

void fmtClock(char *b, size_t n, time_t e) {
  struct tm tl; localtime_r(&e, &tl);
  snprintf(b, n, "%d:%02d %s", tl.tm_hour % 12 ? tl.tm_hour % 12 : 12, tl.tm_min, tl.tm_hour >= 12 ? "PM" : "AM");
}
void drawTrackLines(const Track &t) {                      // the two bottom lines for a tracked flight that is not (yet) in the air
  time_t now = time(nullptr);
  char l3[32] = "", l4[32] = "", cl[14];
  uint16_t c3 = C(230, 240, 255), c4 = C(180, 180, 180);
  time_t dep = t.estOut ? t.estOut : startOf(t);
  struct tm tl; localtime_r(&dep, &tl);
  if (t.state == 0 || t.state == 1) {
    if (t.schedOut || t.hhmm[0]) { char d[10]; fmtClock(cl, sizeof cl, dep); strftime(d, sizeof d, "%b %d", &tl); snprintf(l3, sizeof l3, "%s  %s", d, cl); }
    else strftime(l3, sizeof l3, "%b %d", &tl);
    long secs = (long)(dep - now);
    if (secs > 0) {
      long m = secs / 60, h = m / 60, d = h / 24;
      if (d >= 1) snprintf(l4, sizeof l4, "in %ldd %ldh", d, h % 24);
      else if (h >= 1) snprintf(l4, sizeof l4, "in %ldh %ldm", h, m % 60);
      else snprintf(l4, sizeof l4, "in %ld min", m);
    } else snprintf(l4, sizeof l4, "departing");
    if (t.state == 1) {
      char g[16] = "";
      if (t.estOut && t.schedOut && t.estOut > t.schedOut + 300) { snprintf(g, sizeof g, "  +%ldm", (long)(t.estOut - t.schedOut) / 60); c4 = C(255, 150, 40); }
      else if (t.gate[0]) snprintf(g, sizeof g, "  Gate %s", t.gate);
      strlcat(l4, g, sizeof l4);
    }
  } else if (t.state == 2) {
    strlcpy(l3, "En route", sizeof l3);
    if (t.estIn || t.schedIn) { fmtClock(cl, sizeof cl, t.estIn ? t.estIn : t.schedIn); snprintf(l4, sizeof l4, "ETA %s", cl); }
  } else if (t.state == 3) {
    fmtClock(cl, sizeof cl, t.actOn ? t.actOn : now); snprintf(l3, sizeof l3, "Landed %s", cl);
    long m = (long)(now - (t.actOn ? t.actOn : now)) / 60; if (m >= 0 && m < 60) snprintf(l4, sizeof l4, "%ld min ago", m);
  } else {
    strlcpy(l3, "CANCELLED", sizeof l3); c3 = C(255, 80, 60);
    strftime(l4, sizeof l4, "%b %d", &tl);
  }
  { int tx = cfg.panels == 2 ? 38 : 68, mc = (dma->width() - tx - cfg.border) / 6; l3[mc] = 0; l4[mc] = 0;
    dma->setTextSize(1);
    dma->setTextColor(c3); dma->setCursor(tx, 44); dma->print(l3);
    dma->setTextColor(c4); dma->setCursor(tx, 54); dma->print(l4); }
}

String depthSelectHtml() {                                 // color depth choice for Settings and the setup wizard
  String o = "<label>Color depth (bits)<select name='cdp'>";
  for (int b = 1; b <= 8; b++) {
    o += "<option value='" + String(b) + "'"; if (cfg.depth == b) o += " selected";
    o += ">" + String(b) + (b == defDepth(cfg.panels) ? " (default)" : (b == 8 ? " (smoothest, most memory)" : (b == 1 ? " (8 colors, least memory)" : (b == 2 ? " (4 levels per color)" : "")))) + "</option>";
  }
  o += "</select></label><p><small>More bits give smoother color and fades but use more memory, which matters most on 3 panels. 1 bit shows text and shapes in 8 colors (each color fully on or off); the panel hardware runs at 2 bits, which is the display library's lowest setting, so logos show 4 levels per color. Two panels leave room to try 7 or 8. Free memory right now: " + String(ESP.getFreeHeap() / 1024) + " KB. If flight data stops with connection or memory errors after raising this, set it back to 5 (3 panels) or 6 (2 panels), or switch the board off and on 5 times quickly to reset it.</small></p>";
  o += "<p id='dw' style='color:#b00;font-weight:bold;display:none'>Warning: a color depth above 5 on 3 panels can use up the board's memory. Online flight data may stop, the display may restart, or the web page may stop responding. Use 5 unless you have tested it.</p>"
       "<script>(function(){var d=document.getElementsByName('cdp')[0],p=document.getElementsByName('pnl')[0];function f(){document.getElementById('dw').style.display=(d&&p&&+d.value>5&&+p.value>=3)?'block':'none';}if(d)d.onchange=f;if(p)p.onchange=f;f();})();</script>";
  return o;
}
bool scrollOn = false; char scrollTxt[48] = ""; int scrollMax = 0, scrollX = 0, scrollOff = -1; unsigned long scrollT0 = 0;
void scrollTick() {                                        // slides a long airline line one character at a time, pausing at both ends
  int n = (int)strlen(scrollTxt), steps = n - scrollMax; if (steps <= 0) return;
  int cyc = 6 + steps + 4, k = (int)(((millis() - scrollT0) / 250UL) % cyc);
  int off = k < 6 ? 0 : (k - 5 > steps ? steps : k - 5);
  if (off == scrollOff) return;
  scrollOff = off;
  dma->fillRect(scrollX, 4, scrollMax * 6, 8, 0);
  dma->setFont(NULL); dma->setTextSize(1); dma->setTextWrap(false); dma->setTextColor(C(255, 200, 0)); dma->setCursor(scrollX, 4);
  char b[48]; strlcpy(b, scrollTxt + off, scrollMax + 1); dma->print(b); dma->setTextWrap(true);
}
float machOf(float mph, float altFt) {                    // rough Mach: ground speed over the speed of sound at that altitude (standard atmosphere)
  float hm = altFt * 0.3048f; if (hm < 0) hm = 0;
  float tK = hm < 11000.0f ? 288.15f - 0.0065f * hm : 216.65f;
  return mph / (761.2f * sqrtf(tK / 288.15f));
}
#ifdef FW_BIGSIGNS
// ---- big signs: the plane screen keeps its 192 x 64 layout in the top-left corner and the rest of the sign shows more about the flight ----
// 4 panels: the 4th panel is a compass with the plane's position and heading. 6 panels: the bottom half shows altitude, speed, climb rate, distance, type and route.
static float bigBearing(float lat, float lon) {
  const float D = 0.0174533f; float dl = (lon - cfg.lon) * D, p1 = cfg.lat * D, p2 = lat * D;
  float y = sinf(dl) * cosf(p2), x = cosf(p1) * sinf(p2) - sinf(p1) * cosf(p2) * cosf(dl);
  float br = atan2f(y, x) / D; if (br < 0) br += 360; return br;
}
static void bigPlaneExtra(const Plane &p, const Info *in, const Track *tk) {
  const int b = cfg.border > 0 ? cfg.border : 0; const bool km = cfg.units != 0;
  const bool fix = !tk || p.fix;
  dma->subBegin();
  if (!dma->tall()) {                                        // 4 panels: the 4th panel
    dma->setRect(192, 0, 64, 64); dma->fillRect(0, 0, 64, 64, 0);
    if (fix) {
      const int cx = 32, cy = 28, r = 22; uint16_t g = C(70, 70, 70);
      dma->drawCircle(cx, cy, r, g); dma->drawCircle(cx, cy, r / 2, C(40, 40, 40));
      spT_(cx - 2, cy - r + 2, 1, C(140, 140, 140), "N"); dma->fillCircle(cx, cy, 1, C(255, 255, 255));
      float th = bigBearing(p.lat, p.lon) * 0.0174533f, f = cfg.radius > 0 ? p.distMi / cfg.radius : 0.5f; if (f > 1) f = 1; if (f < 0.12f) f = 0.12f;
      int px = cx + (int)lroundf(sinf(th) * f * (r - 4)), py = cy - (int)lroundf(cosf(th) * f * (r - 4));
      float hd = p.track * 0.0174533f; int hx = px + (int)lroundf(sinf(hd) * 8), hy = py - (int)lroundf(cosf(hd) * 8);
      dma->drawLine(px, py, hx, hy, C(255, 200, 0)); dma->fillCircle(px, py, 2, C(255, 200, 0));
      char t[20]; snprintf(t, sizeof t, "%.1f%s %s", km ? p.distMi * 1.60934f : p.distMi, km ? "KM" : "MI", compassFrom(p.lat, p.lon));
      spT_(32 - spTW(1, t) / 2, 52, 1, C(230, 240, 255), t);
    }
    dma->subEnd(); return;
  }
  dma->setRect(0, 64, 192, 64); dma->fillRect(0, 0, 192, 64, 0);   // 6 panels: the bottom half
  const int L = b + 2, R = 192 - b - 2, y0 = b + 1; char t[40];
  if (fix) {
    float alt = p.altFt, spd = p.mph; if (km) { alt *= 0.3048f; spd *= 1.60934f; }
    char an[12], sn[12]; snprintf(an, sizeof an, "%d", (int)(alt + 0.5f)); snprintf(sn, sizeof sn, "%d", (int)(spd + 0.5f));
    const int sza = strlen(an) > 5 ? 2 : 3, szs = strlen(sn) > 3 ? 2 : 3; const char *ua = km ? "M" : "FT", *us = km ? "KMH" : "MPH";
    const int sx = R - 2 - spTW(1, us) - spTW(szs, sn);
    spT_(L, y0, 1, C(140, 140, 140), "ALTITUDE"); spT_(sx, y0, 1, C(140, 140, 140), "SPEED");
    spT_(L, y0 + 9, sza, C(255, 200, 0), an); spT_(L + spTW(sza, an) + 2, y0 + 9 + 7 * sza - 7, 1, C(180, 180, 180), ua);
    spT_(sx, y0 + 9, szs, C(230, 240, 255), sn); spT_(sx + spTW(szs, sn) + 2, y0 + 9 + 7 * szs - 7, 1, C(180, 180, 180), us);
    int vr = (int)lroundf(km ? p.vr * 60.0f : p.vr * 196.85f);
    if (p.vr > 1.0f || p.vr < -1.0f) snprintf(t, sizeof t, "%s %+d %s", p.vr > 0 ? "CLB" : "DSC", vr, km ? "MPM" : "FPM"); else snprintf(t, sizeof t, "LEVEL");
    spT_(L, y0 + 31, 1, p.vr > 1.0f ? C(90, 220, 90) : (p.vr < -1.0f ? C(255, 150, 40) : C(180, 180, 180)), t);
    snprintf(t, sizeof t, "%.1f%s %s TRK%03d", km ? p.distMi * 1.60934f : p.distMi, km ? "KM" : "MI", compassFrom(p.lat, p.lon), ((int)lroundf(p.track) + 360) % 360);
    spTR(R, y0 + 31, 1, C(230, 240, 255), t);
  }
  if (in && in->done) {
    snprintf(t, sizeof t, "%s%s%s", in->type, (in->type[0] && in->reg[0]) ? "  " : "", in->reg); if (t[0]) spT_(L, y0 + 41, 1, C(230, 240, 255), t);
    if (y0 + 51 + 6 <= 61 - b && (in->ocity[0] || in->dcity[0])) { snprintf(t, sizeof t, "%s > %s", in->ocity, in->dcity); t[(R - L) / 6] = 0; spT_(L, y0 + 51, 1, C(150, 150, 150), t); }
  }
  dma->subEnd();
}
struct BigPlaneGuard {                                       // draws the plane screen in the top-left 192 x 64, then the extras, whichever way drawPlaneP returns
  const Plane &p; const Info *in; const Track *tk; bool on;
  BigPlaneGuard(const Plane &pp, const Info *ii, const Track *tt) : p(pp), in(ii), tk(tt), on(dma->big()) { if (on) dma->viewTL(); }
  ~BigPlaneGuard() { if (!on) return; dma->viewLegacy(); bigPlaneExtra(p, in, tk); dma->viewLegacy(); }
};
#endif
void drawPlaneP(Plane &p, int idx, int total, const Track *tk) {
  const bool cp = cfg.panels == 2;                          // 2 panels (128 wide): smaller logo, text starts further left
  const int LS = cp ? 32 : 48, LX = cp ? 4 : 8, LY = cp ? 16 : 8, TX = cp ? 38 : 68;
  const int TW = dma->width() - TX - cfg.border;                         // pixels available for text
  Info *in = tk ? (Info *)&tk->inf : (p.call[0] ? findInfo(p.call) : nullptr);
  bool card = tk && (tk->state != 2 || !p.fix);
  bool known = in && in->done && in->airline[0];
  const char *dir = compassFrom(p.lat, p.lon);
  int vs = p.vr > 1.0f ? 1 : (p.vr < -1.0f ? -1 : 0);      // 1 m/s = 197 ft/min: below that counts as level
  char key[260];
  snprintf(key, sizeof key, "%d|%d|%s|%d|%d|%.1f|%s|%s|%s|%s|%d|%s|%d|%d|%d|%d|%d|%d|%s|%d", idx, total, p.call, (int)p.altFt, (int)p.mph,
           p.distMi, in ? in->orig : "", in ? in->dest : "", in ? in->type : "", in ? in->airline : "", in ? in->done : 0, dir, vs, cfg.units, cfg.showVr ? (int)(p.vr * 1.97f) : 0, tk ? (int)tk->state : -1, card ? (int)(time(nullptr) / 60) : 0, cfg.l3Mode, in ? in->reg : "", cfg.l4Mode);
  { int pp = (int)progressNow(in); size_t kl = strlen(key); snprintf(key + kl, sizeof key - kl, "|%d%d|%d|%s|%s", cfg.showCity, cfg.showProg, cfg.showProg ? pp : 0, in ? in->ocity : "", in ? in->dcity : ""); }   // pp: the green part grows about one pixel per 1%
  if (strcmp(key, planeKey) == 0) return;                  // same picture as before
  strcpy(planeKey, key);
#ifdef FW_BIGSIGNS
  BigPlaneGuard bigGuard(p, tk ? (const Info *)&tk->inf : (p.call[0] ? findInfo(p.call) : nullptr), tk);
#endif
  dma->clearScreen();
  dma->setFont(NULL); dma->setTextSize(1); dma->setTextWrap(true);   // always start from the plain font (the splash screen and other screens can leave a smooth font set, which cut the flight number off at the top)
  scrollOn = false;

  char code[8] = "";                                     // airline code for the logo box
  if (known) strlcpy(code, in->airline, sizeof code);
  else if (p.call[0]) { strncpy(code, p.call, 3); code[3] = 0; }
  static const uint8_t PAL[8][3] = {{24,95,165},{160,50,50},{15,110,86},{83,74,183},{186,117,23},{153,53,86},{59,109,17},{68,68,68}};
  int ci = 0; { const Airline *a0 = findAirline(p.call, ""); for (const char *q = a0 ? a0->icao : code; *q; q++) ci += *q; }
  const uint8_t *pc = PAL[ci % 8];
  const Airline *al = findAirline(p.call, (in && in->airline[0]) ? in->airline : "");
  if (in && al != &PRIVATE_AC && strlen(in->identIata) >= 3) {   // regional flight sold under a bigger airline (EDV flies as DL)
    char mk[3] = {in->identIata[0], in->identIata[1], 0};         // marketing airline = first 2 chars of the flight number
    if (!al || strcmp(al->iata, mk) != 0) { const Airline *m = findAirline("", mk); if (m) al = m; }
  }
  char c3[4] = ""; if (p.call[0]) { strncpy(c3, p.call, 3); c3[3] = 0; }
  logoSz = LS; logoX = LX; logoY = LY;
  bool logoOk = drawLogo(al ? al->iata : ((in && in->airline[0]) ? in->airline : ""), c3);
  logoSz = 48; logoX = 8; logoY = 8;
  if (!logoOk) dma->fillRoundRect(LX, LY, LS, LS, 4, C(pc[0], pc[1], pc[2]));
  if (!logoOk && al != &PRIVATE_AC) {                       // remember it so a logo can be added from the Logos page
    const char *mc = al ? (al->iata[0] ? al->iata : al->icao) : ((in && in->airline[0]) ? in->airline : "");
    if (mc[0]) missNote(mc, al ? al->name : "", p.call);
  }
  dma->setTextColor(C(255, 255, 255));
  if (logoOk) {
  } else if (cp) {                                                // small box: just the airline code
    const char *cc2 = (al && al != &PRIVATE_AC) ? al->iata : code;
    int ln = (int)strlen(cc2), sz = ln <= 2 ? 2 : 1;
    dma->setTextSize(sz);
    dma->setCursor(LX + (LS - ln * 6 * sz) / 2, LY + (LS - 7 * sz) / 2); dma->print(cc2);
  } else if (al) {                                                // airline name in the box, 1 or 2 lines
    char b1[10] = "", b2[10] = "";
    const char *bar = strchr(al->box, '|');
    if (bar) { strlcpy(b1, al->box, min((size_t)(bar - al->box) + 1, sizeof b1)); strlcpy(b2, bar + 1, sizeof b2); }
    else strlcpy(b1, al->box, sizeof b1);
    dma->setTextSize(1);
    int y1 = b2[0] ? 8 + 16 : 8 + 20;
    dma->setCursor(8 + (48 - (int)strlen(b1) * 6) / 2, y1); dma->print(b1);
    if (b2[0]) { dma->setCursor(8 + (48 - (int)strlen(b2) * 6) / 2, y1 + 10); dma->print(b2); }
  } else {                                                 // unknown airline: show the code
    dma->setTextSize(2);
    int w = (int)strlen(code) * 12;
    dma->setCursor(8 + (48 - w) / 2, 8 + 16);
    dma->print(code);
  }

  dma->setTextSize(1);
  dma->setTextColor(C(255, 200, 0));
  dma->setCursor(TX, 4);
  char line1[48];
  char fn[14] = "";                                        // flight number with 2-letter airline code, e.g. DL2170
  if (in && in->identIata[0]) strlcpy(fn, in->identIata, sizeof fn);          // FlightAware's own number
  else if (al && al != &PRIVATE_AC) snprintf(fn, sizeof fn, "%s%s", al->iata, p.call + 3);
  else strlcpy(fn, p.call[0] ? p.call : p.icao, sizeof fn);
  if (cfg.fnSpace && al && al != &PRIVATE_AC && strlen(fn) >= 3 && strlen(fn) < 12 && isdigit((unsigned char)fn[2])) {
    memmove(fn + 3, fn + 2, strlen(fn + 2) + 1); fn[2] = ' ';   // DL2170 -> DL 2170 (airline flights only)
  }
  const bool cUnder = cfg.cntPos == 1 && total > 1;
  const bool cityOn = cfg.showCity && !card && in && in->done && (in->ocity[0] || in->dcity[0]);   // names do not fit above the tracked-flight cards
  const int d3 = 0, d4 = 0, cs = cityOn ? 7 : 0;           // with city names the airport codes, journey line and names move up 7 pixels into the empty band under the flight number
  int maxc = TW / 6 - ((total > 1 && !cUnder) ? 3 : 0);   // characters that fit, keeping clear of a top-right counter
  char fnn[14]; strlcpy(fnn, fn, sizeof fnn);              // flight number, with or without the 2-letter airline code
  if (!cfg.alCode && al && al != &PRIVATE_AC && strlen(fnn) > 3 && (fnn[2] == ' ' || isdigit((unsigned char)fnn[2]))) {
    const char *t = fnn + (fnn[2] == ' ' ? 3 : 2); memmove(fnn, t, strlen(t) + 1);
  }
  bool numOnly = cfg.alMode == 2 || (cfg.alMode == 0 && logoOk);   // auto: the logo already names the airline
  if (al && !numOnly) {
    const char *num = fnn;                                 // too long? drop the 2-letter airline code, keep name + number (Southwest 1453)
    if (al != &PRIVATE_AC && cfg.alCode && (int)strlen(al->name) + 1 + (int)strlen(fnn) > maxc && strlen(fnn) > 3) num = fnn + (fnn[2] == ' ' ? 3 : 2);
    if (cfg.alScroll) snprintf(line1, sizeof line1, "%s %s", al->name, num);
    else { int nl = maxc - 1 - (int)strlen(num); if (nl < 3) nl = 3; snprintf(line1, sizeof line1, "%.*s %s", nl, al->name, num); }
  } else strlcpy(line1, fnn, sizeof line1);
  if (cfg.alScroll && (int)strlen(line1) > maxc) {         // still too long: keep the full text and slide it
    scrollOn = true; strlcpy(scrollTxt, line1, sizeof scrollTxt); scrollMax = maxc; scrollX = TX; scrollT0 = millis(); scrollOff = 0;
  }
  line1[maxc] = 0;
  dma->print(line1);
  if (total > 1) {
    dma->setTextColor(C(130, 130, 130));
    if (cUnder) {                                          // tiny counter centered under the logo
      char cb[12]; snprintf(cb, sizeof cb, "%d/%d", idx + 1, total);
      drawMicro(LX + (LS - (int)strlen(cb) * 4) / 2, LY + LS + (cp ? 2 : 1), cb, C(130, 130, 130));
    } else {
      char cb[12]; snprintf(cb, sizeof cb, "%d/%d", idx + 1, total);   // smallest font (3 x 5), right aligned
      drawMicro(dma->width() - 1 - cfg.border - microW(cb), 4, cb, C(130, 130, 130));
    }
  }

  const char *o = (in && in->done && in->orig[0] && strcmp(in->orig, "?")) ? in->orig : "---";
  const char *d = (in && in->done && in->dest[0] && strcmp(in->dest, "?")) ? in->dest : "---";
  {
    static const GFXfont *const FONTS[] = {nullptr, &FWSansBold12, &FWSans12, &FWSansBold9, &FWMonoBold12, &FWSerifBold12, &FWSans6};
    static const int BASE[] = {0, 37, 37, 34, 36, 37, 31};      // text baseline (y) for each font
    int fi = cfg.cityFont; if (fi < 0 || fi > 6) fi = 3;
    if (cp && cfg.cityPlain) fi = 6;                        // 2 panels, plain letters chosen
    uint16_t cc = hexC(cfg.colCity), ic = hexC(cfg.colIcon);
    const int lim = TW;                                     // (j) the whole text width; it was TW - 2
    bool block = (fi == 0);
    int lnX0 = -1, lnX1 = -1, oX = 0, dX = 0;               // journey line ends, and where each code starts
    int16_t bx1 = 0, by1 = 0, bx2 = 0; uint16_t wo = 0, ho = 0, wd = 0, hd = 0;
    const int cb = cityOn ? 1 : 0;                          // with city names the codes sit 1 pixel lower (room under the flight number)
    int gp = 5;                                             // gap on each side of the plane icon (the fit below may close it to 3)
    if (!block) {
      dma->setTextWrap(false);                              // never push a letter onto the next line
      dma->setFont(FONTS[fi]); dma->setTextSize(1);
      dma->getTextBounds(o, 0, 0, &bx1, &by1, &wo, &ho);
      dma->getTextBounds(d, 0, 0, &bx2, &by1, &wd, &hd);
      auto meas = [&](int f) {
        dma->setFont(FONTS[f]); dma->setTextSize(1);
        dma->getTextBounds(o, 0, 0, &bx1, &by1, &wo, &ho);
        dma->getTextBounds(d, 0, 0, &bx2, &by1, &wd, &hd);
      };
      auto need = [&](int g) { return (int)wo + 2 * g + 12 + (int)wd; };
      meas(fi);
      if (need(5) > lim) gp = 3;                            // (j) 1st: close the gaps around the icon
      if (need(gp) > lim && fi == 1) { fi = 2; meas(fi); gp = need(5) > lim ? 3 : 5; }   // (j) 2nd: narrower regular weight (Sans bold choice only)
      if (need(gp) > lim && fi != 3 && fi != 6) { fi = 3; meas(fi); gp = need(5) > lim ? 3 : 5; }   // 3rd: the small bold font
      if (need(gp) > lim && cp && !cfg.cityPlain) block = true;               // two panels: even the small font is too wide, use the blocky font
      if (block) { dma->setFont(NULL); dma->setTextWrap(true); }
    }
    if (block) {                                            // blocky built-in font: size 3 on 3 panels, size 2 on 2 panels
      int sz = cp ? 2 : 3, cw = sz * 6, gap = cp ? 2 : 3, ty = (cp ? 20 : 16) - cs, x0 = cp ? TX : TX - 3;
      dma->setTextSize(sz); dma->setTextColor(cc);
      dma->setCursor(x0, ty);  dma->print(o);
      drawPlaneIcon(x0 + 3 * cw + gap, cp ? ty + 6 : 25 - cs, ic);
      dma->setCursor(x0 + 3 * cw + gap + 12 + gap, ty); dma->print(d);
      oX = x0; dX = x0 + 3 * cw + gap + 12 + gap; lnX0 = x0; lnX1 = dX + 3 * cw - 1;
    } else {
      dma->setTextColor(cc);                                // (the smooth fonts used to skip this and showed the last color drawn)
      int sx = TX;                                          // left edge shared with the airline line and the bottom lines
      dma->setCursor(sx - bx1, BASE[fi] - cs + cb);  dma->print(o);   // minus the letter's own left gap so the ink starts at sx
      drawPlaneIcon(sx + wo + gp, BASE[fi] - 12 - cs + cb, ic);
      dma->setCursor(sx + wo + gp + 12 + gp - bx2, BASE[fi] - cs + cb); dma->print(d);
      dma->setFont(NULL);
      dma->setTextWrap(true);
      oX = sx; dX = sx + wo + gp + 12 + gp; lnX0 = sx; lnX1 = dX + wd - 1;
    }
    const bool routeOk = strcmp(o, "---") != 0 && strcmp(d, "---") != 0;
    if (cfg.showProg && routeOk && lnX0 >= 0) {            // dotted line for the whole trip, green over the part already flown
      const int ly = 39 - cs; float pr = progressNow(in);
      uint16_t dot = C(140, 140, 140), grn = C(0, 220, 0);
      { int rm = dma->width() - cfg.border - 1 - 4; if (lnX1 < rm) lnX1 = rm; }   // the journey line runs at least as far right as the airport pair, with a 4 pixel margin at most
      int done = pr < 0 ? 0 : (int)((lnX1 - lnX0 + 1) * pr / 100.0f + 0.5f);
      for (int x = lnX0; x <= lnX1; x++) { if (x - lnX0 < done) dma->drawPixel(x, ly, grn); else if (((x - lnX0) & 1) == 0) dma->drawPixel(x, ly, dot); }
    }
    if (cityOn && lnX0 >= 0) {                              // smallest print: 3 x 5 pixel capitals, one row below the line
      uint16_t nc = C(150, 150, 150); int rb = dma->width() - cfg.border - 1 - 4; if (lnX1 > rb) rb = lnX1;   // same right end as the journey line
      char nb[17];
      int nmax = ((rb - oX + 1) - 4) / 8; if (nmax > 15) nmax = 15;     // each name gets half the width
      if (nmax > 0 && in->ocity[0]) { strlcpy(nb, in->ocity, nmax + 1); drawMicro(oX, 43 - cs, nb, nc); }                       // origin: left edge
      if (nmax > 0 && in->dcity[0]) { strlcpy(nb, in->dcity, nmax + 1); drawMicro(rb - microW(nb) + 1, 43 - cs, nb, nc); }     // destination: right edge
    }
  }

  if (card) { drawTrackLines(*tk); return; }
  dma->setTextSize(1);
  dma->setTextColor(C(230, 240, 255));
  dma->setCursor(TX, 44 + d3);
  char lead[14]; strlcpy(lead, (in && in->type[0]) ? in->type : "", sizeof lead);
  if (tk && (tk->estIn || tk->schedIn)) {                  // tracked flight in the air: arrival time in place of the aircraft type
    struct tm tl; time_t e = tk->estIn ? tk->estIn : tk->schedIn; localtime_r(&e, &tl);
    snprintf(lead, sizeof lead, "ETA %d:%02d%c", tl.tm_hour % 12 ? tl.tm_hour % 12 : 12, tl.tm_min, tl.tm_hour >= 12 ? 'p' : 'a');
  }
  char l3[40];
  const char *regs = (in && in->reg[0]) ? in->reg : "";
  if (cfg.l3Mode == 1 && regs[0] && !tk) {                 // option: type + registration + distance, no direction
    snprintf(l3, sizeof l3, "%s%s%s %.1f%s", lead, lead[0] ? " " : "", regs, cfg.units ? p.distMi * 1.60934f : p.distMi, cfg.units ? "km" : "mi");
    if ((int)strlen(l3) > TW / 6)                          // too wide (2 panels): drop the aircraft type, keep registration and distance
      snprintf(l3, sizeof l3, "%s %.1f%s", regs, cfg.units ? p.distMi * 1.60934f : p.distMi, cfg.units ? "km" : "mi");
  } else if (cp) snprintf(l3, sizeof l3, tk ? "%s %.0f%s %s" : "%s %.1f%s %s", lead, cfg.units ? p.distMi * 1.60934f : p.distMi, cfg.units ? "km" : "mi", dir);   // tighter on 2 panels
  else    snprintf(l3, sizeof l3, tk ? "%s %.0f %s %s" : "%s  %.1f %s %s", lead, cfg.units ? p.distMi * 1.60934f : p.distMi, cfg.units ? "km" : "mi", dir);
  l3[TW / 6] = 0; dma->print(l3);
  dma->setTextColor(C(180, 180, 180));
  if (vs) {                                                // climb / descend arrow just before the altitude
    uint16_t ac = vs > 0 ? C(90, 220, 90) : C(255, 150, 40);
    if (vs > 0) { dma->drawFastVLine(TX + 2, 54 + d4, 7, ac); dma->drawLine(TX, 56 + d4, TX + 2, 54 + d4, ac); dma->drawLine(TX + 4, 56 + d4, TX + 2, 54 + d4, ac); }
    else        { dma->drawFastVLine(TX + 2, 54 + d4, 7, ac); dma->drawLine(TX, 58 + d4, TX + 2, 60 + d4, ac); dma->drawLine(TX + 4, 58 + d4, TX + 2, 60 + d4, ac); }
  }
  dma->setCursor(vs ? TX + (cp ? 6 : 8) : TX, 54 + d4);                       // no arrow: text starts at the normal left edge
  char l4[36];
  float alt = p.altFt, spd = p.mph;
  if (cfg.units) { alt *= 0.3048f; spd *= 1.60934f; }
  if (cfg.l4Mode == 1) {                                   // compact: 9.4k ft .78M +1800 (abbreviated so altitude, Mach and rate fit together)
    int avail = (dma->width() - cfg.border - (vs ? TX + (cp ? 6 : 8) : TX)) / 6;
    char as[12], ms[10] = "", rs[12] = "";
    if (alt >= 1000.0f) snprintf(as, sizeof as, "%.1fk", alt / 1000.0f); else snprintf(as, sizeof as, "%d", (int)(alt + 0.5f));
    float mc = machOf(p.mph, p.altFt);
    if (p.mph > 1.0f) { if (mc >= 0.995f) snprintf(ms, sizeof ms, "%.2fM", mc); else snprintf(ms, sizeof ms, ".%02dM", (int)(mc * 100.0f + 0.5f)); }
    if (vs && !(tk && tk->vrFake)) snprintf(rs, sizeof rs, "%+d", (int)lroundf(cfg.units ? p.vr * 60.0f : p.vr * 196.85f));
    const char *un = cfg.units ? "m" : "ft";
    snprintf(l4, sizeof l4, "%s %s%s%s%s%s", as, un, ms[0] ? " " : "", ms, rs[0] ? " " : "", rs);   // full
    if ((int)strlen(l4) > avail) snprintf(l4, sizeof l4, "%s%s%s%s%s", as, ms[0] ? " " : "", ms, rs[0] ? " " : "", rs);   // drop the unit
    if ((int)strlen(l4) > avail) snprintf(l4, sizeof l4, "%s %s%s%s", as, un, rs[0] ? " " : "", rs);                       // drop Mach, keep the rate
  } else if (cfg.showVr && vs && !(tk && tk->vrFake)) {          // climbing or descending: altitude and rate (feet per minute, or meters per minute)
    int r = (int)lroundf(cfg.units ? p.vr * 60.0f : p.vr * 196.85f);
    if (cp) snprintf(l4, sizeof l4, "%d%s %+d", (int)(alt + 0.5f), cfg.units ? "m" : "ft", r);
    else snprintf(l4, sizeof l4, "%d %s  %+d %s", (int)(alt + 0.5f), cfg.units ? "m" : "ft", r, cfg.units ? "m/min" : "fpm");
  } else if (cp) snprintf(l4, sizeof l4, "%d%s %d%s", (int)(alt + 0.5f), cfg.units ? "m" : "ft", (int)(spd + 0.5f), cfg.units ? "km/h" : "mph");
  else snprintf(l4, sizeof l4, "%d %s  %d %s", (int)(alt + 0.5f), cfg.units ? "m" : "ft", (int)(spd + 0.5f), cfg.units ? "km/h" : "mph");
  l4[(dma->width() - cfg.border - (vs ? TX + (cp ? 6 : 8) : TX)) / 6] = 0;
  dma->print(l4);
}

// ---- emergency aircraft: alert layout (squawk 7500 hijack, 7600 radio failure, 7700 general emergency) ----
static char emgKey[110] = ""; static int emgPar = -1;
static const char *emgName(uint16_t sq) { return sq == 7500 ? "HIJACK" : (sq == 7600 ? "RADIO FAIL" : "EMERGENCY"); }
static void emgBanner(uint16_t sq, bool on) {                  // flashing red bar across the top
  const int W = dma->width(), b = cfg.border > 0 ? cfg.border : 0;
  char t[28]; snprintf(t, sizeof t, "%s %u", emgName(sq), (unsigned)sq);
  int sz = ((int)strlen(t) * 12 <= W - 2 * b - 6) ? 2 : 1;
  dma->fillRect(b, b, W - 2 * b, 16, on ? C(220, 0, 0) : C(90, 0, 0));
  dma->setFont(NULL); dma->setTextWrap(false); dma->setTextSize(sz); dma->setTextColor(C(255, 255, 255));
  dma->setCursor(b + (W - 2 * b - (int)strlen(t) * 6 * sz) / 2, b + (16 - 7 * sz) / 2); dma->print(t);
}
static void drawEmergency(Plane &p, int idx, int total) {
  Info *in = p.call[0] ? findInfo(p.call) : nullptr;
  const char *dir = compassFrom(p.lat, p.lon);
  const int par = (int)((millis() / 700UL) & 1);
  char key[110];
  snprintf(key, sizeof key, "%s|%u|%d|%d|%.1f|%s|%d|%d|%d|%s|%s|%s", p.call, (unsigned)p.sq, (int)p.altFt, (int)p.mph, p.distMi, dir, (int)(p.vr * 10), cfg.units, idx * 10 + total,
           in ? in->orig : "", in ? in->dest : "", in ? in->type : "");
  const bool full = strcmp(key, emgKey) != 0;
  if (!full && par == emgPar) return;
  emgPar = par;
  if (!full) {                                                 // only the bar flashes
#ifdef FW_BIGSIGNS
    if (dma->big()) dma->viewTL();
#endif
    emgBanner(p.sq, par == 0);
#ifdef FW_BIGSIGNS
    dma->viewLegacy();
#endif
    return;
  }
  strlcpy(emgKey, key, sizeof emgKey); planeKey[0] = 0; scrollOn = false;
#ifdef FW_BIGSIGNS
  BigPlaneGuard bigGuard(p, in, nullptr);
#endif
  dma->clearScreen();
  const int W = dma->width(), b = cfg.border > 0 ? cfg.border : 0, L = b + 2, avail = (W - 2 * b - 4) / 6; const bool km = cfg.units != 0;
  emgBanner(p.sq, par == 0);
  char t[48];
  dma->setFont(NULL); dma->setTextWrap(false);
  dma->setTextSize(2); dma->setTextColor(C(255, 255, 255));                       // flight number or callsign
  { const char *cs = (in && in->identIata[0]) ? in->identIata : (p.call[0] ? p.call : p.icao); strlcpy(t, cs, sizeof t); if ((int)strlen(t) > avail / 2) t[avail / 2] = 0; dma->setCursor(L, b + 18); dma->print(t); }
  if (total > 1) { snprintf(t, sizeof t, "%d/%d", idx + 1, total); drawMicro(W - b - 2 - microW(t), b + 18, t, C(150, 150, 150)); }
  dma->setTextSize(1);
  const char *o = (in && in->done && in->orig[0] && strcmp(in->orig, "?")) ? in->orig : "";
  const char *d = (in && in->done && in->dest[0] && strcmp(in->dest, "?")) ? in->dest : "";
  if (o[0] || d[0]) snprintf(t, sizeof t, "%s%s%s>%s", (in && in->type[0]) ? in->type : "", (in && in->type[0]) ? " " : "", o[0] ? o : "---", d[0] ? d : "---");
  else snprintf(t, sizeof t, "%s", (in && in->type[0]) ? in->type : "ROUTE UNKNOWN");
  t[avail] = 0; dma->setTextColor(C(230, 240, 255)); dma->setCursor(L, b + 35); dma->print(t);
  float alt = p.altFt, spd = p.mph; if (km) { alt *= 0.3048f; spd *= 1.60934f; }
  snprintf(t, sizeof t, "%d%s  %d%s", (int)(alt + 0.5f), km ? "M" : "FT", (int)(spd + 0.5f), km ? "KMH" : "MPH"); t[avail] = 0;
  dma->setTextColor(C(255, 200, 0)); dma->setCursor(L, b + 43); dma->print(t);
  int vr = (int)lroundf(km ? p.vr * 60.0f : p.vr * 196.85f);
  if (p.vr > 1.0f || p.vr < -1.0f) snprintf(t, sizeof t, "%s %+d  %.1f%s %s", p.vr > 0 ? "CLB" : "DSC", vr, km ? p.distMi * 1.60934f : p.distMi, km ? "KM" : "MI", dir);
  else snprintf(t, sizeof t, "LEVEL  %.1f%s %s", km ? p.distMi * 1.60934f : p.distMi, km ? "KM" : "MI", dir);
  t[avail] = 0; dma->setTextColor(C(180, 180, 180)); dma->setCursor(L, b + 51); dma->print(t);
}
void drawPlane(int idx) {
  Plane &p = planes[shownIdx[idx]];
  if (cfg.emgAlert && planeEmg(p)) drawEmergency(p, idx, shownCount);
  else { emgKey[0] = 0; drawPlaneP(p, idx, shownCount, nullptr); }
}
void drawTrackIdx(int k) {                                 // k-th of the tracked flights inside their window
  Track &t = trk[trkAct[k]];
  Plane p; memset(&p, 0, sizeof p);
  strlcpy(p.call, t.inf.call, sizeof p.call);
  p.fix = t.fixOk && t.state == 2;
  if (p.fix) { p.lat = t.lat; p.lon = t.lon; p.altFt = t.altFt; p.mph = t.mph; p.track = t.trackDeg; p.vr = t.vr; p.distMi = distMiles(cfg.lat, cfg.lon, t.lat, t.lon); }
  drawPlaneP(p, k, trkActN, &t);
}

int curBri = -1;                                           // brightness currently sent to the panels
void applyBrightness() {                                   // day brightness, or the night level inside the schedule
  int b = cfg.brightness;
  if (cfg.lsType && lsOn && lsLastOk && millis() - lsLastOk < 15000UL) b = lsBri;   // light sensor reading, when there is one
  struct tm t;
  if (cfg.nightOn && getLocalTime(&t, 0)) {
    int now = t.tm_hour * 60 + t.tm_min;
    bool night = cfg.nightStart <= cfg.nightEnd ? (now >= cfg.nightStart && now < cfg.nightEnd)
                                                 : (now >= cfg.nightStart || now < cfg.nightEnd);   // spans midnight
    if (night) b = cfg.nightBri;
  }
  if (b != curBri) { dma->setBrightness8(b); curBri = b; }
}

unsigned long hwTestUntil = 0; bool hwTestDrawn = false; bool hwTestBars = false;
bool setupHw = false;                                       // hardware not confirmed yet: the display drives one 64 pixel panel (see setup())
int hubClkMHz() { Preferences q; q.begin("fw", true); int v = q.getInt("hclk", 10); q.end(); return (v == 8 || v == 16 || v == 20) ? v : 10; }   // panel clock speed, saved from /hwtest
bool hubPhase() { Preferences q; q.begin("fw", true); bool v = q.getBool("hcph", false); q.end(); return v; }                                         // flip the panel clock phase
String timingFormHtml() {
  int mhz = hubClkMHz(); String h = "<form method='POST' action='/hwtest/timing' style='margin-top:1em;border-top:1px solid #ccc;padding-top:.6em'><h3>Signal timing (advanced)</h3>"
    "<p><small>Only try this if some colors come out wrong on part of the sign (for example the lower half) while the rest is fine. Factory values are 10 MHz and phase not flipped. The display restarts, then shows the color bars.</small></p>"
    "<label>Clock speed<select name='clk'>";
  const int v[4] = {8, 10, 16, 20};
  for (int i = 0; i < 4; i++) h += String("<option value='") + v[i] + "'" + (v[i] == mhz ? " selected" : "") + ">" + v[i] + " MHz" + (v[i] == 10 ? " (factory)" : "") + "</option>";
  h += String("</select></label><label><input type='checkbox' name='cph' value='1'") + (hubPhase() ? " checked" : "") + "> Flip clock phase</label>"
       "<button type='submit'>Save, restart and show the color bars</button></form>";
  return h;
}   // /hwtest: numbered test pattern on the panels
#ifdef FW_BIGSIGNS
void drawHwTestRaw() {                                       // big signs: the chain as wired, panel 1 first. Each panel shows its own up arrow, so a panel mounted upside down shows it pointing down
  static const uint8_t col[6][3] = {{255, 60, 60}, {60, 255, 60}, {70, 120, 255}, {255, 220, 0}, {0, 220, 255}, {255, 80, 255}};
  hw75->clearScreen(); hw75->setFont(NULL);
  for (int i = 0; i < cfg.panels && i < 6; i++) {
    int x0 = i * 64; uint16_t c = C(col[i][0], col[i][1], col[i][2]);
    hw75->drawRect(x0, 0, 64, 64, c); hw75->drawRect(x0 + 1, 1, 62, 62, c);
    hw75->fillTriangle(x0 + 32, 5, x0 + 26, 14, x0 + 38, 14, C(255, 255, 255));
    hw75->setTextSize(5); hw75->setTextColor(C(255, 255, 255)); hw75->setCursor(x0 + 17, 19); hw75->print(i + 1);
  }
  hw75->setTextSize(1);
}
#endif
template <class G> void drawBarsOn(G *g, int w) {          // eight color bars across the sign, the same bars on the upper half (rows 0-31) and the lower half (rows 32-63)
  static const uint8_t col[8][3] = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0}, {0, 255, 255}, {255, 0, 255}, {255, 255, 255}, {128, 128, 128}};
  g->clearScreen();
  for (int i = 0; i < 8; i++) {
    int x0 = i * w / 8, x1 = (i + 1) * w / 8; uint16_t c = C(col[i][0], col[i][1], col[i][2]);
    g->fillRect(x0, 0, x1 - x0, 30, c); g->fillRect(x0, 34, x1 - x0, 30, c);     // a 4 pixel black gap marks the line between the halves
  }
}
void drawHwTest() {                                        // one 64 x 64 tile per panel: colored frame, up arrow, big number
  if (hwTestDrawn) return;
  hwTestDrawn = true;
  if (hwTestBars) {
#ifdef FW_BIGSIGNS
    if (cfg.panels > 3) { drawBarsOn(hw75, cfg.panels * 64); return; }
#endif
    drawBarsOn(dma, dma->width()); return;
  }
#ifdef FW_BIGSIGNS
  if (cfg.panels > 3) { drawHwTestRaw(); return; }
#endif
  int n = dma->width() / 64;
  static const uint8_t col[3][3] = {{255, 60, 60}, {60, 255, 60}, {70, 120, 255}};
  dma->clearScreen(); dma->setFont(NULL);
  for (int i = 0; i < n && i < 3; i++) {
    int x0 = i * 64; uint16_t c = C(col[i][0], col[i][1], col[i][2]);
    dma->drawRect(x0, 0, 64, 64, c); dma->drawRect(x0 + 1, 1, 62, 62, c);
    dma->fillTriangle(x0 + 32, 5, x0 + 26, 14, x0 + 38, 14, C(255, 255, 255));   // points up
    dma->setTextSize(5); dma->setTextColor(C(255, 255, 255)); dma->setCursor(x0 + 17, 19); dma->print(i + 1);
  }
  dma->setTextSize(1);
}
bool apOn = false;                                         // the setup Wi-Fi (FlyoverWall-Setup) is being offered
int setupShown = -1;                                       // what the setup screen currently shows (-1 = nothing)
bool setupScreenWanted() {
  if (apOn && WiFi.status() != WL_CONNECTED) return true;                 // no Wi-Fi: tell the owner how to set it up
  if (WiFi.status() == WL_CONNECTED && !cfg.obDone) return true;          // joined, but setup is not finished yet
  return false;
}
void flipConfirm(int v) {                                  // the owner says which adapter version works: keep it and stop flipping
  cfg.shield = v == 2 ? 2 : 1; flipActive = false;
  Preferences q; q.begin("fw", false); q.putInt("shd", cfg.shield); q.remove("fmap"); q.end();
}
void drawSetupScreen() {                                   // plain instructions on the panels for a board that is not set up
  const bool join = WiFi.status() != WL_CONNECTED;
  const bool known = cfg.ssid.length() > 0 && cfg.ssid != "YOUR_WIFI_NAME";
  String ip = join ? String("192.168.4.1") : WiFi.localIP().toString();
  int key = (join ? 1 : 2) + (known ? 4 : 0) + (cfg.webPass == DEF_WEB_PASS ? 8 : 0) + (int)(ip.length() * 16) + dma->width() * 1000;
  if (key == setupShown) return;
  setupShown = key;
  dma->clearScreen(); dma->setFont(NULL); dma->setTextSize(1);
  if (dma->width() < 100) {                                // one panel (setup mode): short lines, 10 letters or fewer
    auto L = [&](int y, uint16_t c, const char *t) { dma->setTextColor(c); dma->setCursor(0, y); dma->print(t); };
    if (join) {
      L(0, C(255, 220, 0), known ? "NO WI-FI" : "SETUP");
      L(8, C(255, 255, 255), "Join Wi-Fi");
      L(16, C(0, 220, 255), "Flyover"); L(24, C(0, 220, 255), "Wall-Setup");
      L(32, C(170, 170, 170), "Pass:"); L(40, C(170, 170, 170), cfg.webPass == DEF_WEB_PASS ? "password" : "yours");
      L(48, C(255, 255, 255), "Web or app");
      L(56, C(0, 255, 120), "192.168.4.1");
      if (flipActive) drawMicro(38, 34, cfg.shield == 2 ? "MAP V2" : "MAP V1", C(170, 170, 170));
    } else {
      L(0, C(255, 220, 0), "WI-FI OK"); L(8, C(255, 255, 255), "Web or app"); L(16, C(255, 255, 255), "open:");
      if (ip.length() <= 10) L(26, C(0, 255, 120), ip.c_str()); else drawMicro(0, 27, ip.c_str(), C(0, 255, 120));
      L(38, C(255, 255, 255), "or use:");
      drawMicro(0, 48, "FLYOVERWALL", C(0, 220, 255)); drawMicro(0, 55, ".LOCAL", C(0, 220, 255));
    }
    return;
  }
  dma->setTextColor(C(255, 220, 0)); dma->setCursor(2, 1);
  if (join) {
    dma->print(known ? "CAN'T REACH WI-FI" : "FLYOVER WALL SETUP");
    dma->setTextColor(C(255, 255, 255)); dma->setCursor(2, 13); dma->print("1 Join this Wi-Fi:");
    dma->setTextColor(C(0, 220, 255)); dma->setCursor(2, 23); dma->print("FlyoverWall-Setup");
    dma->setTextColor(C(170, 170, 170)); dma->setCursor(2, 33); dma->print(cfg.webPass == DEF_WEB_PASS ? "Password: password" : "Password: your own");
    dma->setTextColor(C(255, 255, 255)); dma->setCursor(2, 45); dma->print("2 Web or app, open:");
    dma->setTextColor(C(0, 255, 120)); dma->setCursor(2, 55); dma->print("192.168.4.1");
    if (flipActive) { dma->setTextColor(C(170, 170, 170)); dma->setCursor(84, 45); dma->print(cfg.shield == 2 ? "Map V2" : "Map V1"); }   // which adapter version this screen is using
  } else {
    dma->print("FINISH SETUP");
    dma->setTextColor(C(255, 255, 255)); dma->setCursor(2, 13); dma->print("Web or app, open:");
    dma->setTextColor(C(0, 255, 120)); dma->setCursor(2, 24); dma->print(ip.c_str());
    dma->setTextColor(C(255, 255, 255)); dma->setCursor(2, 36); dma->print("or use this name:");
    dma->setTextColor(C(0, 220, 255)); dma->setCursor(2, 46); dma->print("flyoverwall.local");
  }
}
// ---------- startup splash (20261217k): logo, name, web address and version, forced for the first 15 seconds ----------
#define SPLASH_MS 15000UL                                  // how long the splash stays up after power-on, while the sign joins Wi-Fi
static const uint8_t SPL_PAL[][3] = {{0,0,0},{255,255,255},{10,30,60},{150,90,255},{220,220,220},{185,185,185},{150,150,150},{115,115,115},{80,80,80}};   // index 0 is off
#define SPL_NPAL (int)(sizeof(SPL_PAL) / sizeof(SPL_PAL[0]))
static const uint8_t SPL_ICON64[64 * 64] PROGMEM = {
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,2,1,1,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,1,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,2,3,3,3,3,2,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,2,3,3,3,3,3,2,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,0,0,0,2,3,3,3,3,3,3,2,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,2,3,3,3,3,3,3,2,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,2,3,3,3,3,3,2,1,1,1,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,2,3,3,3,3,2,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,2,2,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,2,3,3,3,3,2,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,2,3,3,3,3,3,2,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,2,3,3,3,3,3,3,2,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,2,2,2,2,1,1,1,1,0,1,1,1,1,1,1,2,3,3,3,3,3,3,2,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,2,3,3,3,3,2,1,1,0,0,0,1,1,1,1,1,2,3,3,3,3,3,2,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,2,3,3,3,3,3,2,1,0,0,0,0,1,1,1,1,1,2,3,3,3,3,2,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,2,3,3,3,3,3,3,2,0,0,0,0,0,0,1,1,1,1,1,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,2,3,3,3,3,3,3,2,0,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,2,3,3,3,3,3,2,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,3,3,3,3,2,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,6,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,6,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,7,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,7,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,8,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
static const uint8_t SPL_ICON48[48 * 48] PROGMEM = {
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,2,2,0,0,0,0,0,0,0,0,0,0,1,1,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,3,3,2,0,
  0,0,0,0,0,0,0,1,1,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,2,3,3,3,3,2,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,2,3,3,3,3,3,2,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,
  1,1,1,1,1,1,1,1,2,3,3,3,3,3,2,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,2,3,3,3,3,2,1,1,
  1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,2,3,3,2,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,2,2,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,
  1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,0,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,2,3,3,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,
  1,1,1,1,1,2,3,3,3,3,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,2,2,1,1,1,1,1,1,1,1,1,2,3,3,3,3,3,2,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,2,3,3,2,1,1,0,0,1,1,1,2,3,3,3,3,3,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
  1,1,1,1,1,1,0,2,3,3,3,3,2,0,0,0,1,1,1,2,3,3,3,3,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,2,3,3,3,3,3,2,0,0,0,
  0,1,1,1,2,3,3,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,3,3,3,3,3,2,0,0,0,0,0,1,1,1,1,2,2,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,3,3,3,3,2,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,1,2,3,3,2,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,1,1,0,0,0,0,0,
  0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,1,1,1,1,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,1,1,1,0,0,0,0,
  0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,0,
  0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,5,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,5,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,6,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
static bool splashDrawn = false;
static inline bool splashOn() { return !hwTestUntil && !setupHw && millis() < SPLASH_MS; }
static int microW(const char *t) { int w = -1; for (; *t; t++) w += (*t == '.') ? 2 : 4; return w; }
static void splText(const GFXfont *f, const char *t, int x0, int area, int base, uint16_t col) {   // text centered in the area, baseline at base
  int16_t bx, by; uint16_t bw, bh;
  dma->setFont(f); dma->setTextSize(1); dma->getTextBounds(t, 0, 0, &bx, &by, &bw, &bh);
  dma->setTextColor(col); dma->setCursor(x0 + (area - (int)bw) / 2 - bx, base); dma->print(t);
}
static void drawSplash() {
  dma->clearScreen(); dma->setFont(NULL); dma->setTextWrap(false);
  uint16_t pc[SPL_NPAL];
  for (int i = 0; i < SPL_NPAL; i++) pc[i] = C(SPL_PAL[i][0], SPL_PAL[i][1], SPL_PAL[i][2]);
  const bool two = dma->width() < 192;                     // 2 panels (128 wide): smaller plane and type
  const uint8_t *ic = two ? SPL_ICON48 : SPL_ICON64;
  const int n = two ? 48 : 64, oy = two ? 8 : 0;
  for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) { uint8_t v = pgm_read_byte(&ic[y * n + x]); if (v) dma->drawPixel(x, oy + y, pc[v]); }
  const int x0 = two ? 50 : 66, area = two ? 78 : 126;
  splText(two ? &FWSansBold9 : &FWSansBold12, "Flyover", x0, area, 22, C(255, 255, 255));
  splText(two ? &FWSansBold9 : &FWSansBold12, "Wall", x0, area, two ? 38 : 46, C(19, 209, 192));
  const char *url = "flyoverwall.com";
  drawMicro(x0 + (area - microW(url)) / 2, two ? 46 : 53, url, C(30, 170, 160));
  drawMicro(x0 + (area - microW(FW_VERSION)) / 2, two ? 54 : 59, FW_VERSION, C(150, 150, 150));
  dma->setTextWrap(true);
}
void remoteMsgPaint() {                                    // a message from the app: big letters, word-wrapped over the whole sign
  int W = dma->width(), H = dma->height(), len = strlen(remoteMsg);
  int sz = 2, cpl = W / (6 * sz), lines = H / (8 * sz);
  if (len > cpl * lines) { sz = 1; cpl = W / 6; lines = H / 8; }
  dma->clearScreen(); dma->setFont(NULL); dma->setTextSize(sz); dma->setTextColor(C(255, 255, 255)); dma->setTextWrap(false);
  int i = 0, row = 0;
  while (i < len && row < lines) {
    while (i < len && remoteMsg[i] == ' ') i++;
    int n = len - i; if (n > cpl) { n = cpl; if (remoteMsg[i + n] != ' ') { int b = n; while (b > 0 && remoteMsg[i + b - 1] != ' ') b--; if (b > 0) n = b; } }
    dma->setCursor(0, row * 8 * sz);
    for (int k = 0; k < n; k++) dma->write(remoteMsg[i + k]);
    i += n; row++;
  }
}
void drawStatus() {
  if (splashOn()) { if (!splashDrawn) { drawSplash(); splashDrawn = true; } return; }   // (k) the splash owns the panels for the first 15 s
  if (splashDrawn) { splashDrawn = false; dma->clearScreen(); lastMode = -1; setupShown = -1; }
  if (hwTestUntil) {                                       // the panel test pattern from /hwtest
    if ((long)(millis() - hwTestUntil) < 0) { drawHwTest(); return; }
    hwTestUntil = 0; hwTestDrawn = false; dma->clearScreen(); lastMode = -1; setupShown = -1;   // over: back to normal
  }
  if (setupScreenWanted()) { drawSetupScreen(); return; }
  if (setupShown != -1) { setupShown = -1; dma->clearScreen(); lastMode = -1; }   // setup done: back to the normal screens
  if (previewUntil) {                                      // a logo preview from the /logos page
    if ((long)(millis() - previewUntil) < 0) {
      if (!previewDrawn) {
        dma->clearScreen();
        logoVerbose = true; bool ok = drawLogoFile(previewCode); logoVerbose = false;
        dma->setFont(NULL); dma->setTextSize(2); dma->setTextColor(C(255, 255, 255));
        dma->setCursor(70, 18); dma->print(previewCode);
        dma->setTextSize(1); dma->setTextColor(C(150, 150, 150));
        dma->setCursor(70, 40); dma->print(ok ? "logo preview" : "no logo file");
        previewDrawn = true;
      }
      return;
    }
    previewUntil = 0; previewDrawn = false; lastMode = -1;   // preview over: back to normal
  }
  if (remoteMsgUntil) {                                    // a message from the SignHQ app
    if ((long)(millis() - remoteMsgUntil) < 0) { if (!remoteMsgDrawn) { remoteMsgPaint(); remoteMsgDrawn = true; } return; }
    remoteMsgUntil = 0; remoteMsgDrawn = false; lastMode = -1; planeKey[0] = 0; idleKey[0] = 0; idlePx = -1; logSig = -1; idleLast = -1; dma->clearScreen();
  }
  if (spShow.kind && (cfg.signMode == 1 || cfg.signMode == 2)) { rebuildShown(); rebuildTracks(); }   // look again while a screen is up, so a plane can interrupt it
  if (spShow.kind && planeInterrupts()) { spShow.kind = 0; dma->clearScreen(); lastMode = -1; idleKey[0] = 0; idlePx = -1; planeKey[0] = 0; logSig = -1; idleLast = -1; }   // a plane is overhead: it wins
  if (spShowDraw()) return;                                // a sports or stock screen is up
  rebuildShown();
  rebuildTracks();
  if (cfg.signMode == 1 && trkActN == 0) {                 // information board: no planes, no clock
    if (lastMode != -1) { lastMode = -1; dma->clearScreen(); planeKey[0] = 0; infoMsgId = -1; }
    drawInfoIdle(); return;
  }
  int mode = trkActN > 0 ? 3 : (shownCount > 0 ? 1 : (cfg.logOnPanel ? 2 : 0));
  if (mode != lastMode) {                                  // screen type changed: wipe once
    dma->clearScreen(); lastMode = mode;
    idleKey[0] = 0; idlePx = -1; planeKey[0] = 0; logSig = -1; idleLast = -1; infoMsgId = -1;
  }
  if (mode == 3) drawTrackIdx((millis() / (cfg.cycle * 1000UL)) % trkActN);
  else if (mode == 1) drawPlane((millis() / (cfg.cycle * 1000UL)) % shownCount);
  else if (mode == 2) drawLog();
  else if (cfg.signMode == 2) drawInfoIdle();
  else {
#ifdef FW_BIGSIGNS
    dma->viewFull(); drawIdle(); dma->viewLegacy();         // clock, logo and IP address roam over the whole big sign
#else
    drawIdle();
#endif
  }
#ifdef FW_BIGSIGNS
  if ((mode == 1 || mode == 3) && scrollOn) { dma->viewTL(); scrollTick(); dma->viewLegacy(); }
#else
  if ((mode == 1 || mode == 3) && scrollOn) scrollTick();
#endif
}

void drawUpdate(const char *msg, int pct) {
  lastMode = -1;                                           // force a clean redraw afterwards
  dma->clearScreen();
  dma->setTextSize(2);
  dma->setTextColor(C(255, 255, 0));
  dma->setCursor(4, 8);
  dma->print(msg);
  if (pct >= 0) {
    int w = dma->width() - 8;
    dma->drawRect(4, 40, w, 14, C(255, 255, 255));
    dma->fillRect(5, 41, (w - 2) * pct / 100, 12, C(0, 255, 0));
  }
}

// ---------- web updater ----------
static const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head><meta name="viewport" content="width=device-width,initial-scale=1">
<title>FlyoverWall</title>
<style>body{font-family:sans-serif;max-width:560px;margin:1.5em auto;padding:0 1em}
.g{display:grid;grid-template-columns:1fr 1fr;gap:.5em;margin:1em 0}.g a{display:block;background:#eef3f8;border-radius:6px;padding:.8em;text-decoration:none;color:#123a5c;font-weight:bold}
.ad{background:#123a5c;color:#fff;border-radius:8px;padding:1em;margin:1.4em 0}.ad a.b{display:inline-block;background:#e07000;color:#fff;padding:.5em 1em;border-radius:5px;text-decoration:none;font-weight:bold;margin-top:.5em}</style></head><body>
<h2>FlyoverWall</h2>
<p>Version: )HTML" FW_VERSION R"HTML(</p>
<p>Your sign is running. Pick a page:</p>
<div class="g"><a href="/settings">Settings<br><small>Display, colors, Wi-Fi</small></a><a href="/location">Location<br><small>Where the sign looks</small></a><a href="/filters">Filters<br><small>Which flights show</small></a><a href="/airlines">Airlines<br><small>Names and colors</small></a><a href="/logos">Logos<br><small>Airline logos</small></a><a href="/track">Tracking<br><small>Follow a flight</small></a><a href="/system">System<br><small>Firmware update, backup, log, password, keys</small></a></div>
<div class="ad"><b>Run your sign from your iPhone with SignHQ</b><br>Find your sign on your Wi-Fi, set it up and change its settings from the app. It is free to use at home. A paid subscription adds remote access, so you can manage your sign when you are away from your home Wi-Fi.<br><a class="b" href="https://signhq.app" target="_blank">Get SignHQ at signhq.app</a></div>
)HTML" FW_FOOT R"HTML(</body></html>
)HTML";

// ---------- menu bar: stays at the top of every page while the page itself scrolls ----------
static const char NAV_HTML[] PROGMEM =
  "<style>#fwnav{position:sticky;top:0;z-index:9999;background:#123a5c;margin:0 0 1em;padding:.3em .3em;display:flex;flex-wrap:wrap;gap:.15em;font:13px sans-serif}"
  "#fwnav a{color:#fff;text-decoration:none;padding:.35em .5em;border-radius:4px;flex:1 1 auto;text-align:center}#fwnav a:hover,#fwnav a.on{background:#2a5a86}#fwnav a.h{background:#e07000;font-weight:bold}</style>"
  "<div id='fwnav'><a class='h' href='/'>Home</a><a href='/settings'>Settings</a><a href='/location'>Location</a><a href='/filters'>Filters</a><a href='/airlines'>Airlines</a>"
  "<a href='/logos'>Logos</a><a href='/track'>Tracking</a><a href='/system'>System</a><a href='https://signhq.app' target='_blank'>SignHQ</a></div>"
  "<script>var fwl=document.querySelectorAll('#fwnav a');var fwp=location.pathname;if(['/log','/password','/terms','/about','/hwtest','/update'].indexOf(fwp)>=0)fwp='/system';for(var fwi=0;fwi<fwl.length;fwi++){if(fwl[fwi].pathname==fwp&&fwi>0)fwl[fwi].className='on';}</script>";
void sendNavPage(const char *page) {                       // sends a whole page with the menu bar added right after its <body> tag
  const char *b = strstr(page, "<body");
  const char *e = b ? strchr(b, '>') : nullptr;
  if (!e) { server.send(200, "text/html", page); return; }
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page, (size_t)(e + 1 - page));
  server.sendContent_P(NAV_HTML);
  server.sendContent(e + 1);
  server.sendContent("");
}

bool checkAuth() { flipTouched = true; return server.authenticate(OTA_USER, cfg.webPass.c_str()); }   // any visit to a page pauses the version flipping


// ---------- settings page ----------
String usageHtml() {                                       // credit counter shown on the settings and log pages
  unsigned long used = millis() - aeroDayStart, left = used > 86400000UL ? 0 : 86400000UL - used;
  String b = String("<p style='background:#eef;padding:.5em;border-radius:4px;font-size:.9em'><b>Usage</b><br>OpenSky credits left today: ") + (osCreditsLeft >= 0 ? String(osCreditsLeft) : String("not known yet")) + " &middot; checks since boot: " + osPolls
    + "<br>FlightAware lookups: " + aeroCallsToday + " of " + cfg.aeroCap + " allowed &middot; counter resets in " + (left / 3600000UL) + " h " + ((left / 60000UL) % 60) + " min"
    + "<br>Free route lookups (adsbdb): " + ((cfg.terms & 128) ? String(adsbToday) + " today" : String("off"));
#ifdef FW_MINER
  b += "<br>Bitcoin miner: " + esc(mnSummary());
#endif
  b += String("<br>Processor use: core 0 ") + cpuPct[0] + "%, core 1 " + cpuPct[1] + "% (estimate)"
    + "<br>Memory free: " + fmtBytes(ESP.getFreeHeap()) + ", lowest " + fmtBytes(ESP.getMinFreeHeap()) + ", largest block " + fmtBytes(ESP.getMaxAllocHeap())
    + (ESP.getPsramSize() ? String(", extra memory free ") + fmtBytes(ESP.getFreePsram()) : String("")) + "</p>";
  String o = "";
  if (!logoReady) o += "<p style='background:#fdd;padding:.5em;border-radius:4px'><b>Logo storage could not be read.</b> Your saved logos have not been erased. If a restart does not fix it, you can <form method='POST' action='/logos/format' style='display:inline' onsubmit=\"return confirm('Erase all saved logos and format the storage?')\"><button type='submit'>format it (erases logos)</button></form></p>";
  if (!cfg.obDone) o += "<p style='background:#def;padding:.5em;border-radius:4px'><b>Setup is not finished.</b> <a href='/setup?s=0'>Continue setup</a></p>";
  if ((cfg.terms & 7) != 7) o += "<p style='background:#ffd;padding:.5em;border-radius:4px'><b>Services are waiting for you.</b> Each online service stays off until you accept its terms. <a href='/terms'>Review and accept</a></p>";
  if (cfg.webPass == DEF_WEB_PASS) o += "<p style='background:#fdd;padding:.5em;border-radius:4px'><b>Change the password.</b> This board still uses the factory password. <a href='/password'>Change it now</a></p>";
  if (!cfg.osId.length() || !cfg.osSecret.length()) o += "<p style='background:#ffd;padding:.5em;border-radius:4px'>No OpenSky keys yet. Add your own on <a href='/settings'>Settings</a> (see <a href='/about'>About</a>).</p>";
  if (!cfg.aeroKey.length()) o += "<p style='background:#ffd;padding:.5em;border-radius:4px'>No FlightAware key yet, so routes and tracked flights are off. Add yours on <a href='/settings'>Settings</a>.</p>";
  return o + b;
}
String esc(String s) { s.replace("&", "&amp;"); s.replace("<", "&lt;"); s.replace(">", "&gt;"); s.replace("\"", "&quot;"); return s; }
String wifiPickerHtml(const String &raw) {                // a list of nearby Wi-Fi networks; the typing box stays for hidden networks and for browsers without scripts
  String cur = raw, js = raw;                              // cur goes into an HTML attribute, js into a script string
  cur.replace("&", "&amp;"); cur.replace("'", "&#39;"); cur.replace("<", "&lt;"); cur.replace(">", "&gt;");
  js.replace("\\", "\\\\"); js.replace("'", "\\'"); js.replace("<", "\\x3c"); js.replace("\r", ""); js.replace("\n", "");
  String h = "<label>Wi-Fi network<select id='wsel' onchange='wPick()'><option value=''>Looking for networks...</option></select></label>"
             "<p style='margin:.2em 0'><button type='button' onclick='wScan()'>Scan again</button> <small>The display only sees 2.4 GHz networks.</small></p>"
             "<label id='woth'>Wi-Fi name<input name='ssid' id='wssid' value='" + cur + "' autocomplete='off'></label>";
  h += "<script>var wCur='" + js + "';";
  h += R"X(
function wPick(){var s=document.getElementById('wsel'),i=document.getElementById('wssid'),o=document.getElementById('woth');
if(s.value==='\u0001'){o.style.display='';i.value='';i.focus();}else if(s.value!==''){o.style.display='none';i.value=s.value;}else{o.style.display='none';i.value=wCur;}}
function wScan(){var s=document.getElementById('wsel');s.innerHTML='';var a=document.createElement('option');a.value='';a.textContent='Scanning (about 5 seconds)...';s.appendChild(a);
fetch('/wifi/scan').then(function(r){return r.json();}).then(function(l){s.innerHTML='';var f=document.createElement('option');f.value='';f.textContent=wCur?'Keep '+wCur:'Choose your Wi-Fi...';s.appendChild(f);
l.forEach(function(n){var o=document.createElement('option');o.value=n.s;o.textContent=n.s+'  -  '+['weak','fair','good','strong'][n.q]+(n.l?'':', open');s.appendChild(o);if(n.s===wCur)o.selected=true;});
var x=document.createElement('option');x.value='\u0001';x.textContent='Other (type the name)...';s.appendChild(x);wPick();}).catch(function(){s.innerHTML='';var x=document.createElement('option');x.value='\u0001';x.textContent='Other (type the name)...';s.appendChild(x);s.value='\u0001';wPick();});}
wScan();
)X";
  h += "</script>";
  return h;
}
String fld(const char *label, const char *name, const String &val, const char *type, const char *ph, const char *step) {
  return String("<label>") + label + "<input type='" + type + "' step='" + step + "' name='" + name + "' value='" + esc(val) + "' placeholder='" + ph + "'></label>";
}
String colorFld(const char *label, const char *name, uint32_t c) {
  char b[8]; snprintf(b, sizeof b, "#%06X", (unsigned)(c & 0xFFFFFF));
  return String("<label>") + label + "<input type='color' name='" + name + "' value='" + b + "' style='width:5em;height:2.2em'></label>";
}
String chk(const char *label, const char *name, bool on) {
  return String("<label class='c'><input type='checkbox' name='") + name + "' value='1'" + (on ? " checked" : "") + "> " + label + "</label>";
}
// ---- Settings: what the sign shows (tab 1) and which flights (tab 2), with fields that appear only when they matter ----
static String uxStyle() {
  return F("<style>.mc{display:block;border:1px solid #ccc;border-radius:6px;padding:.5em .8em;margin:.4em 0}.mc small{display:block;margin-left:1.6em}.sumx{background:#f3f7fb;border-left:3px solid #123a5c;padding:.5em .7em;margin:.6em 0;font-size:.92em}.wn{margin-top:.4em;color:#8a4b00;background:#fff3cd;padding:.3em .5em;border-radius:4px}</style>");
}
static String uxSumDiv() {
  return String("<div class='sumx' data-os='") + (((cfg.terms & 1) && cfg.osId.length() && cfg.osSecret.length()) ? "1" : "0") + "' data-fa='" + ((cfg.aeroKey.length() && (cfg.terms & 2)) ? "1" : "0") + "'></div>";
}
String signModeHtml() {
  auto card = [&](int v, const char *t, const char *d) { return String("<label class='mc'><input type='radio' name='smd' value='") + v + "'" + (cfg.signMode == v ? " checked" : "") + "> <b>" + t + "</b><small>" + d + "</small></label>"; };
  String h = uxStyle();
  h += F("<h3>What the sign shows</h3>");
  h += uxSumDiv();
  h += card(0, "Planes overhead (default)", "Flights over your house. The optional screens on tab 4 step in on their timers.");
  h += card(1, "Information board only", "No planes. Sports, stocks and airport weather loop all the time.");
  h += card(2, "Information board, planes interrupt", "The same loop, and a plane takes over while it is overhead.");
  h += card(3, "Tracked flights only", "Only the flights you follow on the Track page. Needs a FlightAware key, not OpenSky.");
  h += String("<div id='r_tka'>") + chk("Also show my tracked flights in the other modes", "tka", cfg.trkAlso) + "</div>";
  h += F("<div id='r_board'><p><b>Screens on the information board</b> <small>(uses the teams, stocks and airports set up on tab 4)</small></p>");
  h += chk("Sports scores (your teams)", "isr1", cfg.infoSrc & 1);
  h += chk("Stock quotes", "isr2", cfg.infoSrc & 2);
  h += chk("Airport weather", "isr4", cfg.infoSrc & 4);
  if (cfg.signMode != 0 && cfg.signMode != 3 && !infoConfigured()) h += F("<p class='wn'><small>Nothing to show yet: pick teams, stocks or airports on tab 4 and accept their terms.</small></p>");
  h += F("</div>");
  return h;
}
String flightsHtml() {
  auto opt = [&](int v, int cur, const char *t) { return String("<option value='") + v + "'" + (cur == v ? " selected" : "") + ">" + t + "</option>"; };
  String h = F("<div id='r_flt'><h3>Which flights to show</h3>");
  h += uxSumDiv();
  h += F("<p><small>These choices narrow down the flights overhead. The Include and Exclude lists on the <a href='/filters'>Filters page</a> still apply on top.</small></p>");
  h += String("<label>Show<select name='fm'>") + opt(0, cfg.fltMode, "All flights in range (default)") + opt(1, cfg.fltMode, "Only flights to or from certain airports (up to 5)") + opt(2, cfg.fltMode, "Only aircraft registered in certain countries (up to 5)") + opt(3, cfg.fltMode, "Emergency aircraft only") + "</select></label>";
  h += String("<div id='r_fap'>") + fld("Airports (3-letter codes, for example MCI, OJC, DEN)", "fap", cfg.fltAp, "text", "MCI, OJC", "") + "<p><small>Each flight is held back until FlightAware reports its route.</small></p></div>";
  h += String("<div id='r_fct'>") + fld("Countries (as OpenSky names them, for example United States, Canada)", "fct", cfg.fltCt, "text", "United States", "") + "<p><small>This is the country the aircraft is registered in, which is not always where it is flying.</small></p></div>";
  h += String("<div id='r_ffk'><label>Narrow down by<select name='ffk'>") + opt(0, cfg.focusKind, "A mix of all aircraft and airlines (default)") + opt(1, cfg.focusKind, "Only these aircraft types") + opt(2, cfg.focusKind, "Only these airlines") + "</select></label></div>";
  h += String("<div id='r_ffl'><label id='l_ffl'>Aircraft types <small>(up to 10; for example B738, A32*, C172 or DL, WN, UPS)</small><input type='text' name='ffl' maxlength='120' value='") + esc(cfg.focusList) + "'></label></div>";
  h += chk("Emergency aircraft always show, in an alert layout, whatever the choices above say", "emg", cfg.emgAlert);
  h += F("</div>");
  return h;
}
static String spSelEvery(const char *label, const char *name, int cur) {
  static const int V[6] = {0, 15, 30, 60, 90, 120};
  String o = String("<label>") + label + "<select name='" + name + "'>";
  for (int i = 0; i < 6; i++) o += String("<option value='") + V[i] + "'" + (V[i] == cur ? " selected" : "") + ">" + (V[i] ? (String("Every ") + V[i] + " minutes") : String("Off")) + "</option>";
  return o + "</select></label>";
}
static void spgFlush(String &h, bool &started, bool force) {   // sends the part of a long page built so far, so the whole page never has to sit in memory at once
  if (!force && h.length() < 1800) return;
  if (!started) {
    const char *b = strstr(h.c_str(), "<body"); const char *e = b ? strchr(b, '>') : nullptr;
    server.setContentLength(CONTENT_LENGTH_UNKNOWN); server.send(200, "text/html", "");
    started = true;
    if (e) { server.sendContent(h.c_str(), (size_t)(e + 1 - h.c_str())); server.sendContent_P(NAV_HTML); server.sendContent(e + 1); }
    else server.sendContent(h);
  } else server.sendContent(h);
  h = "";
}
void sendSettings(const String &msg) {
  bool fl0 = false;
  String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>"
    "body{font-family:sans-serif;max-width:520px;margin:1em auto;padding:0 1em}label{display:block;margin:.6em 0 .2em;font-size:.9em}"
    "input[type=text],input[type=number],input[type=password],input[type=time]{width:100%;padding:.5em;font-size:1em;box-sizing:border-box}"
    "label.c{margin:.5em 0}h3{margin-top:1.4em;border-bottom:1px solid #ccc}button{padding:.7em 1.4em;font-size:1em;margin-top:1em}"
    ".ok{color:#070}small{color:#666}.sec{display:none}body.t1 .sec.t1,body.t2 .sec.t2,body.t3 .sec.t3,body.t4 .sec.t4,body.t5 .sec.t5{display:block}body:not(.sa) .adv{display:none!important}#tb{position:sticky;top:2.6em;z-index:50;background:#fff;padding:.4em 0;display:flex;flex-wrap:wrap;gap:.3em;border-bottom:1px solid #ccc}#tb button{margin:0;padding:.5em .8em;font-size:.95em;border:1px solid #9ab;border-radius:6px;background:#eef3f8}#tb button.on{background:#123a5c;color:#fff}.sv{position:sticky;bottom:0;background:#fff;border-top:1px solid #ccc;padding:.4em 0;z-index:40}.sv button{margin:0;background:#06c;color:#fff;border:0;border-radius:6px}.help{background:#f3f7fb;border-left:3px solid #2a5a86;padding:.4em .7em;margin:.6em 0;font-size:.9em}h4{margin:1.1em 0 .2em}</style><noscript><style>.sec,.adv{display:block!important}</style></noscript></head><body class='t1'><h2>FlyoverWall settings</h2><p><small>v" FW_VERSION
    " &middot; <a href='/system'>System</a> &middot; <a href='/log'>Log</a></small></p>");
  if (msg.length()) h += "<p class='ok'><b>" + msg + "</b></p>";
  spgFlush(h, fl0, false);
  h += F("<form method='GET' action='/setup'><input type='hidden' name='s' value='1'><button type='submit' style='background:#06c;color:#fff;border:0;border-radius:6px;margin-top:0'>Redo Setup Wizard</button></form>");
  spgFlush(h, fl0, false);
  h += usageHtml();
  spgFlush(h, fl0, false);
  h += F("<p><a href='/airlines'>Edit airline names and associations</a> &middot; <a href='/logos'>Logos</a> &middot; <a href='/filters'>Include and exclude lists</a> &middot; <a href='/track'>Track flights</a> &middot; <a href='/password'>Password and reset</a> &middot; <a href='/system'>System, data use and keys</a> &middot; <a href='/setup?s=1'>Redo Setup Wizard</a> &middot; <a href='/terms'>Service terms</a> &middot; <a href='/about'>About and licenses</a></p>");
  spgFlush(h, fl0, false);
  h += F("<div id='tb'><button type='button' data-t='1'>1 Start</button><button type='button' data-t='2'>2 Planes</button><button type='button' data-t='3'>3 Display</button><button type='button' data-t='4'>4 Screens</button><button type='button' data-t='5'>5 Network and keys</button></div>"
         "<label class='c'><input type='checkbox' id='sa'> Show advanced settings (timing, pins, light sensor, fonts and more)</label>"
         "<p class='help' id='hp'></p>"
         "<form id='sf' novalidate method='POST' action='/settings'><div class='sec t1'>");
  h += F("<h3>Search area</h3><p><a href='/location'>Find location by ZIP code, address or map, or draw a fence</a></p>");
  if (fenceN >= 3) h += "<p><small>A drawn fence with " + String(fenceN) + " corners is active. It replaces the radius below.</small></p>";
  spgFlush(h, fl0, false);
  h += fld("Latitude", "lat", String(cfg.lat, 4), "number", "", "0.0001");
  spgFlush(h, fl0, false);
  h += fld("Longitude", "lon", String(cfg.lon, 4), "number", "", "0.0001");
  spgFlush(h, fl0, false);
  h += fld(cfg.units ? "Radius, kilometers (1 km = 0.62 mi)" : "Radius, miles (1 mi = 1.61 km)", "rad", String(cfg.units ? cfg.radius * 1.60934f : cfg.radius, 1), "number", "", "0.5");
  spgFlush(h, fl0, false);
  h += String("<input type='hidden' name='ru' value='") + (cfg.units ? "1" : "0") + "'>";
  spgFlush(h, fl0, false);
  h += tzFieldsHtml();
  spgFlush(h, fl0, false);
  h += F("<div class='adv'>");
  h += String("<label>Time server (NTP)<input name='ntp1' list='ntps' maxlength='60' value='") + esc(cfg.ntp1) + "'></label>"
       "<label>Backup time server<input name='ntp2' list='ntps' maxlength='60' value='" + esc(cfg.ntp2) + "'></label>"
       "<datalist id='ntps'><option value='pool.ntp.org'><option value='time.nist.gov'><option value='time.google.com'><option value='time.cloudflare.com'><option value='time.windows.com'><option value='time.apple.com'><option value='time.aws.com'></datalist>"
       "<p><small>Pick one from the list or type any NTP server name or address (your router may offer one). Default: pool.ntp.org with time.nist.gov as backup. Leave both blank to go back to the default.</small></p>";
  spgFlush(h, fl0, false);
  h += F("</div></div>");
  h += F("<div class='sec t2'>");
  h += flightsHtml();
  h += F("</div>");
  h += F("<div class='sec t2'>");
  h += F("<h3>Which planes to show and how each one looks</h3>");
  h += chk("Include planes on the ground", "gnd", cfg.showGround);
  spgFlush(h, fl0, false);
  h += chk("Hide airline flights (passenger and cargo)", "hc", cfg.hideComm);
  spgFlush(h, fl0, false);
  h += chk("Hide military flights (US military codes and callsigns)", "hm", cfg.hideMil);
  spgFlush(h, fl0, false);
  h += chk("Hide private planes (N-number callsigns)", "hp", cfg.hidePriv);
  spgFlush(h, fl0, false);
  h += chk("Space between airline code and flight number (DL 2170)", "fsp", cfg.fnSpace);
  spgFlush(h, fl0, false);
  h += String("<label>Airline line<select name='alm'><option value='0'") + (cfg.alMode == 0 ? " selected" : "") + ">Auto: flight number only when a logo shows, name and number otherwise</option><option value='1'" + (cfg.alMode == 1 ? " selected" : "") + ">Always airline name and number</option><option value='2'" + (cfg.alMode == 2 ? " selected" : "") + ">Always flight number only</option></select></label>";
  spgFlush(h, fl0, false);
  h += String("<label>Third line<select name='l3m'><option value='0'") + (cfg.l3Mode == 0 ? " selected" : "") + ">Aircraft type, distance and direction (default)</option><option value='1'" + (cfg.l3Mode == 1 ? " selected" : "") + ">Aircraft type, registration and distance (no direction)</option></select></label><p><small>Registration comes from FlightAware, so it needs your FlightAware key. Without it, or when FlightAware has none, the default line is used.</small></p>";
  spgFlush(h, fl0, false);
  h += chk("Keep the 2-letter airline code in the flight number (DL1234)", "alc", cfg.alCode);
  spgFlush(h, fl0, false);
  h += chk("Scroll the airline line when it is too long", "als", cfg.alScroll);
  spgFlush(h, fl0, false);
  h += String("<label>Flight counter (1/3)<select name='cnp'><option value='0'") + (cfg.cntPos == 0 ? " selected" : "") + ">Upper right</option><option value='1'" + (cfg.cntPos == 1 ? " selected" : "") + ">Small, under the logo</option></select></label>";
  spgFlush(h, fl0, false);
  h += chk("Only show flights with a known origin and destination", "route", cfg.needRoute);
  spgFlush(h, fl0, false);
  h += F("<h3>Altitude, speed and kinds of aircraft</h3><small>0 = no limit. Entered in feet and mph (1 ft = 0.3048 m, 1 mph = 1.61 km/h). Planes on the ground are not affected by these limits.</small>");
  spgFlush(h, fl0, false);
  h += fld("Hide planes below (ft)", "mina", String(cfg.minAlt), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Hide planes above (ft)", "maxa", String(cfg.maxAlt), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Hide planes slower than (mph)", "minm", String(cfg.minMph), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Hide planes faster than (mph)", "maxm", String(cfg.maxMph), "number", "", "");
  spgFlush(h, fl0, false);
  h += F("<p>Show these kinds of aircraft:</p>");
  { const char *kn[] = {"Large and heavy jets (airliners)", "Small jets and turboprops", "Light planes", "Helicopters", "High-performance and military jets", "Other and unknown (gliders, balloons, drones, planes with no category)"};
    for (int i = 0; i < 6; i++) { char nm[3] = {'k', (char)('0' + i), 0}; h += chk(kn[i], nm, (cfg.catMask >> i) & 1); } }
  spgFlush(h, fl0, false);
  h += F("</div>");
  h += F("<div class='sec t2 adv'>");
  h += F("<h3>Timing and lookup limits</h3>");
  spgFlush(h, fl0, false);
  h += fld("OpenSky check every (seconds, min 15)", "poll", String(cfg.poll), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Seconds per plane when several are in range", "cyc", String(cfg.cycle), "number", "", "");
  { String o = F("<label>Keep a plane on screen after it leaves the area<select name='hld'>"); static const int hv[] = {0, 5, 10, 15, 30, 45, 60};
    for (int i = 0; i < 7; i++) o += String("<option value='") + hv[i] + "'" + (cfg.holdSec == hv[i] ? " selected" : "") + ">" + (hv[i] ? String(hv[i]) + " seconds" : String("Off")) + "</option>";
    o += F("</select></label><small>Optional. Off removes a plane at the first check that no longer sees it.</small>"); h += o; }
  spgFlush(h, fl0, false);
  h += fld("FlightAware lookups per day, max", "cap", String(cfg.aeroCap), "number", "", "");
  h += chk("Also look up private (N-number) aircraft (uses many more FlightAware lookups and rarely finds a route)", "apv", cfg.aeroPriv);
  spgFlush(h, fl0, false);
  h += F("</div>");
  h += F("<div class='sec t3'>");
  h += F("<h3>Display</h3>");
  spgFlush(h, fl0, false);
  h += F("<label>Units on the display<select name='unt'><option value='0'");
  spgFlush(h, fl0, false);
  h += cfg.units == 0 ? " selected" : ""; h += F(">Miles, feet, mph</option><option value='1'"); h += cfg.units == 1 ? " selected" : ""; h += F(">Kilometers, meters, km/h</option></select></label>");
  spgFlush(h, fl0, false);
  h += chk("Show climb or descent rate (fpm, or m/min) instead of speed while climbing or descending", "svr", cfg.showVr);
  spgFlush(h, fl0, false);
  h += chk("Show city names under the airport codes (smallest print; the airport codes and line move up a little to make room)", "scy", cfg.showCity);
  spgFlush(h, fl0, false);
  h += chk((String("Show today's weather beside the clock screensaver (icon, high, low and chance of rain or snow). Weather comes from Open-Meteo.com") + ((cfg.terms & 8) ? "." : ". <b>It stays off until you accept their terms on the <a href='/terms'>Terms page</a>.</b>")).c_str(), "wxo", cfg.wxOn);
  spgFlush(h, fl0, false);
  h += chk("Show the journey line under the airport pair: dotted for the whole trip, turning green as the flight progresses", "spg", cfg.showProg);
  spgFlush(h, fl0, false);
  h += String("<label>Bottom line<select name='l4m'><option value='0'") + (cfg.l4Mode == 0 ? " selected" : "") + ">Normal: altitude and speed (or rate, per the box above)</option><option value='1'" + (cfg.l4Mode == 1 ? " selected" : "") + ">Compact: altitude 9.4k, Mach .78M and climb or descent rate together</option></select></label><p><small>Mach is estimated from ground speed, so wind makes it approximate. On 2 panels the unit, then the Mach figure, drop out when the line is too long.</small></p>";
  spgFlush(h, fl0, false);
  h += fld("Brightness (5-255)", "bri", String(cfg.brightness), "number", "", "");
  spgFlush(h, fl0, false);
  h += F("</div>");
  h += F("<div class='sec t1'>");
  h += signModeHtml();
  h += F("</div>");
  h += F("<div class='sec t4'>");
  h += F("<h3>Sports and stock screens</h3><p><small>Off by default. At the times you choose, the sign steps in front of the planes or the clock to show a game or market quotes. Scores come from ESPN's and MLB's public feeds, quotes from Twelve Data with your own free key. These feeds are unofficial and meant for personal, non-commercial use, so each stays off until you accept its terms on the <a href='/terms'>Terms page</a>.</small></p>");
  if (!(cfg.terms & 16) && cfg.spEvery) h += F("<p style='background:#ffd;padding:.4em'><small>Sports are waiting for you to accept the ESPN and MLB terms.</small></p>");
  if (!(cfg.terms & 32) && cfg.stEvery) h += F("<p style='background:#ffd;padding:.4em'><small>Stocks are waiting for you to accept the Twelve Data terms.</small></p>");
  spgFlush(h, fl0, false);
  h += spSelEvery("Show my teams' games", "spe", cfg.spEvery);
  spgFlush(h, fl0, false);
  h += String("<label>When one of my games is live<select name='spl'><option value='0'") + (cfg.spLive == 0 ? " selected" : "") + ">Off: no extra screens</option><option value='1'" + (cfg.spLive == 1 ? " selected" : "") + ">Show it every 5 minutes</option><option value='2'" + (cfg.spLive == 2 ? " selected" : "") + ">Show it every 5 minutes, only on the clock screensaver</option></select></label>";
  spgFlush(h, fl0, false);
  h += spSelEvery("Show stock quotes", "ste", cfg.stEvery);
  spgFlush(h, fl0, false);
  h += chk("Show these screens even while a plane is on the display (otherwise only on the clock screensaver)", "spo", cfg.spOver);
  spgFlush(h, fl0, false);
  h += fld("Seconds each screen stays up (5-30)", "spd", String(cfg.spDwell), "number", "", "1");
  spgFlush(h, fl0, false);
  h += "<label>My teams (up to 4). Each shows its live game, or the next or last one within about 24 hours.</label><input type='hidden' name='spt' id='spt' value='" + esc(cfg.spTeams) + "'><div id='spC'></div>"
       "<select id='spL'></select> <select id='spS'></select><br><input type='text' id='spA' placeholder='or type an abbreviation, e.g. KC' style='width:60%'> <button type='button' id='spAdd' style='margin:0'>Add</button><p><small id='spM'></small></p><script src='/sports.js'></script>";
  spgFlush(h, fl0, false);
  h += fld("Stock symbols (up to 5, separated by commas)", "sts", cfg.stSyms, "text", "SPY,QQQ,DIA", "");
  { String kl = String("Twelve Data API key ") + (cfg.stKey.length() ? "(saved; leave empty to keep it, or type a dash to remove it)" : "(free key from twelvedata.com)"); h += fld(kl.c_str(), "stk", "", "password", "", ""); }
  spgFlush(h, fl0, false);
  h += F("<p><small>Free Twelve Data keys allow 800 quotes a day, plenty for this. Indexes are often not on the free plan, so the default symbols are index funds (SPY, QQQ, DIA).</small></p>");
  if (spMsg[0]) h += String("<p><small>Last check: ") + esc(spMsg) + "</small></p>";
  spgFlush(h, fl0, false);
  h += F("<p><small>After saving: <a href='/spshow?k=1'>show my teams now</a> &middot; <a href='/spshow?k=2'>show stocks now</a></small></p>");
  spgFlush(h, fl0, false);
  h += F("<h3>Airport weather screens</h3><p><small>Off by default. At the times you choose, the sign shows airport weather for the airports you type below: METAR (current conditions), TAF (forecast), runway headwind and crosswind, and sunrise and sunset. Data comes from NOAA's Aviation Weather Center. It is for interest only, not for flight planning or any safety decision. The source stays off until you accept its terms on the <a href='/terms'>Terms page</a>.</small></p>");
  if (!(cfg.terms & 64) && cfg.avEvery) h += F("<p style='background:#ffd;padding:.4em'><small>Aviation weather is waiting for you to accept the NOAA terms.</small></p>");
  h += spSelEvery("Show aviation weather", "ave", cfg.avEvery);
  spgFlush(h, fl0, false);
  h += chk("METAR: flight category, wind, visibility, sky, temperature, dew point, altimeter", "avm1", cfg.avModes & 1);
  h += chk("TAF: the next forecast periods", "avm2", cfg.avModes & 2);
  h += chk("Runway winds: headwind and crosswind for each runway", "avm4", cfg.avModes & 4);
  h += chk("Sunrise, sunset and civil twilight", "avm8", cfg.avModes & 8);
  h += fld("Airports (ICAO codes, up to 3, separated by commas, e.g. KMCI, KOJC)", "avi", cfg.avIds, "text", "KMCI", "");
  h += F("<p><small>Seconds per screen and \"show over planes\" are the same as for sports and stocks above. Units follow the Units setting under Display (miles, feet and Fahrenheit, or kilometers and Celsius). After saving: <a href='/spshow?k=3'>show aviation weather now</a></small></p>");
  if (avMsg[0]) h += String("<p><small>Last check: ") + esc(avMsg) + "</small></p>";
  spgFlush(h, fl0, false);
#ifdef FW_MINER
  h += F("<h3>Bitcoin miner (optional)</h3><p><small>Off by default. The sign uses spare processor time to try for a Bitcoin block, like a lottery ticket: the chance of finding one is essentially zero, so treat it as a toy, not income. It makes the chip warmer and uses a little power. It needs the pool terms accepted on the <a href='/terms'>Terms page</a>. Your Bitcoin address is public, so it is fine to type here; never type a private key or seed phrase anywhere.</small></p>");
  if (cfg.mOn && !(cfg.terms & 256)) h += F("<p style='background:#ffd;padding:.4em'><small>The miner is waiting for you to accept the Bitcoin pool terms.</small></p>");
  spgFlush(h, fl0, false);
  h += chk("Mine Bitcoin", "mon", cfg.mOn);
  h += fld("Pool address (a solo pool, for example public-pool.io)", "mhost", cfg.mHost, "text", "public-pool.io", "");
  h += fld("Pool port", "mport", String(cfg.mPort), "number", "", "1");
  spgFlush(h, fl0, false);
  h += fld("Your Bitcoin address (add .name for a worker name, like bc1q...abc.fly)", "maddr", cfg.mAddr, "text", "", "");
  h += fld("Share difficulty to ask the pool for (smaller means more shares and more traffic)", "mdiff", String(cfg.mDiff, 5), "number", "", "any");
  spgFlush(h, fl0, false);
  h += F("<h4>Limits</h4>");
  h += chk("Pause mining while planes are on the display (keeps plane screens and lookups smooth)", "mpz", cfg.mPause);
  h += fld("Mining duty, percent of the time (10 to 100)", "mduty", String(cfg.mDuty), "number", "", "1");
  h += String("<label>Processor core (takes effect after a restart)<select name='mcore'><option value='0'") + (cfg.mCore == 0 ? " selected" : "") + ">Core 0 (shares with Wi-Fi)</option><option value='1'" + (cfg.mCore == 1 ? " selected" : "") + ">Core 1 (shares with the sign's own loop)</option></select></label>";
  h += fld("Screen redraws per second while mining (1 to 4; 4 is normal)", "mfps", String(cfg.mFps), "number", "", "1");
  spgFlush(h, fl0, false);
  h += F("<h4>Where it shows</h4>");
  h += colorFld("Mining text color on the clock screensaver", "mcl", cfg.colMine);
  h += chk("Show mining progress under the clock on the clock screensaver (a few seconds out of every fifteen)", "mclk", cfg.mClk);
  h += F("<p><small>For a full miner screen, tick Bitcoin miner status under Screensaver on the Display tab. The System page shows the same numbers.</small></p>");
  h += String("<p><small>Right now: ") + esc(mnSummary()) + "</small></p>";
  spgFlush(h, fl0, false);
#endif
  h += F("</div>");
  h += F("<div class='sec t3 adv'>");
  h += F("<h3>Light sensor (optional)</h3><p><small>A small sensor makes the brightness follow the room. Wire 3V3 to VIN, GND to GND, and SDA and SCL to the pins below. GPIO 13 and 14 are free on both shield versions. With a sensor reading, the fixed brightness above is not used; the overnight schedule below still is.</small></p>");
  spgFlush(h, fl0, false);
  h += String("<label>Sensor<select name='lst'><option value='0'") + (cfg.lsType == 0 ? " selected" : "") + ">None</option><option value='1'" + (cfg.lsType == 1 ? " selected" : "") + ">VEML7700</option><option value='2'" + (cfg.lsType == 2 ? " selected" : "") + ">BH1750</option></select></label>";
  spgFlush(h, fl0, false);
  h += fld("SDA pin (GPIO)", "lsa", String(cfg.lsSda), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("SCL pin (GPIO)", "lsc", String(cfg.lsScl), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Dimmest panel level (1-255)", "lsn", String(cfg.lsMin), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Brightest panel level (1-255)", "lsx", String(cfg.lsMax), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Room lux at or below which the panel is dimmest", "lsl", String(cfg.lsLo), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Room lux at or above which the panel is brightest", "lsh", String(cfg.lsHi), "number", "", "");
  spgFlush(h, fl0, false);
  h += String("<p><small>") + lsInfo() + " For scale: a dim room is about 5 to 20 lux, a lit living room 100 to 300, a bright window 1000 or more.</small></p>";
  spgFlush(h, fl0, false);
  h += F("</div>");
  h += F("<div class='sec t3'>");
  h += F("<h3>Overnight dimming</h3>");
  h += chk("Dim the display overnight", "nen", cfg.nightOn);
  { char b1[8], b2[8]; snprintf(b1, sizeof b1, "%02d:%02d", cfg.nightStart / 60, cfg.nightStart % 60); snprintf(b2, sizeof b2, "%02d:%02d", cfg.nightEnd / 60, cfg.nightEnd % 60);
    h += fld("Dim from (Central time)", "nst", b1, "time", "", "");
    h += fld("Back to normal at", "nnd", b2, "time", "", ""); }
  spgFlush(h, fl0, false);
  h += fld("Overnight brightness (0 = display off, 1-255)", "nbr", String(cfg.nightBri), "number", "", "");
  spgFlush(h, fl0, false);
  h += F("</div>");
  h += F("<div class='sec t3 adv'>");
  h += F("<h3>Clock movement (burn-in protection)</h3>");
  h += fld("Idle clock moves sideways every (ms)", "mvx", String(cfg.moveX), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Idle clock moves up/down every (ms)", "mvy", String(cfg.moveY), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Idle clock jumps every (seconds, 0 = glide smoothly)", "hop", String(cfg.hopSec), "number", "", "");
  spgFlush(h, fl0, false);
  h += fld("Each jump moves (pixels, 1 px = 0.1 in / 2.5 mm)", "hpx", String(cfg.hopPx), "number", "", "");
  spgFlush(h, fl0, false);
  h += F("</div>");
  h += F("<div class='sec t3 adv'>");
  h += F("<h3>Display hardware</h3><p><a href='/hwtest'>Not sure how many panels light up? Test the panels</a></p>");
  spgFlush(h, fl0, false);
  h += String("<label>SeenGreat adapter board version<select name='shd'><option value='1'") + (cfg.shield == 1 ? " selected" : "") + ">V1.x (rev 1.x)</option><option value='2'" + (cfg.shield == 2 ? " selected" : "") + ">V2.x (rev 2.x)</option></select></label><label>Number of 64x64 panels<select name='pnl'>" + panelOpts(cfg.panels) + "</select></label>" + depthSelectHtml() + tileSelectHtml() + "<p><small>Choose the version printed on your adapter board. Changing it restarts the display. If the panels stay dark or show garbage, try the other one.</small></p>";
  spgFlush(h, fl0, false);
  h += F("</div>");
  h += F("<div class='sec t3'>");
  h += F("<h3>Screensaver</h3><p><small>Tick one to use it, or several to take turns.</small></p>");
  spgFlush(h, fl0, false);
  h += chk("Clock and date", "isc", cfg.idleMask & 1);
  spgFlush(h, fl0, false);
  h += chk("Blank screen", "isb", cfg.idleMask & 2);
  spgFlush(h, fl0, false);
  h += chk("Bouncing airline logo (uses the logos you saved; a placeholder if none)", "isl", cfg.idleMask & 4);
  spgFlush(h, fl0, false);
#ifdef FW_MINER
  h += chk("Bitcoin miner status (shows only while the miner is on, Settings tab 4)", "ism", cfg.idleMask & 8);
  spgFlush(h, fl0, false);
#endif
  h += chk("Take turns in random order", "irn", cfg.idleRand);
  spgFlush(h, fl0, false);
  h += fld("Seconds on each screensaver (10 to 3600)", "icy", String(cfg.idleCycle), "number", "", "");
  spgFlush(h, fl0, false);
  h += chk("Show the IP address (small and dim) on any screensaver", "iip", cfg.idleIp);
  spgFlush(h, fl0, false);
  h += chk("Show \"Flyovers today\" (different aircraft seen since midnight) on the clock screensaver", "ifl", cfg.idleFly);
  spgFlush(h, fl0, false);
  h += String("<label>Clock<select name='c24'><option value='0'") + (cfg.clk24 ? "" : " selected") + ">12-hour (3:45 PM)</option><option value='1'" + (cfg.clk24 ? " selected" : "") + ">24-hour (15:45)</option></select></label>";
  { static const char *const DN[] = {"Sun Dec 13 2026 (US)", "Sun 13 Dec 2026 (day month year)", "2026-12-13 (year month day)", "13/12/2026 (day/month/year)", "12/13/2026 (month/day/year)"};
    h += F("<label>Date style<select name='dfm'>");
    for (int i = 0; i < 5; i++) h += String("<option value='") + i + "'" + (cfg.dateFmt == i ? " selected" : "") + ">" + DN[i] + "</option>";
    h += F("</select></label>"); }
  spgFlush(h, fl0, false);
  h += F("<h3>Fonts, colors and border</h3>");
  h += F("<label>Clock time font<select name='tfn'>");
  { const char *tn[] = {"Blocky (built-in)", "Sans bold", "Sans regular", "Sans bold, small", "Mono bold", "Serif bold"};
    for (int i = 0; i < 6; i++) h += String("<option value='") + i + "'" + (cfg.timeFont == i ? " selected" : "") + ">" + tn[i] + "</option>"; }
  spgFlush(h, fl0, false);
  h += F("</select></label>");
  spgFlush(h, fl0, false);
  h += F("<label>City pair font<select name='cfn'>");
  { const char *nm[] = {"Blocky (built-in)", "Sans bold, grows to fit the line (large, smaller if long)", "Sans regular, large", "Sans bold, small (default)", "Mono bold", "Serif bold", "Sans regular, small (a little larger than the flight number)"};
    for (int i = 0; i < 7; i++) h += String("<option value='") + i + "'" + (cfg.cityFont == i ? " selected" : "") + ">" + nm[i] + "</option>"; }
  spgFlush(h, fl0, false);
  h += F("</select></label>");
  h += chk("2 panels: plain letters, not bold, for the airport pair (Sans regular, small)", "cpl", cfg.cityPlain);
  spgFlush(h, fl0, false);
  h += colorFld("City pair color", "ccy", cfg.colCity);
  spgFlush(h, fl0, false);
  h += colorFld("Airplane icon color", "cic", cfg.colIcon);
  spgFlush(h, fl0, false);
  h += colorFld("Clock time color", "ctm", cfg.colTime);
  h += String("<label>Clock time color changes<select name='ckr'><option value='0'") + (cfg.clkRot == 0 ? " selected" : "") + ">Never (use the color above)</option><option value='1'" + (cfg.clkRot == 1 ? " selected" : "") + ">Every hour, rainbow order (ignores the color above)</option><option value='2'" + (cfg.clkRot == 2 ? " selected" : "") + ">Every hour, random (ignores the color above)</option></select></label>";
  h += String("<label>Clock time color effect<select name='tgr'><option value='0'") + (cfg.timeGrad == 0 ? " selected" : "") + ">Solid color</option><option value='1'" + (cfg.timeGrad == 1 ? " selected" : "") + ">Fade left to right</option><option value='2'" + (cfg.timeGrad == 2 ? " selected" : "") + ">Fade top to bottom</option><option value='3'" + (cfg.timeGrad == 3 ? " selected" : "") + ">Rainbow</option></select></label>";
  h += chk("Blinking colon: the colon between hours and minutes blinks once a second (the digits never move)", "cbl", cfg.colonBlink);
  h += chk("Show AM / PM stacked (A over M) beside the minutes to save width (12-hour clock)", "aps", cfg.apStack);
  h += chk("Show AM / PM in its own color (12-hour clock)", "apo", cfg.apOwn);
  h += colorFld("AM / PM color", "apc", cfg.colAp);
  h += colorFld("Clock time fade end color (when the hourly change is on, a matching color is used)", "ctg", cfg.colTimeEnd);
  spgFlush(h, fl0, false);
  h += colorFld("Clock date color", "cdt", cfg.colDate);
  spgFlush(h, fl0, false);
  h += colorFld("Clock 'Scanning' line color", "cst", cfg.colScan);
  spgFlush(h, fl0, false);
  h += fld("Border around the sign, in pixels (0 = off, 1 to 3)", "brw", String(cfg.border), "number", "", "");
  spgFlush(h, fl0, false);
  h += colorFld("Border color", "brc", cfg.colBorder);
  spgFlush(h, fl0, false);
  h += chk("Show the log on the panels when no plane is in range (instead of the clock)", "logp", cfg.logOnPanel);
  spgFlush(h, fl0, false);
  h += chk("Small radar next to the clock", "rdr", cfg.showRadar);
  spgFlush(h, fl0, false);
  h += F("</div>");
  h += F("<div class='sec t5'>");
  h += F("<h3>API keys</h3><small>Leave blank to keep the saved value. All keys and tokens are also listed on the <a href='/system#keys'>System page</a>.</small>");
  spgFlush(h, fl0, false);
  h += fld("OpenSky client ID", "osId", cfg.osId, "text", "", "");
  spgFlush(h, fl0, false);
  h += fld("OpenSky client secret", "osSec", "", "password", cfg.osSecret.length() ? "(saved)" : "", "");
  spgFlush(h, fl0, false);
  h += fld("FlightAware AeroAPI key", "aero", "", "password", cfg.aeroKey.length() ? "(saved)" : "", "");
  spgFlush(h, fl0, false);
  h += F("<h3>Wi-Fi (2.4 GHz)</h3><small>Changing these reboots the board. If it can't join, it falls back to the Wi-Fi it knew before.</small>");
  spgFlush(h, fl0, false);
  h += wifiPickerHtml(cfg.ssid);
  spgFlush(h, fl0, false);
  h += fld("Wi-Fi password", "pass", "", "password", cfg.pass.length() ? "(saved)" : "", "");
  spgFlush(h, fl0, false);
  h += F("</div><div class='sv'><button type='submit'>Save all changes</button> <small>Saves every tab at once.</small></div></form>");
  spgFlush(h, fl0, false);
  h += F("<div class='sec t5'>");
  h += F(R"HTML(<h3>Restart, backup and restore</h3>
<p>These are on the <a href='/system#backup'>System</a> page now.</p><script>(function(){var H={1:'Start: where the sign is, and what it shows (planes, an information board, or both).',2:'Planes: which aircraft appear and how each one is drawn.',3:'Display: units, brightness, screensaver, fonts, colors and the optional light sensor.',4:'Screens: optional sports, stock and airport weather screens, and how often they appear.',5:'Network and keys: your Wi-Fi and account keys. Restart, backup and firmware update are on the System page. Terms for each service are on the Terms page.'};
function g(k){try{return sessionStorage.getItem(k)}catch(e){return null}}function p(k,v){try{sessionStorage.setItem(k,v)}catch(e){}}
var b=document.body,bs=document.querySelectorAll('#tb button'),sa=document.getElementById('sa');
function show(t){b.className=b.className.replace(/\bt\d\b/g,'').trim()+' t'+t;for(var i=0;i<bs.length;i++)bs[i].className=bs[i].getAttribute('data-t')==t?'on':'';document.getElementById('hp').textContent=H[t];p('fwt',t);}
for(var i=0;i<bs.length;i++)bs[i].onclick=function(){show(this.getAttribute('data-t'));window.scrollTo(0,0)};
sa.onchange=function(){b.className=sa.checked?b.className+' sa':b.className.replace(/\bsa\b/g,'').trim();p('fwa',sa.checked?'1':'0')};
var hs=(location.hash.match(/^#t([1-5])$/)||[])[1];show(hs||g('fwt')||'1');if(g('fwa')=='1'){sa.checked=true;sa.onchange()}})();</script><script>(function(){
var f=document.getElementById('sf');if(!f)return;
function v(n){var e=f.elements[n];if(!e)return '';if(e.length&&e[0]&&e[0].type=='radio'){for(var i=0;i<e.length;i++)if(e[i].checked)return e[i].value;return ''}return e.type=='checkbox'?(e.checked?'1':''):e.value}
function row(id,on){var e=document.getElementById(id);if(e)e.style.display=on?'block':'none'}
function lst(s,n){return s.split(/[,;\n]+/).map(function(x){return x.trim()}).filter(Boolean).slice(0,n)}
function codes(s,n){return s.split(/[,;\s]+/).filter(Boolean).slice(0,n)}
var S=document.querySelectorAll('.sumx');
function upd(){
var m=v('smd'),fm=v('fm'),fk=v('ffk'),pl=(m=='0'||m=='2'),bd=(m=='1'||m=='2');
var os=S.length&&S[0].getAttribute('data-os')=='1',fa=S.length&&S[0].getAttribute('data-fa')=='1';
row('r_tka',m!='3');row('r_board',bd);row('r_flt',pl);row('r_fap',pl&&fm=='1');row('r_fct',pl&&fm=='2');row('r_ffk',pl&&fm!='3');row('r_ffl',pl&&fm!='3'&&fk!='0');row('row_tlo',v('pnl')=='6');
var lb=document.getElementById('l_ffl');if(lb)lb.firstChild.textContent=fk=='1'?'Aircraft types ':'Airlines ';
var t=[],w=[];
if(m=='0')t.push('Shows the flights over your house.');
if(m=='1')t.push('Shows an information board and no flights.');
if(m=='2')t.push('Shows an information board, and a plane takes over while it is overhead.');
if(m=='3')t.push('Shows only the flights you track (the clock when none is due).');
if(bd){var so=[];if(v('isr1'))so.push('sports');if(v('isr2'))so.push('stocks');if(v('isr4'))so.push('airport weather');
t.push(so.length?'The board shows '+so.join(', ')+'.':'');if(!so.length)w.push('Tick at least one screen for the information board.')}
if(pl){
var ap=codes(v('fap').toUpperCase(),5),ct=lst(v('fct'),5),fl=codes(v('ffl').toUpperCase(),10);
if(fm=='0')t.push('Shows every flight in range.');
if(fm=='1'){t.push(ap.length?'Only flights to or from '+ap.join(', ')+'.':'');if(!ap.length)w.push('Enter at least one airport code, or every flight shows.')}
if(fm=='2'){t.push(ct.length?'Only aircraft registered in '+ct.join(', ')+'.':'');if(!ct.length)w.push('Enter at least one country, or every flight shows.')}
if(fm=='3')t.push('Only emergency aircraft; the clock shows until one appears.');
if(fm!='3'&&fk!='0'){t.push(fl.length?(fk=='1'?'Only aircraft types ':'Only airlines ')+fl.join(', ')+'.':'');if(!fl.length)w.push('Enter at least one '+(fk=='1'?'aircraft type':'airline')+', or every aircraft shows.')}
if(fm=='3'&&fk!='0')w.push('Emergency only ignores the type or airline choice.');
if(!os)w.push('Flights overhead need your OpenSky keys and terms (tab 5).');
if((fm=='1'||(fm!='3'&&fk!='0'))&&!fa)w.push('Airport, type and airline choices need your FlightAware key. Without it, flights are held back and never shown.');
if(v('emg'))t.push('An emergency always shows, in an alert layout.')}
if(m!='3'&&v('tka'))t.push('Your tracked flights also appear.');
if(m=='3'&&!fa)w.push('Tracked flights need your FlightAware key and terms (tab 5).');
var h='<b>What your sign will do</b><br>'+t.filter(Boolean).join(' ');
if(w.length)h+='<div class=wn>'+w.map(function(x){return '&#9888; '+x}).join('<br>')+'</div>';
for(var i=0;i<S.length;i++)S[i].innerHTML=h}
f.addEventListener('input',upd);f.addEventListener('change',upd);upd()})();</script></div>)HTML" FW_FOOT R"HTML(</body></html>)HTML");
  spgFlush(h, fl0, true); server.sendContent("");
}
// ---------- System page: program space, memory, Wi-Fi data use, keys and tokens ----------
String maskKey(const String &v) {                          // shows only the first and last two characters
  int n = v.length();
  if (n == 0) return "";
  if (n <= 8) return "&bull;&bull;&bull;&bull;&bull;&bull;";
  return esc(v.substring(0, 2)) + "&hellip;" + esc(v.substring(n - 2)) + " (" + String(n) + " characters)";
}
String osStatusText() {
  if (!cfg.osId.length() || !cfg.osSecret.length()) return "<span class='bad'>needs a client ID and secret</span>";
  if (!(cfg.terms & 1)) return "<span class='bad'>keys saved, but the OpenSky terms are not accepted yet (<a href='/terms'>Terms</a>)</span>";
  String t = osToken.length() ? "signed in" : "not signed in yet";
  if (osToken.length() && osTokenExpiry > millis()) t += ", token good for about " + String((osTokenExpiry - millis()) / 60000UL + 1) + " more min";
  return t + " &middot; last status: " + esc(lastStatus);
}
String aeroStatusText() {
  if (!cfg.aeroKey.length()) return "off: no key (planes show without routes)";
  if (!(cfg.terms & 2)) return "<span class='bad'>key saved, but the FlightAware terms are not accepted yet (<a href='/terms'>Terms</a>)</span>";
  return "on &middot; lookups today " + String(aeroCallsToday) + " of " + String(cfg.aeroCap);
}
void sendSystemPage(const String &msg) {
  dataRoll();
  const esp_partition_t *rp = esp_ota_get_running_partition();
  uint32_t slot = rp ? rp->size : 0, sk = ESP.getSketchSize();
  uint32_t freeHeap = ESP.getFreeHeap(), minHeap = ESP.getMinFreeHeap(), bigBlk = ESP.getMaxAllocHeap();
  String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>"
    "body{font-family:sans-serif;max-width:640px;margin:1em auto;padding:0 1em}h3{margin-top:1.4em;border-bottom:1px solid #ccc}"
    "table{border-collapse:collapse;width:100%;font-size:.92em}td,th{border-bottom:1px solid #e4e4e4;padding:.35em .4em;text-align:left;vertical-align:top}th{background:#f2f5f8}"
    ".ok{color:#070}.bad{color:#b00}.warn{color:#a60}small{color:#666}.bar{background:#dde;height:.8em;border-radius:4px;overflow:hidden;margin:.3em 0}.bar div{background:#2a5a86;height:100%}.bar.w div{background:#d08000}"
    "label{display:block;margin:.6em 0 .2em;font-size:.9em}input[type=text],input[type=password]{width:100%;padding:.5em;font-size:1em;box-sizing:border-box}"
    "button{padding:.5em 1em;font-size:.95em}code{background:#f2f2f2;padding:0 .2em;word-break:break-all}</style></head><body><h2>System</h2><p><small>FlyoverWall firmware v" FW_VERSION "</small></p>");
  if (msg.length()) h += "<p class='ok'><b>" + msg + "</b></p>";
  auto row = [&](const char *label, const String &val) { h += String("<tr><td>") + label + "</td><td>" + val + "</td></tr>"; };

  // ---- start of the page: where everything lives ----
  h += F("<p style='background:#eef3f8;padding:.6em;border-radius:6px'>Jump to: <a href='#status'>Status and memory</a> &middot; <a href='#data'>Wi-Fi data use</a> &middot; <a href='#firmware'>Firmware update</a> &middot; <a href='#backup'>Backup and restore</a> &middot; <a href='#maint'>Log, restart</a> &middot; <a href='#keys'>API keys</a> &middot; <a href='#acct'>Password, Terms, About</a></p>");
  int pct = slot ? (int)((uint64_t)sk * 100 / slot) : 0;
  bool tight = pct >= 85, lowMem = minHeap < 40000 || bigBlk < 50000;
  h += F("<h3 id='status'>Status and memory</h3><table>");
  h += String("<tr><td>Program space used</td><td><b>") + fmtBytes(sk) + "</b> of " + fmtBytes(slot) + " (" + String(pct) + "%)"
       "<div class='bar" + String(tight ? " w" : "") + "'><div style='width:" + String(pct > 100 ? 100 : pct) + "%'></div></div>"
       "Room left for new code: <b>" + (slot > sk ? fmtBytes(slot - sk) : String("none")) + "</b>"
       + (tight ? " <span class='warn'>(getting full)</span>" : "") + "</td></tr>";
  row("Free memory now", fmtBytes(freeHeap));
  row("Processor use (estimate)", String("core 0 ") + cpuPct[0] + "%, core 1 " + cpuPct[1] + "%");
#ifdef FW_MINER
  row("Bitcoin miner", esc(mnSummary()));
#endif
  h += String("<tr><td>Lowest free memory since start</td><td>") + fmtBytes(minHeap) + (minHeap < 40000 ? " <span class='warn'>(low)</span>" : "") + "</td></tr>";
  h += String("<tr><td>Largest free block now</td><td>") + fmtBytes(bigBlk) + (bigBlk < 50000 ? " <span class='bad'>(too small for a secure connection: lower the color depth on Settings)</span>" : "")
       + "<br><small>A secure (https) connection to an online service needs a block of about 50 KB. Every new online feature has to fit in what is left.</small></td></tr>";
  if (logoReady) row("Logo storage", fmtBytes(LittleFS.usedBytes()) + " used of " + fmtBytes(LittleFS.totalBytes()));
  else row("Logo storage", "<span class='bad'>not readable</span>");
  row("Flyovers, last 14 days", flyLogHtml());
  row("Airlines without a logo", String(missN) + " remembered. <a href='/logos'>Add logos</a>");
  row("Adapter board version", String("V") + cfg.shield + ".x" + (flipActive ? " <span class='warn'>(not confirmed: the sign tries each version in turn until you answer in setup)</span>" : ""));
  row("Light sensor", lsInfo());
  row("Time server", esc(ntpValid(cfg.ntp1) ? cfg.ntp1 : String(DEF_NTP1)) + ", then " + esc(ntpValid(cfg.ntp2) ? cfg.ntp2 : String(DEF_NTP2)) + (time(nullptr) > 1700000000 ? " (clock is set)" : " <span class='warn'>(waiting for the first sync)</span>"));
  row("Extra memory (PSRAM)", ESP.getPsramSize() ? fmtBytes(ESP.getPsramSize()) + (cfg.shield == 1 ? String(" <span class='warn'>(the V1.x adapter uses GPIO 35-37, which octal PSRAM needs: use PSRAM Disabled or an R2 module)</span>") : String("")) : String("none (or switched off in the Tools menu)"));
  row("Flash chip", fmtBytes(ESP.getFlashChipSize()));
  row("Chip", String(ESP.getChipModel()) + ", revision " + String(ESP.getChipRevision()) + ", " + String(ESP.getChipCores()) + " cores, " + String(ESP.getCpuFreqMHz()) + " MHz");
  h += F("</table>");
  if (lowMem) h += F("<p class='warn'>Memory is tight. If online requests fail with \"low memory\", lower the color depth on Settings.</p>");

  // ---- uptime and Wi-Fi ----
  unsigned long up = millis() / 1000UL;
  const char *rr = "unknown";
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON: rr = "power on"; break;
    case ESP_RST_SW: rr = "software restart (web page, update or a setting change)"; break;
    case ESP_RST_PANIC: rr = "program crash (panic)"; break;
    case ESP_RST_INT_WDT: case ESP_RST_TASK_WDT: case ESP_RST_WDT: rr = "watchdog (the program stalled)"; break;
    case ESP_RST_BROWNOUT: rr = "brownout (the power dipped: check the power supply)"; break;
    default: break;
  }
  h += F("<h3>Uptime and Wi-Fi</h3><table>");
  row("Running for", String(up / 86400UL) + " d " + String((up / 3600UL) % 24) + " h " + String((up / 60UL) % 60) + " min");
  row("Last restart was", rr);
  if (WiFi.status() == WL_CONNECTED) {
    int rs = WiFi.RSSI();
    row("Wi-Fi", esc(WiFi.SSID()) + ", channel " + String(WiFi.channel()) + ", signal " + String(rs) + " dBm (" + (rs > -60 ? "good" : (rs > -70 ? "fair" : "weak")) + ")");
    row("Address", WiFi.localIP().toString() + " &middot; " HOSTNAME ".local");
  } else row("Wi-Fi", "<span class='bad'>not connected</span>");
  row("Build", String(FW_VERSION) + " &middot; " __DATE__ " " __TIME__);
  h += F("</table>");

  // ---- Wi-Fi data use ----
  time_t nw = time(nullptr); struct tm tn; bool tOk = nw > 1700000000; if (tOk) localtime_r(&nw, &tn);
  uint64_t sTx[3] = {0, 0, 0}, sRx[3] = {0, 0, 0}; uint32_t sCalls[3] = {0, 0, 0};
  auto cell = [&](uint64_t tx, uint64_t rx, uint32_t calls) { return String("<td><b>") + fmtBytes(tx + rx) + "</b><br><small>in " + fmtBytes(rx) + ", out " + fmtBytes(tx) + "<br>" + String(calls) + " requests</small></td>"; };
  h += F("<h3 id='data'>Wi-Fi data use</h3><table><tr><th>Service</th><th>Today</th><th>This month</th><th>Since reset</th></tr>");
  for (int i = 0; i < SVC_N; i++) {
    DataCtr &c = dctr[i];
    sTx[0] += c.txD; sRx[0] += c.rxD; sCalls[0] += c.callsD; sTx[1] += c.txM; sRx[1] += c.rxM; sCalls[1] += c.callsM; sTx[2] += c.txT; sRx[2] += c.rxT; sCalls[2] += c.callsT;
    if (i == SVC_OTHER && c.txT + c.rxT == 0) continue;
    h += String("<tr><td>") + SVC_NAME[i] + "</td>" + cell(c.txD, c.rxD, c.callsD) + cell(c.txM, c.rxM, c.callsM) + cell(c.txT, c.rxT, c.callsT) + "</tr>";
  }
  h += String("<tr><td><b>All services</b></td>") + cell(sTx[0], sRx[0], sCalls[0]) + cell(sTx[1], sRx[1], sCalls[1]) + cell(sTx[2], sRx[2], sCalls[2]) + "</tr></table>";
  if (dataSince > 0) { time_t ds = (time_t)dataSince; struct tm td; localtime_r(&ds, &td); char b[32]; strftime(b, sizeof b, "%b %d, %Y", &td); h += String("<p><small>Counting since ") + b + ".</small></p>"; }
  if (tOk && tn.tm_mday >= 2 && sTx[1] + sRx[1] > 0) h += String("<p>At this month's pace: about <b>") + fmtBytes((sTx[1] + sRx[1]) / (uint64_t)tn.tm_mday * 30ULL) + "</b> per 30 days.</p>";
  h += F("<p><small>This is the board's own estimate. Data from OpenSky and FlightAware is counted exactly; request headers and the secure-connection handshake (about 5 KB each time) are estimated, so expect the real figure to be within a few percent. Your router's device list shows the exact total. The board's own web pages, Wi-Fi updates and the clock sync are not counted.</small></p>"
         "<form method='POST' action='/system/data/reset' onsubmit=\"return confirm('Reset all data counters to zero?')\"><button type='submit'>Reset the counters</button></form>");

  h += F("<h3 id='firmware'>Firmware update</h3><p>Running version: <b>" FW_VERSION "</b></p>"
         "<form method='POST' action='/update' enctype='multipart/form-data'>"
         "<p>Choose the file for this board and press Upload. Use <b>_ESP32S3_update.bin</b> on an ESP32-S3 sign and <b>_ESP32_update.bin</b> on a plain ESP32. The sign checks the file and refuses the wrong one, and keeps running as it is.</p>"
         "<input type='file' name='firmware' accept='.bin' required> <button type='submit'>Upload &amp; reboot</button></form>"
         "<p><small>Get the newest files at github.com/ShaneOPX/flyover-wall/releases. Arduino IDE users: Sketch &gt; Export Compiled Binary.</small></p>");
  h += F(R"HTML(<h3 id='backup'>Backup and restore</h3>
<p><b>Settings</b><br><a href='/settings/export'>Download settings file</a> (without passwords and keys)<br>
<a href='/settings/export?secrets=1'>Download settings file with passwords and keys</a> <small>keep that one private</small></p>
<p>Restore settings from a file: <input type=file accept='.json' id=rf> <button type=button onclick=rs()>Restore</button> <span id=rm></span></p>
<p><b>Airline logos</b><br><button type=button onclick=lbk()>Download a backup of all logos</button></p>
<p>Restore logos from a backup file: <input type=file accept='.bin' onchange=lrs(this)> <span id=lm></span></p>
<p><small>The logo backup is one file with every logo exactly as saved. Restoring puts them back on the board, replacing any with the same code.</small></p>
<script>async function rs(){const f=document.getElementById('rf').files[0],m=document.getElementById('rm');if(!f){m.textContent='choose a file first';return}
const r=await fetch('/settings/import',{method:'POST',body:await f.text()});m.textContent=await r.text();if(r.ok)setTimeout(()=>location.reload(),1500)}
async function lbk(){const m=document.getElementById('lm');m.textContent='working...';const r=await fetch('/logos/all');if(!r.ok){m.textContent='no logos stored';return}const b=await r.arrayBuffer();if(b.byteLength<4616){m.textContent='no logos stored';return}
const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([b],{type:'application/octet-stream'}));a.download='flyoverwall-logos-backup-'+new Date().toISOString().slice(0,10)+'.bin';a.click();m.textContent=Math.floor(b.byteLength/4616)+' logos backed up'}
async function lrs(inp){const f=inp.files[0];if(!f)return;const m=document.getElementById('lm');m.textContent='';const b=new Uint8Array(await f.arrayBuffer());let n=0,bad=0;
for(let o=0;o+4616<=b.length;o+=4616){let code='';for(let i=0;i<8&&b[o+i];i++)code+=String.fromCharCode(b[o+i]);
const fd=new FormData();fd.append('f',new Blob([b.slice(o+8,o+4616)]),code+'.bin');
const r=await fetch('/logos/upload',{method:'POST',body:fd});if(r.ok)n++;else bad++;m.textContent=n+' restored'+(bad?', '+bad+' failed':'')+'...'}
m.textContent=n+' restored'+(bad?', '+bad+' failed':'')+'.'}</script>)HTML");
  h += F("<h3 id='maint'>Log and restart</h3><p><a href='/log'>View log</a> &middot; <a href='/log.txt'>Download log</a></p>"
         "<form method='POST' action='/restart' onsubmit=\"return confirm('Restart the board now? Settings are kept. It is back in about 20 seconds.')\"><button type='submit'>Restart board</button></form>");
  // ---- keys and tokens ----
  h += F("<h3 id='keys'>API keys and tokens</h3><p><small>Hidden until you press Show. Anyone who can sign in to this page can read them, and pages on your home network are not encrypted, so press Show only on a network you trust. Keys are never written to the log.</small></p>"
         "<table><tr><th>Service</th><th>Item</th><th>Value</th><th></th></tr>");
  struct KRow { const char *id, *svc, *label; const String *val; };
  KRow kr[] = { {"osId", "OpenSky", "Client ID", &cfg.osId}, {"osSec", "OpenSky", "Client secret", &cfg.osSecret},
                {"osTok", "OpenSky", "Access token (temporary, issued by OpenSky)", &osToken}, {"aero", "FlightAware", "AeroAPI key", &cfg.aeroKey} };
  for (int i = 0; i < 4; i++) {
    const String &v = *kr[i].val;
    h += String("<tr><td>") + kr[i].svc + "</td><td>" + kr[i].label + "</td><td>";
    if (v.length()) h += String("<code id='k_") + kr[i].id + "' data-m='" + maskKey(v) + "'>" + maskKey(v) + "</code>";
    else h += "<i>not set</i>";
    h += "</td><td>";
    if (v.length()) h += String("<button type='button' onclick=\"showKey('") + kr[i].id + "',this)\">Show</button>";
    h += "</td></tr>";
  }
  h += "</table><p><b>OpenSky:</b> " + osStatusText() + "<br><b>FlightAware:</b> " + aeroStatusText() + "</p>";
  h += F(R"HTML(<h3>Change keys</h3><small>Leave a box blank to keep the saved value.</small>
<form method='POST' action='/system/keys' autocomplete='off'>
<label>OpenSky client ID</label><input type='text' name='osId' autocomplete='off'>
<label>OpenSky client secret</label><input type='password' name='osSec' autocomplete='off'>
<label>FlightAware AeroAPI key</label><input type='password' name='aero' autocomplete='off'>
<p><button type='submit'>Save keys</button> <button type='submit' name='retest' value='1'>Save and test OpenSky sign-in now</button></p></form>
<form method='POST' action='/system/keys' style='display:inline' onsubmit="return confirm('Remove the OpenSky client ID and secret?')"><input type='hidden' name='clear' value='os'><button type='submit'>Remove OpenSky keys</button></form>
<form method='POST' action='/system/keys' style='display:inline' onsubmit="return confirm('Remove the FlightAware key?')"><input type='hidden' name='clear' value='aero'><button type='submit'>Remove FlightAware key</button></form>
<script>var fwK=null;
async function showKey(id,b){var sp=document.getElementById('k_'+id);
if(b.dataset.on==='1'){sp.textContent=sp.dataset.m;b.textContent='Show';b.dataset.on='0';return}
if(!fwK){var r=await fetch('/system/keys.json',{cache:'no-store'});if(!r.ok){sp.textContent='(could not load)';return}fwK=await r.json();setTimeout(function(){fwK=null},60000)}
sp.textContent=fwK[id]||'(not set)';b.textContent='Hide';b.dataset.on='1'}</script>)HTML");
  h += F("<h3 id='acct'>Password, Terms and About</h3><p><a href='/password'>Web password and factory reset</a> &middot; <a href='/terms'>Terms for each online service</a> &middot; <a href='/about'>About</a> &middot; <a href='/hwtest'>Test the panels</a></p>");
  h += F(FW_FOOT "</body></html>");
  sendNavPage(h.c_str());
}
void saveSettingsFromForm() {
  auto num = [](const char *n, float lo, float hi, float cur) {
    if (!server.hasArg(n) || server.arg(n).length() == 0) return cur;
    float v = server.arg(n).toFloat(); return v < lo ? lo : (v > hi ? hi : v);
  };
  cfg.lat = num("lat", -90, 90, cfg.lat);  cfg.lon = num("lon", -180, 180, cfg.lon);
  { int ru = server.arg("ru").toInt() ? 1 : 0; const float K = ru ? 1.60934f : 1.0f;          // the radius box is in the units the page was shown in
    float shown = roundf(cfg.radius * K * 10.0f) / 10.0f;
    float rv = num("rad", K, 100.0f * K, shown);
    if (fabsf(rv - shown) >= 0.05f) cfg.radius = rv / K; }
  String tzMsg = applyTzArgs();
  if (server.hasArg("ntp1")) {                              // time servers
    String n1 = server.arg("ntp1"), n2 = server.arg("ntp2"); n1.trim(); n2.trim();
    if (!n1.length()) n1 = DEF_NTP1; if (!n2.length()) n2 = DEF_NTP2;
    if (ntpValid(n1) && ntpValid(n2)) { if (n1 != cfg.ntp1 || n2 != cfg.ntp2) { cfg.ntp1 = n1; cfg.ntp2 = n2; ntpApply(); } }
    else tzMsg += String(tzMsg.length() ? " " : "") + "The time server name was not understood, so it was not changed.";
  }
  cfg.poll = (int)num("poll", 15, 3600, cfg.poll);   cfg.cycle = (int)num("cyc", 2, 120, cfg.cycle); cfg.holdSec = (int)num("hld", 0, 60, cfg.holdSec);
  cfg.aeroCap = (int)num("cap", 0, 2000, cfg.aeroCap);
  cfg.brightness = (int)num("bri", 5, 255, cfg.brightness);
  { int o1 = cfg.lsType, o2 = cfg.lsSda, o3 = cfg.lsScl;
    cfg.lsType = (int)num("lst", 0, 2, cfg.lsType); cfg.lsSda = (int)num("lsa", 0, 33, cfg.lsSda); cfg.lsScl = (int)num("lsc", 0, 33, cfg.lsScl);
    cfg.lsMin = (int)num("lsn", 1, 255, cfg.lsMin); cfg.lsMax = (int)num("lsx", 1, 255, cfg.lsMax); if (cfg.lsMax < cfg.lsMin) cfg.lsMax = cfg.lsMin;
    cfg.lsLo = (int)num("lsl", 1, 20000, cfg.lsLo); cfg.lsHi = (int)num("lsh", 2, 100000, cfg.lsHi); if (cfg.lsHi <= cfg.lsLo) cfg.lsHi = cfg.lsLo + 1;
    lsSmooth = -1;                                        // new range: start the smoothing over
    if (o1 != cfg.lsType || o2 != cfg.lsSda || o3 != cfg.lsScl) lsInit(); }
  cfg.moveX = (int)num("mvx", 50, 5000, cfg.moveX);  cfg.moveY = (int)num("mvy", 50, 20000, cfg.moveY);
  cfg.hopSec = (int)num("hop", 0, 3600, cfg.hopSec);  cfg.hopPx = (int)num("hpx", 1, 60, cfg.hopPx);
  flipActive = false; int oldShield = cfg.shield, oldPanels = cfg.panels, oldDepth = cfg.depth; cfg.shield = server.arg("shd").toInt() == 2 ? 2 : 1; cfg.panels = panelsFromArg(server.arg("pnl").toInt()); if (server.hasArg("tlo")) cfg.tile = server.arg("tlo").toInt() == 1 ? 1 : 0;
  { int dp = server.arg("cdp").toInt(); if (dp >= 1 && dp <= 8) cfg.depth = dp; }
  cfg.idleMask = (server.hasArg("isc") ? 1 : 0) | (server.hasArg("isb") ? 2 : 0) | (server.hasArg("isl") ? 4 : 0) | (server.hasArg("ism") ? 8 : 0); if (!cfg.idleMask) cfg.idleMask = 1;
  cfg.idleRand = server.hasArg("irn"); cfg.idleIp = server.hasArg("iip"); cfg.idleFly = server.hasArg("ifl"); cfg.idleCycle = (int)num("icy", 10, 3600, cfg.idleCycle);
  cfg.clk24 = server.arg("c24").toInt() == 1; { int df = server.arg("dfm").toInt(); cfg.dateFmt = (df >= 0 && df < 5) ? df : 0; }
  auto hexArg = [](const char *n, uint32_t cur) -> uint32_t {
    String v = server.arg(n); if (v.length() == 7 && v[0] == '#') return (uint32_t)strtoul(v.c_str() + 1, nullptr, 16); return cur; };
  cfg.hideComm = server.hasArg("hc"); cfg.hideMil = server.hasArg("hm"); cfg.hidePriv = server.hasArg("hp");
  cfg.fnSpace = server.hasArg("fsp");
  cfg.alMode = (int)num("alm", 0, 2, cfg.alMode); cfg.l3Mode = server.arg("l3m").toInt() == 1 ? 1 : 0; cfg.alCode = server.hasArg("alc"); cfg.alScroll = server.hasArg("als"); cfg.aeroPriv = server.hasArg("apv");
#ifdef FW_MINER
  { bool wasOn = cfg.mOn; String oh = cfg.mHost, oa = cfg.mAddr; int op = cfg.mPort; float od = cfg.mDiff;
    cfg.mOn = server.hasArg("mon"); cfg.mPause = server.hasArg("mpz"); cfg.mClk = server.hasArg("mclk");
    if (server.hasArg("mhost")) { String v = mnCleanText(server.arg("mhost"), false); if (v.length() && v.length() <= 64) cfg.mHost = v; }
    if (server.hasArg("maddr")) { String v = mnCleanText(server.arg("maddr"), true); if (v.length() <= 90) cfg.mAddr = v; }
    cfg.mPort = (int)num("mport", 1, 65535, cfg.mPort); cfg.mDuty = (int)num("mduty", 10, 100, cfg.mDuty);
    cfg.mCore = server.arg("mcore").toInt() == 1 ? 1 : 0; cfg.mFps = (int)num("mfps", 1, 4, cfg.mFps); cfg.mDiff = num("mdiff", 0.0001f, 1000000.0f, cfg.mDiff);
    cfg.colMine = hexArg("mcl", cfg.colMine);
    if (wasOn != cfg.mOn || oh != cfg.mHost || oa != cfg.mAddr || op != cfg.mPort || od != cfg.mDiff) mnReconnect = true;
  }
#endif
   cfg.cntPos = server.arg("cnp").toInt() == 1 ? 1 : 0;
  cfg.minAlt = (int)num("mina", 0, 60000, cfg.minAlt); cfg.maxAlt = (int)num("maxa", 0, 60000, cfg.maxAlt);
  cfg.minMph = (int)num("minm", 0, 2000, cfg.minMph);  cfg.maxMph = (int)num("maxm", 0, 2000, cfg.maxMph);
  { int mask = 0; for (int i = 0; i < 6; i++) { char nm[3] = {'k', (char)('0' + i), 0}; if (server.hasArg(nm)) mask |= 1 << i; } cfg.catMask = mask ? mask : 63; }
  cfg.units = (int)num("unt", 0, 1, cfg.units); cfg.showVr = server.hasArg("svr"); cfg.wxOn = server.hasArg("wxo"); wxNext = 0; wxOk = false; cfg.showCity = server.hasArg("scy"); cfg.showProg = server.hasArg("spg"); cfg.l4Mode = server.arg("l4m").toInt() == 1 ? 1 : 0;
  if (server.hasArg("fm")) {
    int fm = server.arg("fm").toInt(); cfg.fltMode = (fm >= 0 && fm <= 3) ? fm : 0; int fk = server.arg("ffk").toInt(); cfg.focusKind = (fk >= 0 && fk <= 2) ? fk : 0;
    cfg.fltAp = server.arg("fap"); cfg.fltAp.trim(); if (cfg.fltAp.length() > 40) cfg.fltAp = cfg.fltAp.substring(0, 40);
    cfg.fltCt = server.arg("fct"); cfg.fltCt.trim(); if (cfg.fltCt.length() > 120) cfg.fltCt = cfg.fltCt.substring(0, 120);
    cfg.focusList = server.arg("ffl"); cfg.focusList.trim(); if (cfg.focusList.length() > 120) cfg.focusList = cfg.focusList.substring(0, 120);
    cfg.emgAlert = server.hasArg("emg"); parseGuided(); planeKey[0] = 0;
  }
  if (server.hasArg("smd")) cfg.infoSrc = (server.hasArg("isr1") ? 1 : 0) | (server.hasArg("isr2") ? 2 : 0) | (server.hasArg("isr4") ? 4 : 0);
  if (server.hasArg("smd")) { cfg.trkAlso = server.hasArg("tka"); int m = server.arg("smd").toInt(); if (m < 0 || m > 3) m = 0; if (m != cfg.signMode) { cfg.signMode = m; avReset(); if (spShow.kind) spShow.kind = 0; dma->clearScreen(); lastMode = -1; idleKey[0] = 0; idlePx = -1; planeKey[0] = 0; logSig = -1; idleLast = -1; } }
  if (server.hasArg("spd")) {                              // sports and stock section was on the form
    auto ev = [](const char *n, int cur) -> int { if (!server.hasArg(n)) return cur; int v = server.arg(n).toInt(); return (v == 15 || v == 30 || v == 60 || v == 90 || v == 120) ? v : 0; };
    cfg.spEvery = ev("spe", cfg.spEvery); cfg.stEvery = ev("ste", cfg.stEvery);
    cfg.spLive = (int)num("spl", 0, 2, cfg.spLive); cfg.spOver = server.hasArg("spo"); cfg.spDwell = (int)num("spd", 5, 30, cfg.spDwell);
    cfg.spTeams = server.arg("spt"); cfg.stSyms = server.arg("sts");
    String kk = server.arg("stk"); kk.trim(); if (kk == "-") cfg.stKey = ""; else if (kk.length()) cfg.stKey = kk;
    spParseTeams(); spParseSyms(); spResetSched();
  }
  if (server.hasArg("avi")) {                              // aviation section was on the form
    int v = server.arg("ave").toInt(); cfg.avEvery = (v == 15 || v == 30 || v == 60 || v == 90 || v == 120) ? v : 0;
    cfg.avModes = (server.hasArg("avm1") ? 1 : 0) | (server.hasArg("avm2") ? 2 : 0) | (server.hasArg("avm4") ? 4 : 0) | (server.hasArg("avm8") ? 8 : 0);
    cfg.avIds = server.arg("avi"); avParseIds(); avReset();
  }
  cfg.nightOn = server.hasArg("nen"); cfg.nightBri = (int)num("nbr", 0, 255, cfg.nightBri);
  auto minArg = [](const char *n, int cur) -> int {
    String v = server.arg(n); if (v.length() == 5 && v[2] == ':') return v.substring(0, 2).toInt() * 60 + v.substring(3).toInt(); return cur; };
  cfg.nightStart = minArg("nst", cfg.nightStart); cfg.nightEnd = minArg("nnd", cfg.nightEnd);
  cfg.timeFont = (int)num("tfn", 0, 5, cfg.timeFont);
  cfg.cityFont = (int)num("cfn", 0, 6, cfg.cityFont); cfg.cityPlain = server.hasArg("cpl");
  cfg.colCity = hexArg("ccy", cfg.colCity); cfg.colIcon = hexArg("cic", cfg.colIcon);
  { int ob = cfg.border; uint32_t oc = cfg.colBorder; cfg.border = (int)num("brw", 0, 3, cfg.border); cfg.colBorder = hexArg("brc", cfg.colBorder);
    if (ob != cfg.border || oc != cfg.colBorder) dma->clearScreen(); }   // old frame must not linger
  planeKey[0] = 0; idleKey[0] = 0; idleLast = -1;          // redraw with the new look
  cfg.colTime = hexArg("ctm", cfg.colTime); cfg.colDate = hexArg("cdt", cfg.colDate); cfg.colScan = hexArg("cst", cfg.colScan); if (server.hasArg("ckr")) cfg.clkRot = constrain(server.arg("ckr").toInt(), 0, 2);
  if (server.hasArg("tgr")) cfg.timeGrad = constrain(server.arg("tgr").toInt(), 0, 3); cfg.colTimeEnd = hexArg("ctg", cfg.colTimeEnd);
  cfg.colonBlink = server.hasArg("cbl"); cfg.apStack = server.hasArg("aps"); cfg.apOwn = server.hasArg("apo"); cfg.colAp = hexArg("apc", cfg.colAp);
  cfg.showGround = server.hasArg("gnd"); cfg.needRoute = server.hasArg("route"); cfg.logOnPanel = server.hasArg("logp"); cfg.showRadar = server.hasArg("rdr");
  if (server.arg("osId").length()) cfg.osId = server.arg("osId");
  if (server.arg("osSec").length()) cfg.osSecret = server.arg("osSec");
  if (server.arg("aero").length()) cfg.aeroKey = server.arg("aero");
  bool wifiChanged = false;
  if (server.arg("ssid").length() && server.arg("ssid") != cfg.ssid) { cfg.ssid = server.arg("ssid"); wifiChanged = true; }
  if (server.arg("pass").length()) { cfg.pass = server.arg("pass"); wifiChanged = true; }
  saveCfg();
  applyBrightness();
  osToken = ""; osNextPoll = 0;                            // re-authenticate and re-poll right away
  dbg("Settings saved (radius %.1f mi, poll %d s)\n", cfg.radius, cfg.poll);
  if (cfg.shield != oldShield || cfg.panels != oldPanels || cfg.depth != oldDepth) {
    server.send(200, "text/html", "<html><body style='font-family:sans-serif'><h3>Saved. Restarting with the new hardware settings...</h3><p>Reconnect in about 20 seconds: <a href='/settings'>settings</a></p></body></html>");
    delay(800); ESP.restart();
  }
  if (wifiChanged) {
    server.send(200, "text/html", "<html><body style='font-family:sans-serif'><h3>Saved. Rebooting to join the new Wi-Fi...</h3><p>Reconnect in about 20 seconds: <a href='/settings'>settings</a></p>" FW_FOOT "</body></html>");
    delay(800); ESP.restart();
  }
  sendSettings(tzMsg.length() ? String("Saved. ") + tzMsg : String("Saved."));
}

// ---- /location page: find coordinates by ZIP, address or map (all lookups happen in the browser, nothing extra runs on the board) ----
const char LOC_PAGE[] PROGMEM = R"HTML(<!doctype html><meta name=viewport content="width=device-width,initial-scale=1">
<title>Location</title>
<link rel=stylesheet href="https://cdn.jsdelivr.net/npm/leaflet@1.9.4/dist/leaflet.css">
<style>.dot{background:#e07000;border:2px solid #fff;border-radius:50%;box-shadow:0 0 2px #000}button{padding:.5em .9em;font-size:1em;margin:.15em 0}</style>
<body style="font-family:sans-serif;max-width:640px;margin:1em auto;padding:0 1em">
<h2>Location and fence</h2>
<p><small><a href="/settings">Back to settings</a></small></p>
<p><b>1. Home pin.</b> Type a US ZIP code, a city or a street address and press Find, or tap the map, or drag the blue pin. Distance and compass direction on the display are measured from this pin.</p>
<input id=q placeholder="64014 or 123 Main St, Blue Springs MO" style="width:68%;padding:.5em"> <button onclick=find()>Find</button>
<div id=msg style="margin:.5em 0;min-height:1.3em;color:#555"></div>
<div id=map style="height:360px;border:1px solid #ccc"></div>
<p><b>2. Search area.</b> Either use the blue radius circle, or draw a fence: press Draw fence, tap the map to add corners (3 to 20), drag a corner to move it, Undo removes the last one. With a fence, the circle is ignored.</p>
<button id=bd onclick=tgl()>Draw fence</button> <button onclick=undo()>Undo corner</button> <button onclick=clr()>Clear fence</button> <span id=fn></span>
<p>Latitude <input id=la type=number step=0.0001 style="width:7.5em"> Longitude <input id=lo type=number step=0.0001 style="width:7.5em"> Radius, <span id=ru>miles</span> <input id=ra type=number step=0.5 min=1 max=100 style="width:4.5em"><br><small id=rn>1 mi = 1.61 km.</small></p>
<p><button onclick=save() style="padding:.7em 1.4em">Save location and fence</button></p>
<small>Map: OpenStreetMap. ZIP lookup: Zippopotam.us, address lookup: Nominatim. These run in your browser, so this device needs internet access. A big fence uses a big OpenSky search box, which can cost more than 1 credit per check.</small>
<script src="https://cdn.jsdelivr.net/npm/leaflet@1.9.4/dist/leaflet.js"></script>
<script>
var m,mk,ci,poly,pts=[],drawing=false,dot,K=1,r0=0,d0='';
var $=function(i){return document.getElementById(i)};
var say=function(t){$('msg').textContent=t};
var put=function(la,lo,pan){la=+la.toFixed(4);lo=+lo.toFixed(4);mk.setLatLng([la,lo]);ci.setLatLng([la,lo]);$('la').value=la;$('lo').value=lo;if(pan)m.setView([la,lo],10)};
var setRad=function(){var r=parseFloat($('ra').value);if(r>0)ci.setRadius(r/K*1609.344)};
var fromFields=function(){var la=parseFloat($('la').value),lo=parseFloat($('lo').value);if(!isNaN(la)&&!isNaN(lo))put(la,lo,true)};
var refresh=function(){
  poly.setLatLngs(pts.map(function(p){return p.getLatLng()}));
  var ok=pts.length>=3;
  if(ok){if(m.hasLayer(ci))m.removeLayer(ci)}else{if(!m.hasLayer(ci))ci.addTo(m)}
  $('fn').textContent=pts.length?(pts.length+' corner'+(pts.length==1?'':'s')+(ok?' - fence active, circle ignored':' - need at least 3')):'no fence - using the radius circle';
};
var addPt=function(ll){
  if(pts.length>=20){say('A fence can have up to 20 corners.');return}
  var p=L.marker(ll,{draggable:true,icon:dot}).addTo(m);
  p.on('drag',refresh);p.on('contextmenu',function(){m.removeLayer(p);pts.splice(pts.indexOf(p),1);refresh()});
  pts.push(p);refresh();
};
var undo=function(){var p=pts.pop();if(p)m.removeLayer(p);refresh()};
var clr=function(){while(pts.length)m.removeLayer(pts.pop());refresh()};
var tgl=function(){drawing=!drawing;$('bd').textContent=drawing?'Done drawing':'Draw fence';say(drawing?'Tap the map to add corners.':'')};
async function find(){
  var q=$('q').value.trim();if(!q)return;say('Searching...');
  var zip=/^\d{5}$/.test(q),r=null;
  try{
    if(zip){try{var a=await fetch('https://api.zippopotam.us/us/'+q);if(a.ok){var j=await a.json();var p=j.places[0];r=[+p.latitude,+p.longitude,p['place name']+', '+p['state abbreviation']]}}catch(e){}}
    if(!r){var u='https://nominatim.openstreetmap.org/search?format=json&limit=1&'+(zip?'countrycodes=us&postalcode='+q:'q='+encodeURIComponent(q));
      var b=await fetch(u);var k=await b.json();if(k.length)r=[+k[0].lat,+k[0].lon,k[0].display_name]}
    if(!r){say('Nothing found. Try a fuller address, or tap the map.');return}
    put(r[0],r[1],true);say('Found: '+r[2]+'. Press Save to use it.');
  }catch(e){say('Lookup failed (this device needs internet): '+e)}
}
async function save(){
  var b=new URLSearchParams();b.set('lat',$('la').value);b.set('lon',$('lo').value);b.set('rad',$('ra').value==d0?r0:$('ra').value/K);
  b.set('fence',pts.length>=3?pts.map(function(p){var l=p.getLatLng();return l.lat.toFixed(4)+','+l.lng.toFixed(4)}).join(';'):'');
  try{var r=await fetch('/location',{method:'POST',body:b});say(await r.text())}catch(e){say('Save failed: '+e)}
}
fetch('/location/cur').then(function(r){return r.json()}).then(function(c){
  m=L.map('map').setView([c.lat,c.lon],10);
  L.tileLayer('https://tile.openstreetmap.org/{z}/{x}/{y}.png',{maxZoom:18,attribution:'&copy; OpenStreetMap contributors'}).addTo(m);
  dot=L.divIcon({className:'dot',iconSize:[16,16],iconAnchor:[8,8]});
  mk=L.marker([c.lat,c.lon],{draggable:true}).addTo(m);
  ci=L.circle([c.lat,c.lon],{radius:c.rad*1609.344,color:'#06c',weight:2,fillOpacity:.08}).addTo(m);
  poly=L.polygon([],{color:'#e07000',weight:2,fillOpacity:.12}).addTo(m);
  K=c.u?1.60934:1;r0=c.rad;d0=(c.rad*K).toFixed(1);$('ra').max=Math.round(100*K);if(c.u){$('ru').textContent='kilometers';$('rn').textContent='1 km = 0.62 mi.'}
  $('ra').value=d0;$('la').value=c.lat.toFixed(4);$('lo').value=c.lon.toFixed(4);
  if(c.fence){c.fence.split(';').forEach(function(s){var a=s.split(',');if(a.length==2)addPt([+a[0],+a[1]])});if(pts.length>=3)m.fitBounds(poly.getBounds())}
  refresh();
  m.on('click',function(e){if(drawing)addPt(e.latlng);else put(e.latlng.lat,e.latlng.lng,false)});
  mk.on('dragend',function(){var p=mk.getLatLng();put(p.lat,p.lng,false)});
  $('ra').oninput=setRad;$('la').onchange=fromFields;$('lo').onchange=fromFields;
}).catch(function(e){say('Map failed to load (needs internet on this device): '+e)});
</script>
)HTML";

static bool logoSend(File &f) {                            // sends a stored logo as 4608 bytes of RGB565, whichever format is stored (the logos page and backups always see full color)
  uint8_t ck[384];
  if (f.size() == LOGO_RAW) { int left = LOGO_RAW; while (left > 0) { int n = f.read(ck, left < 384 ? left : 384); if (n <= 0) return false; server.sendContent((const char *)ck, n); left -= n; } return true; }
  uint16_t pal[32]; if (f.size() != LOGO_PAL || f.read((uint8_t *)pal, 64) != 64) return false;
  uint8_t ix[192]; int left = 2304;
  while (left > 0) { int n = f.read(ix, left < 192 ? left : 192); if (n <= 0) return false; for (int k = 0; k < n; k++) { uint16_t v = pal[ix[k] & 31]; ck[2 * k] = v & 255; ck[2 * k + 1] = v >> 8; } server.sendContent((const char *)ck, 2 * n); left -= n; }
  return true;
}
// ---- /logos page: pick PNG/JPG/SVG files named by airline code (DL.png, WN.png); the browser shrinks them to 48x48 ----
const char LOGO_PAGE[] PROGMEM = R"HTML(<!doctype html><meta name=viewport content="width=device-width,initial-scale=1">
<title>Logos</title><body style="font-family:sans-serif;max-width:640px;margin:1em auto;padding:0 1em">
<h2>Airline logos</h2>
<p><label><input type=checkbox id=tr> Transparent background (shows as dark on the display)</label><br>
<label><input type=checkbox id=trw> ...also treat white as transparent (use with the box above)</label><br>
<label><input type=checkbox id=q32> Save with 32 colors (uses half the space, looks the same for flat logos)</label><br>
<small>Applies to everything saved below, whichever method you use. Gray squares in the thumbnails are transparent pixels.</small></p>
<h3>Airlines seen without a logo</h3>
<p>The board remembers every airline it has shown without a logo. Tap one to select it, then add its logo.</p>
<div id=miss>loading...</div>
<div id=sel style="display:none;border:2px solid #c90;padding:.6em;border-radius:6px;margin:.6em 0">
Selected: <b id=selc></b> <span id=seln></span><br>
<button onclick=selSearch()>Search online sources</button>
<button onclick="document.getElementById('self').click()">Upload my own file</button>
<button onclick=selIgnore()>Ignore this airline</button>
<input type=file id=self accept="image/*" style="display:none" onchange=selFile(this)></div>
<p><button onclick=fetchMissing()>Try to fetch all of these automatically</button></p>
<h3>1. Fetch from the internet</h3>
<p>Type airline codes (IATA, 2 letters), separated by commas. Your browser downloads each logo, shrinks it to 48x48 and sends it to the board.</p>
<input id=codes style="width:100%;padding:.5em;box-sizing:border-box" value="WN,DL,AA,UA,G4,FX,5X,AC,WS,B6,NK,AS,F9">
<p><button onclick=fetchAll()>Fetch and upload</button></p>
<h3>2. Search several sources and pick</h3>
<p>Type one code, press Search, then click the logo you like. A gray tail means that source has no logo for it.</p>
<input id=one style="width:8em;padding:.5em" placeholder="5X"> <button onclick=search()>Search</button>
<div id=cands></div>
<h3>3. Or upload your own files</h3>
<p>Files named by code: DL.png, WN.svg ...</p>
<input type=file id=f multiple accept="image/*"> <button onclick=go()>Upload</button>
<h3>Backup and restore</h3>
<p><button onclick=backup()>Download a backup of all logos</button></p>
<p><button onclick=shrinkAll()>Convert saved logos to 32 colors</button> <small>(frees flash space; needs the box above ticked)</small></p>
<p>Restore from a backup file: <input type=file accept=".bin" onchange=restore(this)></p>
<small>The backup is one file with every logo exactly as saved (backgrounds and all). Restoring puts them back on the board, replacing any with the same code.</small>
<pre id=out></pre><h3>On the board</h3><div id=list>loading...</div>
<script>
const out=document.getElementById('out');
const th=new Map();
function tmo(p,ms,msg){let t;return Promise.race([p,new Promise((_,r)=>{t=setTimeout(()=>r(msg),ms)})]).finally(()=>clearTimeout(t))}
function q32(v){const m=new Map();let tr=false;
for(let i=0;i<2304;i++){const c=v[i];if(c==0xF81F)tr=true;else m.set(c,(m.get(c)||0)+1)}
const N=tr?31:32,cs=[...m].map(([c,n])=>({c,n,r:((c>>11)&31)*255/31,g:((c>>5)&63)*255/63,b:(c&31)*255/31}));
let bx=[cs];
if(cs.length<=N)bx=cs.map(p=>[p]);else while(bx.length<N){let bi=-1,bs=0,bk='r';
bx.forEach((a,i)=>{if(a.length<2)return;let t=0;for(const p of a)t+=p.n;for(const k of['r','g','b']){let lo=255,hi=0;for(const p of a){if(p[k]<lo)lo=p[k];if(p[k]>hi)hi=p[k]}const s=(hi-lo)*Math.sqrt(t);if(s>bs){bs=s;bi=i;bk=k}}});
if(bi<0)break;const a=bx[bi].slice().sort((p,q)=>p[bk]-q[bk]);let t=0;for(const p of a)t+=p.n;let h=0,j=0;for(;j<a.length-2;j++){h+=a[j].n;if(h*2>=t)break}
bx.splice(bi,1,a.slice(0,j+1),a.slice(j+1))}
const pal=new Uint16Array(32),rgb=[];
bx.forEach((a,i)=>{let t=0,r=0,g=0,b=0;for(const p of a){t+=p.n;r+=p.r*p.n;g+=p.g*p.n;b+=p.b*p.n}r/=t;g/=t;b/=t;let c=(Math.round(r*31/255)<<11)|(Math.round(g*63/255)<<5)|Math.round(b*31/255);if(c==0xF81F)c=0xF83F;pal[i]=c;rgb.push([r,g,b])});
const n=bx.length,ti=tr?n:-1;if(tr)pal[n]=0xF81F;
const idx=new Map(),out=new Uint8Array(2368),px=new Uint16Array(2304);
for(let i=0;i<32;i++){out[i*2]=pal[i]&255;out[i*2+1]=pal[i]>>8}
for(let i=0;i<2304;i++){const c=v[i];let k;if(c==0xF81F)k=ti;else if(idx.has(c))k=idx.get(c);else{const r=((c>>11)&31)*255/31,g=((c>>5)&63)*255/63,b=(c&31)*255/31;let bd=1e9;k=0;for(let j=0;j<n;j++){const d=(r-rgb[j][0])**2+(g-rgb[j][1])**2+(b-rgb[j][2])**2;if(d<bd){bd=d;k=j}}idx.set(c,k)}
out[64+i]=k;px[i]=pal[k]}
return{out,px}}
function mkLogo(v){return document.getElementById('q32').checked?q32(v):{out:new Uint8Array(v.buffer.slice(0)),px:v}}
async function push(code,src){
const img=new Image();img.crossOrigin='anonymous';img.src=src;
try{await tmo(img.decode(),8000,'that website took too long to answer')}catch(e){img.src='';throw e}
const c=document.createElement('canvas');c.width=c.height=48;const x=c.getContext('2d');const T=document.getElementById('tr').checked,WH=document.getElementById('trw').checked;if(!T){x.fillStyle='#fff';x.fillRect(0,0,48,48)}
const w=img.naturalWidth||48,h=img.naturalHeight||48,k=Math.min(44/w,44/h),dw=w*k,dh=h*k;
x.imageSmoothingQuality='high';x.drawImage(img,(48-dw)/2,(48-dh)/2,dw,dh);
const d=x.getImageData(0,0,48,48).data,v16=new Uint16Array(2304);
for(let i=0;i<2304;i++){let r=d[i*4],g=d[i*4+1],bl=d[i*4+2],a=d[i*4+3],v;
if(T&&(a<128||(WH&&r>=240&&g>=240&&bl>=240)))v=0xF81F;
else{if(T){r=r*a/255;g=g*a/255;bl=bl*a/255}v=((r&0xF8)<<8)|((g&0xFC)<<3)|(bl>>3);if(v==0xF81F)v=0xF83F}
v16[i]=v}
const qq=mkLogo(v16),b=qq.out;
const fd=new FormData();fd.append('f',new Blob([b]),code+'.bin');
const ac=new AbortController(),tm=setTimeout(()=>ac.abort(),20000);let r;
try{r=await fetch('/logos/upload',{method:'POST',body:fd,signal:ac.signal})}catch(e){throw 'the board did not answer (it may be busy, try again)'}finally{clearTimeout(tm)}
if(!r.ok)throw 'board said '+r.status;th.set(code+'.bin',qq.px.buffer.slice(0))}
const SRC=[['Symbol only (Soaring Symbols)',c=>'https://soaringsymbols.org/api/airlines/'+c+'/icon.png?viewbox=auto'],
['Tail (Soaring Symbols)',c=>'https://soaringsymbols.org/api/airlines/'+c+'/tail.png'],
['Collection A',c=>'https://cdn.jsdelivr.net/gh/spydogenesis/airlines-logo@latest/airlines-logo/200x200/'+c+'.png'],
['Collection B',c=>'https://cdn.jsdelivr.net/gh/spydogenesis/airlines-logo@latest/airlines-logo/200x200_v2/'+c+'.png'],
['Google Flights',c=>'https://www.gstatic.com/flights/airline_logos/70px/'+c+'.png'],
['Aviasales',c=>'http://img.wway.io/pics/root/'+c+'@png?exar=1&rs=fit:200:200']];
var search=function(){const code=document.getElementById('one').value.trim().toUpperCase().replace(/[^A-Z0-9]/g,'');const box=document.getElementById('cands');box.innerHTML='';if(!code)return;
for(const [name,fn] of SRC){const d=document.createElement('div');d.style.cssText='display:inline-block;margin:6px;text-align:center;cursor:pointer';
const im=new Image();im.crossOrigin='anonymous';im.style.cssText='width:96px;height:96px;object-fit:contain;border:1px solid #ccc;background:#fff';
im.onload=()=>{d.appendChild(im);d.appendChild(document.createElement('br'));d.append(name)};
im.onerror=()=>{};d.onclick=async()=>{out.textContent='Saving '+code+' ...\n';try{await push(code,im.src);out.textContent=code+' saved from '+name+'\n';load()}catch(e){out.textContent='failed: '+e+'\n'}};
box.appendChild(d);im.src=fn(code);setTimeout(()=>{if(!im.naturalWidth){im.onload=null;im.src=''}},5000)}
box.insertAdjacentHTML('afterbegin','<small id=chk>Checking '+SRC.length+' sources (up to 5 seconds)...</small>');
setTimeout(()=>{const k=document.getElementById('chk');if(k)k.remove();if(!box.querySelector('img'))box.textContent='No source has '+code+' (or none allow the browser to read it). Upload your own file below.'},5500)}
async function backup(){out.textContent='';await load();const parts=[];let n=0;
for(const c of document.querySelectorAll('canvas[data-f]')){const f=c.dataset.f;
const buf=await (await fetch('/logos/raw?f='+f)).arrayBuffer();
if(buf.byteLength!=4608){out.textContent+='skipped '+f+' (incomplete)\n';continue}
const nm=new Uint8Array(8),code=f.replace('.bin','');for(let i=0;i<Math.min(8,code.length);i++)nm[i]=code.charCodeAt(i);
parts.push(nm,new Uint8Array(buf));n++}
const a=document.createElement('a');a.href=URL.createObjectURL(new Blob(parts,{type:'application/octet-stream'}));
a.download='flyoverwall-logos-backup-'+new Date().toISOString().slice(0,10)+'.bin';a.click();out.textContent+=n+' logos backed up\n'}
async function shrinkAll(){out.textContent='';if(!document.getElementById('q32').checked){out.textContent='Tick the 32 colors box first.\n';return}
const buf=await (await fetch('/logos/all')).arrayBuffer(),u=new Uint8Array(buf);let n=0;
for(let o=0;o+4616<=u.length;o+=4616){let code='';for(let i=0;i<8&&u[o+i];i++)code+=String.fromCharCode(u[o+i]);
const q=q32(new Uint16Array(u.slice(o+8,o+4616).buffer)),fd=new FormData();fd.append('f',new Blob([q.out]),code+'.bin');
const r=await fetch('/logos/upload',{method:'POST',body:fd});out.textContent+=code+(r.ok?' converted':' FAILED')+'\n';n++}
out.textContent+=n+' logos converted\n';load()}
async function restore(inp){const f=inp.files[0];if(!f)return;out.textContent='';const b=new Uint8Array(await f.arrayBuffer());let n=0;
for(let o=0;o+4616<=b.length;o+=4616){let code='';for(let i=0;i<8&&b[o+i];i++)code+=String.fromCharCode(b[o+i]);
const fd=new FormData();fd.append('f',new Blob([mkLogo(new Uint16Array(b.slice(o+8,o+4616).buffer)).out]),code+'.bin');
const r=await fetch('/logos/upload',{method:'POST',body:fd});out.textContent+=code+(r.ok?' restored':' FAILED')+'\n';n++}
out.textContent+=n+' logos processed\n';load()}
async function fetchAll(){out.textContent='';
for(let code of document.getElementById('codes').value.split(',')){code=code.trim().toUpperCase().replace(/[^A-Z0-9]/g,'');if(!code)continue;
const srcs=['https://cdn.jsdelivr.net/gh/spydogenesis/airlines-logo@latest/airlines-logo/200x200/'+code+'.png',
'https://cdn.jsdelivr.net/gh/spydogenesis/airlines-logo@latest/airlines-logo/200x200_v2/'+code+'.png'];
let done=false;
for(const u of srcs){try{await push(code,u);out.textContent+=code+' ok\n';done=true;break}catch(e){}}
if(!done)out.textContent+=code+' not found in any source - upload your own '+code+'.png below\n'}load()}
async function go(){out.textContent='';
for(const f of document.getElementById('f').files){const code=f.name.split('.')[0].toUpperCase().replace(/[^A-Z0-9]/g,'');if(!code)continue;
try{await push(code,URL.createObjectURL(f));out.textContent+=code+' ok\n'}catch(e){out.textContent+=f.name+' failed ('+e+')\n'}}load()}
let sel='';
function esc(s){return String(s).replace(/[&<>"']/g,c=>'&#'+c.charCodeAt(0)+';')}
function hilite(){for(const r of document.querySelectorAll('tr.mr'))r.style.background=r.dataset.c==sel?'#ffe9a8':''}
function pick(c,n){sel=c;document.getElementById('selc').textContent=c;document.getElementById('seln').textContent=n?'('+n+')':'';document.getElementById('sel').style.display='block';hilite()}
function unpick(){sel='';document.getElementById('sel').style.display='none';hilite()}
async function loadMiss(){const box=document.getElementById('miss');let j;try{j=await (await fetch('/logos/missing')).json()}catch(e){box.textContent='could not load the list';return}
let h='';if(!j.list.length)h='<p>None yet. An airline appears here after the display shows a flight that has no logo.</p>';
else{h='<table style="border-collapse:collapse;width:100%"><tr><th align=left>Code<th align=left>Airline<th>Flights<th align=left>Last seen</tr>';
for(const e of j.list){const t=e.t?new Date(e.t*1000).toLocaleString():'';
h+='<tr class=mr data-c="'+esc(e.c)+'" data-n="'+esc(e.n)+'" style="cursor:pointer;border-top:1px solid #ddd"><td><b>'+esc(e.c)+'</b><td>'+esc(e.n)+'<td align=center>'+e.k+'<td>'+t+'</tr>'}
h+='</table>'}
if(j.hidden)h+='<p><small>'+j.hidden+' ignored. <a href=# onclick="unign();return false">Show them again</a></small></p>';
box.innerHTML=h;for(const r of box.querySelectorAll('tr.mr'))r.onclick=()=>pick(r.dataset.c,r.dataset.n);
if(sel&&!j.list.some(e=>e.c==sel))unpick();else hilite()}
function selSearch(){if(!sel)return;document.getElementById('one').value=sel;search();document.getElementById('cands').scrollIntoView()}
async function selFile(inp){const f=inp.files[0];if(!f||!sel)return;const c=sel;out.textContent='Saving '+c+' ...\n';
try{await push(c,URL.createObjectURL(f));out.textContent=c+' saved from your file\n'}catch(e){out.textContent='failed: '+e+'\n'}inp.value='';load()}
async function selIgnore(){if(!sel)return;await fetch('/logos/missing/act?a=ign&c='+encodeURIComponent(sel),{method:'POST'});unpick();loadMiss()}
async function unign(){await fetch('/logos/missing/act?a=unign',{method:'POST'});loadMiss()}
function fetchMissing(){const cs=[...document.querySelectorAll('tr.mr')].map(r=>r.dataset.c);if(!cs.length){out.textContent='nothing to fetch\n';return}
document.getElementById('codes').value=cs.join(',');fetchAll()}
function paint(c,buf){const b=new Uint16Array(buf),x=c.getContext('2d'),im=x.createImageData(48,48);for(let i=0;i<2304;i++){const v=b[i];if(v==0xF81F){im.data[i*4]=im.data[i*4+1]=im.data[i*4+2]=45}else{im.data[i*4]=((v>>11)&31)*255/31;im.data[i*4+1]=((v>>5)&63)*255/63;im.data[i*4+2]=(v&31)*255/31}im.data[i*4+3]=255}x.putImageData(im,0,0)}
async function thumbsAll(){const ac=new AbortController(),tm=setTimeout(()=>ac.abort(),20000);
try{const buf=await (await fetch('/logos/all',{signal:ac.signal})).arrayBuffer(),u=new Uint8Array(buf);
for(let o=0;o+4616<=u.length;o+=4616){let code='';for(let i=0;i<8&&u[o+i];i++)code+=String.fromCharCode(u[o+i]);th.set(code+'.bin',buf.slice(o+8,o+4616))}}catch(e){}finally{clearTimeout(tm)}}
let loadN=0;
async function load(){const my=++loadN;
let h;try{h=await tmo(fetch('/logos/list').then(r=>r.text()),10000,'')}catch(e){document.getElementById('list').textContent='The board is busy. Wait a few seconds and reload this page.';return}
if(my!=loadN)return;document.getElementById('list').innerHTML=h;
document.querySelectorAll('a.sh').forEach(a=>a.onclick=e=>{e.preventDefault();fetch('/logos/show?f='+a.dataset.s)});
const cv=[...document.querySelectorAll('canvas[data-f]')];
if(cv.some(c=>!th.has(c.dataset.f)))await thumbsAll();
for(const c of cv){const v=th.get(c.dataset.f);if(v)paint(c,v)}
if(my==loadN)await loadMiss()}
load()
</script>)HTML";


// ---- save / restore all settings as a file ----
String exportSettings(bool secrets) {
  JsonDocument d;
  d["version"] = FW_VERSION;
  d["lat"] = cfg.lat; d["lon"] = cfg.lon; d["rad"] = cfg.radius;
  d["poll"] = cfg.poll; d["cap"] = cfg.aeroCap; d["cyc"] = cfg.cycle; d["hld"] = cfg.holdSec; d["bri"] = cfg.brightness;
  d["mvx"] = cfg.moveX; d["mvy"] = cfg.moveY; d["hop"] = cfg.hopSec; d["hpx"] = cfg.hopPx;
  d["imk"] = cfg.idleMask; d["irn"] = cfg.idleRand; d["iip"] = cfg.idleIp; d["ifl"] = cfg.idleFly; d["icy"] = cfg.idleCycle; d["c24"] = cfg.clk24; d["dfm"] = cfg.dateFmt;
  d["gnd"] = cfg.showGround; d["logp"] = cfg.logOnPanel; d["rdr"] = cfg.showRadar; d["route"] = cfg.needRoute;
  d["hc"] = cfg.hideComm; d["hm"] = cfg.hideMil; d["hp"] = cfg.hidePriv; d["fsp"] = cfg.fnSpace; d["alm"] = cfg.alMode; d["alc"] = cfg.alCode; d["l3m"] = cfg.l3Mode; d["l4m"] = cfg.l4Mode; d["als"] = cfg.alScroll; d["apv"] = cfg.aeroPriv;
#ifdef FW_MINER
  d["mcl"] = cfg.colMine; d["mon"] = cfg.mOn; d["mpz"] = cfg.mPause; d["mclk"] = cfg.mClk; d["mhost"] = cfg.mHost; d["maddr"] = cfg.mAddr; d["mport"] = cfg.mPort; d["mdiff"] = cfg.mDiff; d["mduty"] = cfg.mDuty; d["mcore"] = cfg.mCore; d["mfps"] = cfg.mFps;
#endif
   d["cnp"] = cfg.cntPos;
  d["nen"] = cfg.nightOn; d["nst"] = cfg.nightStart; d["nnd"] = cfg.nightEnd; d["nbr"] = cfg.nightBri;
  d["tfn"] = cfg.timeFont; d["cfn"] = cfg.cityFont; d["cpl"] = cfg.cityPlain; d["ccy"] = cfg.colCity; d["cic"] = cfg.colIcon;
  d["brw"] = cfg.border; d["brc"] = cfg.colBorder; d["ctm"] = cfg.colTime; d["cdt"] = cfg.colDate; d["cst"] = cfg.colScan; d["ckr"] = cfg.clkRot; d["tgr"] = cfg.timeGrad; d["cbl"] = cfg.colonBlink; d["aps"] = cfg.apStack; d["apo"] = cfg.apOwn; d["apc"] = cfg.colAp; d["ctg"] = cfg.colTimeEnd;
  d["alias"] = cfg.alias; d["fence"] = cfg.fence; d["mina"] = cfg.minAlt; d["maxa"] = cfg.maxAlt; d["minm"] = cfg.minMph; d["maxm"] = cfg.maxMph; d["cat"] = cfg.catMask; d["unt"] = cfg.units; d["svr"] = cfg.showVr; d["wxo"] = cfg.wxOn; d["scy"] = cfg.showCity; d["spg"] = cfg.showProg;
  d["trkl"] = cfg.trkList; d["trkw"] = cfg.trkWinH; d["trkv"] = cfg.trkLiveMin;
  d["spe"] = cfg.spEvery; d["ste"] = cfg.stEvery; d["spl"] = cfg.spLive; d["spd"] = cfg.spDwell; d["spo"] = cfg.spOver; d["spt"] = cfg.spTeams; d["sts"] = cfg.stSyms; d["isr"] = cfg.infoSrc; d["smd"] = cfg.signMode; d["fm"] = cfg.fltMode; d["ffk"] = cfg.focusKind; d["fap"] = cfg.fltAp; d["fct"] = cfg.fltCt; d["ffl"] = cfg.focusList; d["emg"] = cfg.emgAlert; d["tka"] = cfg.trkAlso; d["ave"] = cfg.avEvery; d["avm"] = cfg.avModes; d["avi"] = cfg.avIds;
  d["finc"] = cfg.inc; d["fexc"] = cfg.exc;
  d["ntp1"] = cfg.ntp1; d["ntp2"] = cfg.ntp2;
  d["lst"] = cfg.lsType; d["lsa"] = cfg.lsSda; d["lsc"] = cfg.lsScl; d["lsn"] = cfg.lsMin; d["lsx"] = cfg.lsMax; d["lsl"] = cfg.lsLo; d["lsh"] = cfg.lsHi;
  if (secrets) { d["osId"] = cfg.osId; d["osSec"] = cfg.osSecret; d["aero"] = cfg.aeroKey; d["stk"] = cfg.stKey; d["ssid"] = cfg.ssid; d["pass"] = cfg.pass; }
  String out; serializeJsonPretty(d, out);
  return out;
}
int importSettings(const String &body, bool *wifiChanged) {     // returns how many values were applied, -1 = not a settings file
  JsonDocument d;
  if (deserializeJson(d, body)) return -1;
  int n = 0;
  auto setI = [&](const char *k, int &v, int lo, int hi) { if (!d[k].isNull()) { int x = d[k].as<int>(); v = x < lo ? lo : (x > hi ? hi : x); n++; } };
  auto setF = [&](const char *k, float &v, float lo, float hi) { if (!d[k].isNull()) { float x = d[k].as<float>(); v = x < lo ? lo : (x > hi ? hi : x); n++; } };
  auto setB = [&](const char *k, bool &v) { if (!d[k].isNull()) { v = d[k].as<bool>(); n++; } };
  auto setU = [&](const char *k, uint32_t &v) { if (!d[k].isNull()) { v = d[k].as<uint32_t>() & 0xFFFFFF; n++; } };
  auto setS = [&](const char *k, String &v) { if (!d[k].isNull()) { v = d[k].as<String>(); n++; } };
  setF("lat", cfg.lat, -90, 90); setF("lon", cfg.lon, -180, 180); setF("rad", cfg.radius, 1, 100);
  setI("poll", cfg.poll, 15, 3600); setI("cap", cfg.aeroCap, 0, 2000); setI("cyc", cfg.cycle, 2, 120); setI("hld", cfg.holdSec, 0, 60); setI("bri", cfg.brightness, 5, 255);
  setI("mvx", cfg.moveX, 50, 5000); setI("mvy", cfg.moveY, 50, 20000); setI("hop", cfg.hopSec, 0, 3600); setI("hpx", cfg.hopPx, 1, 60);
  setI("imk", cfg.idleMask, 1, 15); setB("irn", cfg.idleRand); setB("iip", cfg.idleIp); setB("ifl", cfg.idleFly); setI("icy", cfg.idleCycle, 10, 3600); setB("c24", cfg.clk24); setI("dfm", cfg.dateFmt, 0, 4);
  setB("gnd", cfg.showGround); setB("logp", cfg.logOnPanel); setB("rdr", cfg.showRadar); setB("route", cfg.needRoute);
  setB("hc", cfg.hideComm); setB("hm", cfg.hideMil); setB("hp", cfg.hidePriv); setB("fsp", cfg.fnSpace); setI("alm", cfg.alMode, 0, 2); setB("alc", cfg.alCode); setB("apv", cfg.aeroPriv);
#ifdef FW_MINER
  setB("mon", cfg.mOn); setB("mpz", cfg.mPause); setB("mclk", cfg.mClk); setS("mhost", cfg.mHost); setS("maddr", cfg.mAddr);
  setU("mcl", cfg.colMine); setI("mport", cfg.mPort, 1, 65535); setF("mdiff", cfg.mDiff, 0.0001f, 1000000.0f); setI("mduty", cfg.mDuty, 10, 100); setI("mcore", cfg.mCore, 0, 1); setI("mfps", cfg.mFps, 1, 4);
  mnReconnect = true;
#endif
   setI("l3m", cfg.l3Mode, 0, 1); setI("l4m", cfg.l4Mode, 0, 1); setB("als", cfg.alScroll); setI("cnp", cfg.cntPos, 0, 1);
  setB("nen", cfg.nightOn); setI("nst", cfg.nightStart, 0, 1439); setI("nnd", cfg.nightEnd, 0, 1439); setI("nbr", cfg.nightBri, 0, 255);
  setI("tfn", cfg.timeFont, 0, 5); setI("cfn", cfg.cityFont, 0, 6); setB("cpl", cfg.cityPlain); setU("ccy", cfg.colCity); setU("cic", cfg.colIcon);
  setI("brw", cfg.border, 0, 3); setU("brc", cfg.colBorder);
  setU("ctm", cfg.colTime); setU("cdt", cfg.colDate); setU("cst", cfg.colScan); setI("ckr", cfg.clkRot, 0, 2); setI("tgr", cfg.timeGrad, 0, 3); setB("cbl", cfg.colonBlink); setB("aps", cfg.apStack); setB("apo", cfg.apOwn); setU("apc", cfg.colAp); setU("ctg", cfg.colTimeEnd);
  setS("alias", cfg.alias); setS("fence", cfg.fence); setI("mina", cfg.minAlt, 0, 60000); setI("maxa", cfg.maxAlt, 0, 60000); setI("minm", cfg.minMph, 0, 2000); setI("maxm", cfg.maxMph, 0, 2000);
  setI("cat", cfg.catMask, 1, 63); setI("unt", cfg.units, 0, 1); setB("svr", cfg.showVr); setB("wxo", cfg.wxOn); setB("scy", cfg.showCity); setB("spg", cfg.showProg);
  setS("ntp1", cfg.ntp1); setS("ntp2", cfg.ntp2);
  setI("lst", cfg.lsType, 0, 2); setI("lsa", cfg.lsSda, 0, 33); setI("lsc", cfg.lsScl, 0, 33); setI("lsn", cfg.lsMin, 1, 255); setI("lsx", cfg.lsMax, 1, 255); setI("lsl", cfg.lsLo, 1, 20000); setI("lsh", cfg.lsHi, 2, 100000);
  setS("trkl", cfg.trkList); setI("trkw", cfg.trkWinH, 0, 168); setI("trkv", cfg.trkLiveMin, 2, 30);
  setI("spe", cfg.spEvery, 0, 120); setI("ste", cfg.stEvery, 0, 120); setI("spl", cfg.spLive, 0, 2); setI("spd", cfg.spDwell, 5, 30); setB("spo", cfg.spOver); setS("spt", cfg.spTeams); setS("sts", cfg.stSyms); setI("isr", cfg.infoSrc, 0, 7); setI("smd", cfg.signMode, 0, 3); setI("fm", cfg.fltMode, 0, 3); setI("ffk", cfg.focusKind, 0, 2); setS("fap", cfg.fltAp); setS("fct", cfg.fltCt); setS("ffl", cfg.focusList); setB("emg", cfg.emgAlert); setB("tka", cfg.trkAlso); setI("ave", cfg.avEvery, 0, 120); setI("avm", cfg.avModes, 0, 15); setS("avi", cfg.avIds);
  setS("finc", cfg.inc); setS("fexc", cfg.exc);
  setS("osId", cfg.osId); setS("osSec", cfg.osSecret); setS("aero", cfg.aeroKey); setS("stk", cfg.stKey);
  spParseTeams(); spParseSyms(); spResetSched(); avParseIds(); avReset(); parseGuided();
  String oldSsid = cfg.ssid, oldPass = cfg.pass;
  setS("ssid", cfg.ssid); setS("pass", cfg.pass);
  *wifiChanged = (cfg.ssid != oldSsid) || (cfg.pass != oldPass);
  return n;
}

// ---- time zones: US zones, or a UTC offset typed in for anywhere else ----
struct UsZone { const char *name, *label, *rule; };
static const UsZone US_ZONES[] = {
  {"US/Eastern",  "Eastern (New York)",                           "EST5EDT,M3.2.0,M11.1.0"},
  {"US/Central",  "Central (Chicago)",                            "CST6CDT,M3.2.0,M11.1.0"},
  {"US/Mountain", "Mountain (Denver)",                            "MST7MDT,M3.2.0,M11.1.0"},
  {"US/Arizona",  "Mountain, no daylight saving (Arizona)",       "MST7"},
  {"US/Pacific",  "Pacific (Los Angeles)",                        "PST8PDT,M3.2.0,M11.1.0"},
  {"US/Alaska",   "Alaska",                                       "AKST9AKDT,M3.2.0,M11.1.0"},
  {"US/Hawaii",   "Hawaii",                                       "HST10"},
  {"US/Atlantic", "Atlantic (Puerto Rico, no daylight saving)",   "AST4"}
};
const int US_ZN = 8;
const char *usRule(const String &name) { for (int i = 0; i < US_ZN; i++) if (name == US_ZONES[i].name) return US_ZONES[i].rule; return nullptr; }
bool parseUtcOffset(String t, int &mins) {                // "+5:30", "-3", "5.5" -> minutes east of UTC; -12:00 to +14:00
  t.trim(); if (!t.length()) return false;
  int sign = 1, i = 0; if (t[0] == '+') i = 1; else if (t[0] == '-') { sign = -1; i = 1; }
  String r = t.substring(i); if (!r.length()) return false;
  int h = 0, m = 0; int c = r.indexOf(':');
  for (unsigned k = 0; k < r.length(); k++) if (!(isdigit((unsigned char)r[k]) || r[k] == ':' || r[k] == '.')) return false;
  if (c >= 0) { h = r.substring(0, c).toInt(); m = r.substring(c + 1).toInt(); if (m < 0 || m > 59) return false; }
  else if (r.indexOf('.') >= 0) { float f = r.toFloat(); h = (int)f; m = (int)lroundf((f - h) * 60.0f); }
  else h = r.toInt();
  int total = sign * (h * 60 + m);
  if (total < -12 * 60 || total > 14 * 60) return false;
  mins = total; return true;
}
String utcRule(int mins, String &name) {                   // fixed offset in POSIX form (signs are reversed there), no daylight saving
  int a = abs(mins), h = a / 60, mi = a % 60; char b[40], n[16];
  snprintf(n, sizeof n, "UTC%c%02d:%02d", mins < 0 ? '-' : '+', h, mi); name = n;
  snprintf(b, sizeof b, "<%c%02d%02d>%c%d:%02d", mins < 0 ? '-' : '+', h, mi, mins > 0 ? '-' : '+', h, mi);
  return String(b);
}
String tzFieldsHtml() {                                    // time zone choice, shared by the setup wizard and Settings
  String h;
  bool isUtc = cfg.tzName.startsWith("UTC") && !usRule(cfg.tzName), isUs = usRule(cfg.tzName) != nullptr;
  h += "<label>Time zone<select name='tz'>";
  for (int k = 0; k < US_ZN; k++) h += String("<option value='") + US_ZONES[k].name + "'" + (cfg.tzName == US_ZONES[k].name ? " selected" : "") + ">" + US_ZONES[k].label + "</option>";
  if (!isUs && !isUtc && cfg.tzName.length()) h += "<option value='keep' selected>Keep current: " + esc(cfg.tzName) + "</option>";
  h += String("<option value='utc'") + (isUtc ? " selected" : "") + ">Other: enter a UTC offset</option></select></label>";
  String uo = isUtc ? cfg.tzName.substring(3) : String("");
  h += "<label>UTC offset (only for 'Other'), for example -3, +5:30 or +9<input name='uo' value='" + esc(uo) + "' placeholder='+5:30'></label>";
  h += "<p><small>US zones change for daylight saving automatically. A typed UTC offset is fixed: change it yourself when your clocks change.</small></p>";
  return h;
}
// returns "" when applied (or nothing sent), otherwise a message for the owner
String applyTzArgs() {
  if (!server.hasArg("tz")) return "";
  String zn = server.arg("tz"), zrule = "", zname = zn; int uoff = 0;
  if (zn == "keep") return "";
  else if (zn == "utc") { if (!parseUtcOffset(server.arg("uo"), uoff)) return "The UTC offset was not understood (use -12 to +14, like -3 or +5:30), so the time zone was not changed."; zrule = utcRule(uoff, zname); }
  else { const char *u = usRule(zn); if (!u) return "Time zone not recognized."; zrule = u; }
  if (zrule != cfg.tz || zname != cfg.tzName) { cfg.tz = zrule; cfg.tzName = zname; ntpApply(); idleKey[0] = 0; }
  return "";
}
int obAutoStep() {                                         // first step that still needs doing
  if (!cfg.hwDone) return 1;
  if (cfg.webPass == DEF_WEB_PASS) return 2;
  if (WiFi.status() != WL_CONNECTED && (cfg.ssid.length() == 0 || cfg.ssid == "YOUR_WIFI_NAME")) return 3;
  if (signPlanes() && (!cfg.osId.length() || !cfg.osSecret.length() || !(cfg.terms & 1))) return 5;
  return 7;
}
String obDonePage() {
  String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>body{font-family:sans-serif;max-width:560px;margin:1em auto;padding:0 1em}li{margin:.7em 0}.btn{padding:.7em 1.3em;font-size:1em;border:0;border-radius:6px;background:#06c;color:#fff;text-decoration:none;display:inline-block}.g{background:#888}small{color:#555}</style></head><body><h2>Setup complete</h2><p>The display is now looking for planes. Here is what most owners do next:</p><ol>");
  h += F("<li><b><a href='/logos'>Add airline logos</a></b><br><small>None come with the display. Upload or fetch logos for the airlines you see most. Logos belong to their airlines, so use them only as you are permitted to.</small></li>");
  if (!cfg.aeroKey.length() || !(cfg.terms & 2)) h += F("<li><b><a href='/setup?s=5'>Add a FlightAware key</a></b><br><small>Adds routes, airline names and aircraft types. Without it planes show without routes.</small></li>");
  h += F("<li><b><a href='/track'>Track a trip</a></b><br><small>Add a flight number and date and the display follows it, before and after takeoff.</small></li>"
         "<li><b><a href='/filters'>Hide or show certain flights</a></b><br><small>Include or exclude airlines, aircraft types and airports.</small></li>");
  if (cfg.terms & 4) h += F("<li><b><a href='/location'>Draw an exact search area</a></b><br><small>Replace the circle with a shape that follows your view.</small></li>");
  h += F("<li><b><a href='/airlines'>Check airline names</a></b><br><small>Fix any name that looks wrong or add your own.</small></li>"
         "<li><b><a href='/settings'>Settings</a></b><br><small>Night dimming, colors, screensaver motion and fonts. Back up your settings on the System page.</small></li>"
         "<li><b><a href='/log'>Look at the log</a></b><br><small>If nothing shows up, the log says why.</small></li></ol>"
         "<p><a class='btn' href='/settings'>Go to Settings</a> <a class='btn g' href='/setup?s=1'>Redo Setup Wizard</a></p>" FW_FOOT "</body></html>");
  return h;
}
String obPage(int s, const String &err) {
  String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>body{font-family:sans-serif;max-width:560px;margin:1em auto;padding:0 1em}label{display:block;margin:.6em 0}input,select{padding:.5em;font-size:1em;width:100%;box-sizing:border-box}input[type=checkbox]{width:auto}button,.btn{padding:.7em 1.3em;font-size:1em;border:0;border-radius:6px;background:#06c;color:#fff;text-decoration:none;display:inline-block}.g{background:#888}.e{color:#b00}.ok{color:#070}small{color:#555}</style></head><body><h2>FlyoverWall setup</h2>");
  h += "<p><small>Step " + String(s) + " of 9</small></p><progress value='" + String(s) + "' max='9' style='width:100%'></progress>";
  if (err.length()) h += "<p class='e'>" + esc(err) + "</p>";
  h += "<form method='POST' action='/setup/save'><input type='hidden' name='s' value='" + String(s) + "'>";
  if (s == 1) {
    h += F("<h3>Your display hardware</h3><p>Tell FlyoverWall what you built. Everything else depends on this.</p><p><small>Not sure? <a href='/hwtest'>Test the panels</a> shows a numbered pattern on each one. Come back to this page afterward.</small></p>");
    if (flipActive) {
      String cur = String(cfg.shield), oth = String(cfg.shield == 2 ? 1 : 2);
      h += "<div style='background:#fff3cd;padding:.7em;border-radius:6px;margin:.6em 0'><b>Can you read the setup screen on the sign?</b><br>The sign is using adapter board <b>V" + cur + ".x</b> right now. It switches to the other version every 45 seconds until you answer.<div style='margin-top:.6em'>"
           "<button type='submit' formaction='/setup/shield' formnovalidate name='v' value='" + cur + "'>Yes, I can read it</button> "
           "<button type='submit' formaction='/setup/shield' formnovalidate name='v' value='" + oth + "'>No, try V" + oth + ".x</button></div></div>";
    }
    h += String("<label>SeenGreat adapter board version<select name='shd'><option value='1'") + (cfg.shield == 1 ? " selected" : "") + ">V1.x (rev 1.x)</option><option value='2'" + (cfg.shield == 2 ? " selected" : "") + ">V2.x (rev 2.x)</option></select></label>"
         "<label>Number of 64x64 panels<select name='pnl'>" + panelOpts(cfg.panels) + "</select></label>" + depthSelectHtml() + tileSelectHtml() +
         "<p><small>Until you save this step the display uses one panel, so only the first panel (the one wired to the board) lights up. The board version is printed on your adapter. If the panels stay dark after this, come back and try the other version. If either choice changes, the display restarts and setup continues at the next step.</small></p>";
  } else if (s == 2) {
    bool def = cfg.webPass == DEF_WEB_PASS;
    h += F("<h3>Welcome. First, a password.</h3><p>This protects your display's web pages and software updates.</p>");
    if (def) h += F("<label>New password (8 or more characters)<input type='password' name='np' autocomplete='new-password'></label><label>Again<input type='password' name='np2' autocomplete='new-password'></label><p><small>You will be asked to sign in again with the new password. The user name stays admin.</small></p>");
    else h += F("<p class='ok'>Password already changed. You can continue.</p>");
  } else if (s == 3) {
    h += F("<h3>Home Wi-Fi</h3><p>The display needs your home Wi-Fi (2.4 GHz).</p>");
    if (WiFi.status() == WL_CONNECTED) h += "<p class='ok'>Connected to " + esc(WiFi.SSID()) + ". Leave this blank to keep it.</p>";
    else h += F("<p class='e'>Not connected to a Wi-Fi network yet.</p>");
    h += wifiPickerHtml("");
    h += F("<label>Wi-Fi password<input type='password' name='wp' autocomplete='off'></label><p><small>Saving a new network restarts the display. Reconnect your phone or computer to your home Wi-Fi, then open <b>http://flyoverwall.local/setup?s=4</b> to continue.</small></p>");
  } else if (s == 4) {
    h += F("<h3>What should the sign show?</h3><p>You can change this any time on Settings, tab 1 Start.</p>");
    auto card = [&](int v, const char *t, const char *d) { return String("<label style='border:1px solid #ccc;border-radius:6px;padding:.6em 1em;display:block;margin:.5em 0'><input type='radio' name='smd' value='") + v + "'" + (cfg.signMode == v ? " checked" : "") + "> <b>" + t + "</b><br><small>" + d + "</small></label>"; };
    h += card(0, "Planes overhead", "The classic sign: flights over your house. Optional sports, stock and airport weather screens step in on a timer. Needs a free OpenSky account (next steps).");
    h += card(1, "Information board only", "No planes. The sign loops through the sports scores, stock quotes and airport weather you choose. No OpenSky account needed.");
    h += card(2, "Information board, planes interrupt", "The same loop, and a plane takes over the display while it is overhead. Needs a free OpenSky account.");
    h += card(3, "Tracked flights only", "Follow the specific flights you add on the Track page. Needs a FlightAware key, not an OpenSky account.");
    h += F("<p><small>Sports, stocks and airport weather are set up two steps from now.</small></p>");
  } else if (s == 5) {
    h += F("<h3>Your data accounts</h3><p>FlyoverWall uses your own free accounts. Nothing works until you accept each service's terms.</p>");
    h += "<div style='border:1px solid #ccc;border-radius:6px;padding:.6em 1em'><b>OpenSky Network</b> (required for planes, not needed for an information board only: finds the planes)<br><small>Create a free account at opensky-network.org and an API client on its account page.</small>"
         "<label>Client ID<input name='osid' value='" + esc(cfg.osId) + "' autocomplete='off'></label>"
         "<label>Client secret<input type='password' name='ossec' placeholder='" + String(cfg.osSecret.length() ? "(saved, leave blank to keep)" : "") + "' autocomplete='off'></label>"
         "<label><input type='checkbox' name='os' value='1'" + ((cfg.terms & 1) ? " checked" : "") + "> I have read the <a href='https://opensky-network.org/about/terms-of-use' target='_blank'>OpenSky terms</a> and will use my account as they allow.</label></div>";
    h += "<div style='border:1px solid #ccc;border-radius:6px;padding:.6em 1em;margin-top:.8em'><b>FlightAware AeroAPI</b> (optional: adds routes, airline and aircraft type, and tracked flights; it may cost you money)<br><small>Skip it and the display shows planes without routes.</small>"
         "<label>API key<input type='password' name='aero' placeholder='" + String(cfg.aeroKey.length() ? "(saved, leave blank to keep)" : "") + "' autocomplete='off'></label>"
         "<label><input type='checkbox' name='fa' value='1'" + ((cfg.terms & 2) ? " checked" : "") + "> I have read the <a href='https://www.flightaware.com/about/termsofuse' target='_blank'>FlightAware terms</a>, will use the key as my plan allows, and understand lookups may cost me.</label></div>";
    h += String("<div style='border:1px solid #ccc;border-radius:6px;padding:.6em 1em;margin-top:.8em'><b>Map and ZIP lookup</b> (optional: helps set your location)"
         "<label><input type='checkbox' name='mp' value='1'") + ((cfg.terms & 4) ? " checked" : "") + "> I have read the <a href='https://operations.osmfoundation.org/policies/tiles/' target='_blank'>OpenStreetMap</a> and <a href='https://operations.osmfoundation.org/policies/nominatim/' target='_blank'>Nominatim</a> policies and will use the map lightly. ZIP lookup uses Zippopotam.us.</label></div>";
  } else if (s == 6) {
    h += F("<h3>Extra screens (optional)</h3><p>Each is off until you accept its terms. Skip any you do not want.</p>");
    h += "<div style='border:1px solid #ccc;border-radius:6px;padding:.6em 1em'><b>Sports scores</b><br><small>Your teams in MLB, NFL, NBA, NHL, college and soccer. Pick the teams on Settings, tab 4 Screens, after setup.</small>"
         "<label><input type='checkbox' name='sp' value='1'" + String((cfg.terms & 16) ? " checked" : "") + "> I accept the ESPN and MLB feed terms on the <a href='/terms' target='_blank'>Terms page</a> (personal, non-commercial use; unofficial feeds).</label></div>";
    h += "<div style='border:1px solid #ccc;border-radius:6px;padding:.6em 1em;margin-top:.8em'><b>Stock quotes</b><br><small>Free key from twelvedata.com. Index funds such as SPY, QQQ and DIA work on the free plan.</small>"
         "<label>Symbols (up to 5, separated by commas)<input name='sts' value='" + esc(cfg.stSyms) + "'></label>"
         "<label>Twelve Data key<input type='password' name='stk' autocomplete='off' placeholder='" + String(cfg.stKey.length() ? "(saved, leave blank to keep)" : "") + "'></label>"
         "<label><input type='checkbox' name='st' value='1'" + ((cfg.terms & 32) ? " checked" : "") + "> I accept the Twelve Data terms on the <a href='/terms' target='_blank'>Terms page</a>.</label></div>";
    h += "<div style='border:1px solid #ccc;border-radius:6px;padding:.6em 1em;margin-top:.8em'><b>Airport weather</b><br><small>METAR, TAF, runway winds and sunrise or sunset for up to 3 airports. Free NOAA data, no key. For interest only, never for flight planning.</small>"
         "<label>Airports (ICAO codes, e.g. KMCI, KOJC)<input name='avi' value='" + esc(cfg.avIds) + "'></label>"
         "<label><input type='checkbox' name='av' value='1'" + ((cfg.terms & 64) ? " checked" : "") + "> I accept the NOAA terms on the <a href='/terms' target='_blank'>Terms page</a>.</label></div>";
    if (cfg.signMode == 0) h += F("<p><small>These screens step in on a timer. Set how often, and which screens, on Settings, tab 4 Screens. They stay off until you pick a time there.</small></p>");
    else h += F("<p><small>On an information board the screens you set up here loop all the time.</small></p>");
  } else if (s == 7) {
    h += F("<h3>Where are you?</h3><p>The display shows planes near this spot.</p>");
    if (cfg.terms & 4) h += F("<label>US ZIP code<input id='zip' inputmode='numeric' maxlength='5' style='width:60%'> <button type='button' class='g' onclick='zl()'>Find</button></label><p id='zm'><small></small></p>"
         "<script>async function zl(){const z=document.getElementById('zip').value.trim(),m=document.getElementById('zm');try{const r=await fetch('https://api.zippopotam.us/us/'+z);if(!r.ok)throw 0;const p=(await r.json()).places[0];document.getElementsByName('lat')[0].value=p.latitude;document.getElementsByName('lon')[0].value=p.longitude;m.textContent='Found '+p['place name']+', '+p['state abbreviation'];}catch(e){m.textContent='Not found. Type the latitude and longitude instead.'}}</script>");
    else h += F("<p><small>Tick Map and ZIP lookup in step 5 to find your location by ZIP code. Or type your latitude and longitude.</small></p>");
    h += "<label>Latitude<input name='lat' value='" + String(cfg.lat, 4) + "'></label><label>Longitude<input name='lon' value='" + String(cfg.lon, 4) + "'></label>" +
         (cfg.units ? "<label>Search radius (kilometers, 2 to 48)<input name='rad' type='number' step='0.5' min='1.6' max='48' value='" + String(cfg.radius * 1.60934f, 1) + "'></label>"
                    : "<label>Search radius (miles, 1 to 30)<input name='rad' type='number' step='0.5' min='1' max='30' value='" + String(cfg.radius, 1) + "'></label>");
    h += tzFieldsHtml();
    h += F("<p><small>You can draw an exact area later on the <a href='/location'>location page</a>.</small></p>");
  } else if (s == 8) {
    h += F("<h3>How it looks</h3>");
    h += "<label>Units<select name='unt'><option value='0'" + String(cfg.units == 0 ? " selected" : "") + ">Miles, feet, mph</option><option value='1'" + String(cfg.units == 1 ? " selected" : "") + ">Kilometers, meters, km/h</option></select></label>"
         "<label>Brightness (5 to 255)<input name='bri' type='number' min='5' max='255' value='" + String(cfg.brightness) + "'></label>"
         "<label>Airline line<select name='alm'><option value='0'" + String(cfg.alMode == 0 ? " selected" : "") + ">Auto (number only when a logo shows)</option><option value='1'" + String(cfg.alMode == 1 ? " selected" : "") + ">Name and number</option><option value='2'" + String(cfg.alMode == 2 ? " selected" : "") + ">Number only</option></select></label>"
         "<label>Flight counter<select name='cnp'><option value='0'" + String(cfg.cntPos == 0 ? " selected" : "") + ">Upper right</option><option value='1'" + String(cfg.cntPos == 1 ? " selected" : "") + ">Small, under the logo</option></select></label>"
         "<label>Clock<select name='c24'><option value='0'" + String(cfg.clk24 ? "" : " selected") + ">12-hour (3:45 PM)</option><option value='1'" + String(cfg.clk24 ? " selected" : "") + ">24-hour (15:45)</option></select></label>"
         "<label>Date style<select name='dfm'><option value='0'" + String(cfg.dateFmt == 0 ? " selected" : "") + ">Sun Dec 13 2026</option><option value='1'" + String(cfg.dateFmt == 1 ? " selected" : "") + ">Sun 13 Dec 2026</option><option value='2'" + String(cfg.dateFmt == 2 ? " selected" : "") + ">2026-12-13</option><option value='3'" + String(cfg.dateFmt == 3 ? " selected" : "") + ">13/12/2026</option><option value='4'" + String(cfg.dateFmt == 4 ? " selected" : "") + ">12/13/2026</option></select></label>"
         "<label><input type='checkbox' name='hp' value='1'" + (cfg.hidePriv ? " checked" : "") + "> Hide private planes</label><p><small>Everything else is on Settings whenever you want it.</small></p>";
  } else {
    h += F("<h3>All set</h3><ul>");
    h += String("<li>Password: ") + (cfg.webPass != DEF_WEB_PASS ? "changed" : "<span class='e'>still the factory password</span>") + "</li>";
    h += String("<li>Wi-Fi: ") + (WiFi.status() == WL_CONNECTED ? "connected to " + esc(WiFi.SSID()) : String("<span class='e'>not connected</span>")) + "</li>";
    h += String("<li>Sign: ") + (cfg.signMode == 0 ? "planes overhead" : (cfg.signMode == 1 ? "information board only" : (cfg.signMode == 3 ? "tracked flights only" : "information board, planes interrupt"))) + "</li>";
    h += String("<li>OpenSky: ") + (((cfg.terms & 1) && cfg.osId.length() && cfg.osSecret.length()) ? "ready" : (!signPlanes() ? "not needed" : "<span class='e'>needs keys and terms</span>")) + "</li>";
    h += String("<li>Sports: ") + (((cfg.terms & 16) && cfg.spTeams.length()) ? "on" : "off") + " &middot; Stocks: " + (((cfg.terms & 32) && cfg.stKey.length()) ? "on" : "off") + " &middot; Airport weather: " + (((cfg.terms & 64) && cfg.avIds.length()) ? "on" : "off") + "</li>";
    if (cfg.signMode != 0 && !infoConfigured()) h += F("<li><span class='e'>The information board has nothing to show yet.</span> Pick teams, stocks or airports on Settings, tab 4 Screens.</li>");
    h += String("<li>FlightAware: ") + (((cfg.terms & 2) && cfg.aeroKey.length()) ? "on" : "off (planes show without routes)") + "</li>";
    h += String("<li>Location: ") + String(cfg.lat, 3) + ", " + String(cfg.lon, 3) + ", " + String(cfg.radius, 1) + " mi</li></ul><p>Press Finish and the display " + String(cfg.signMode == 1 ? "starts showing your screens." : "starts looking for planes.") + "</p>";
  }
  h += "<p>";
  if (s > 1) h += "<a class='btn g' href='/setup?s=" + String(s - 1) + "'>Back</a> ";
  h += String("<button type='submit'>") + (s == 9 ? "Finish" : "Next") + "</button></p></form>";
  if (s < 9) h += F("<p><small><a href='/settings'>Skip setup and use Settings</a></small></p>");
  return h + "" FW_FOOT "</body></html>";
}
// ======== remote access through signhq.app (optional: the SignHQ app on your phone, away from home Wi-Fi) ========
// Off until the app pairs with the sign over the home network (POST /remote/pair). Then the sign asks signhq.app for a new command
// every 5 to 300 seconds (the server says how often), and posts its settings there whenever they change. Everything is end-to-end
// encrypted with a secret that only the phone and this sign know; signhq.app only stores encrypted messages it cannot read.
// It never carries the Wi-Fi name or password, account keys, firmware, logos or the web password (see rmKeyOk()).
#if __has_include(<mbedtls/gcm.h>)
#include <mbedtls/md.h>
#include <mbedtls/gcm.h>
#define RM_MBED 1                                          // ESP32 Arduino core 3.x: classic mbedtls calls
#else
#include <psa/crypto.h>                                    // ESP32 Arduino core 4.x hides those headers: same crypto through the PSA interface
static bool rmPsaOk() { static bool done = false, ok = false; if (!done) { ok = psa_crypto_init() == PSA_SUCCESS; done = true; } return ok; }
#endif
// ==== remote access: crypto and message format (see docs/relay-spec.md in the SignHQ repository) ====
// Keys: id, auth and enc come from HMAC-SHA256 of fixed labels, keyed with the 32-byte pairing secret.
// A message is base64url(seq[4] || nonce[12] || ciphertext || tag[16]), AES-256-GCM, AAD = id + direction letter + seq[4].
static bool rmHmac(const uint8_t *key, size_t kl, const char *msg, uint8_t out[32]) {
#ifdef RM_HOST
  unsigned int ol = 32; return HMAC(EVP_sha256(), key, (int)kl, (const uint8_t *)msg, strlen(msg), out, &ol) != NULL;
#elif defined(RM_MBED)
  return mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), key, kl, (const uint8_t *)msg, strlen(msg), out) == 0;
#else
  if (!rmPsaOk()) return false;
  psa_key_attributes_t a = PSA_KEY_ATTRIBUTES_INIT; psa_key_id_t id = 0;
  psa_set_key_type(&a, PSA_KEY_TYPE_HMAC); psa_set_key_bits(&a, kl * 8); psa_set_key_usage_flags(&a, PSA_KEY_USAGE_SIGN_MESSAGE); psa_set_key_algorithm(&a, PSA_ALG_HMAC(PSA_ALG_SHA_256));
  if (psa_import_key(&a, key, kl, &id) != PSA_SUCCESS) return false;
  size_t ol = 0; bool ok = psa_mac_compute(id, PSA_ALG_HMAC(PSA_ALG_SHA_256), (const uint8_t *)msg, strlen(msg), out, 32, &ol) == PSA_SUCCESS && ol == 32;
  psa_destroy_key(id); return ok;
#endif
}
static bool rmGcm(bool enc, const uint8_t key[32], const uint8_t iv[12], const uint8_t *aad, size_t al, const uint8_t *in, size_t n, uint8_t *out, uint8_t tag[16]) {
#ifdef RM_HOST
  EVP_CIPHER_CTX *c = EVP_CIPHER_CTX_new(); int l = 0, t = 0; bool ok = c != NULL;
  if (ok) ok = EVP_CipherInit_ex(c, EVP_aes_256_gcm(), NULL, NULL, NULL, enc ? 1 : 0) == 1;
  if (ok) ok = EVP_CIPHER_CTX_ctrl(c, EVP_CTRL_GCM_SET_IVLEN, 12, NULL) == 1;
  if (ok) ok = EVP_CipherInit_ex(c, NULL, NULL, key, iv, enc ? 1 : 0) == 1;
  if (ok && !enc) ok = EVP_CIPHER_CTX_ctrl(c, EVP_CTRL_GCM_SET_TAG, 16, tag) == 1;
  if (ok) ok = EVP_CipherUpdate(c, NULL, &l, aad, (int)al) == 1;
  if (ok) ok = EVP_CipherUpdate(c, out, &l, in, (int)n) == 1;
  if (ok) ok = EVP_CipherFinal_ex(c, out + l, &t) == 1;
  if (ok && enc) ok = EVP_CIPHER_CTX_ctrl(c, EVP_CTRL_GCM_GET_TAG, 16, tag) == 1;
  if (c) EVP_CIPHER_CTX_free(c);
  return ok;
#elif !defined(RM_MBED)
  if (!rmPsaOk()) return false;
  psa_key_attributes_t a = PSA_KEY_ATTRIBUTES_INIT; psa_key_id_t id = 0;
  psa_set_key_type(&a, PSA_KEY_TYPE_AES); psa_set_key_bits(&a, 256); psa_set_key_usage_flags(&a, PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT);
  psa_set_key_algorithm(&a, PSA_ALG_AEAD_WITH_SHORTENED_TAG(PSA_ALG_GCM, 16));
  if (psa_import_key(&a, key, 32, &id) != PSA_SUCCESS) return false;
  uint8_t *tmp = (uint8_t *)malloc(n + 16); if (!tmp) { psa_destroy_key(id); return false; }
  size_t ol = 0; bool ok;
  if (enc) {
    ok = psa_aead_encrypt(id, PSA_ALG_AEAD_WITH_SHORTENED_TAG(PSA_ALG_GCM, 16), iv, 12, aad, al, in, n, tmp, n + 16, &ol) == PSA_SUCCESS && ol == n + 16;
    if (ok) { memcpy(out, tmp, n); memcpy(tag, tmp + n, 16); }
  } else {
    uint8_t *ct = (uint8_t *)malloc(n + 16); ok = ct != NULL;
    if (ok) { memcpy(ct, in, n); memcpy(ct + n, tag, 16); ok = psa_aead_decrypt(id, PSA_ALG_AEAD_WITH_SHORTENED_TAG(PSA_ALG_GCM, 16), iv, 12, aad, al, ct, n + 16, tmp, n + 16, &ol) == PSA_SUCCESS && ol == n; if (ok) memcpy(out, tmp, n); free(ct); }
  }
  free(tmp); psa_destroy_key(id); return ok;
#else
  mbedtls_gcm_context g; mbedtls_gcm_init(&g);
  bool ok = mbedtls_gcm_setkey(&g, MBEDTLS_CIPHER_ID_AES, key, 256) == 0;
  if (ok) ok = enc ? mbedtls_gcm_crypt_and_tag(&g, MBEDTLS_GCM_ENCRYPT, n, iv, 12, aad, al, in, out, 16, tag) == 0
                   : mbedtls_gcm_auth_decrypt(&g, n, iv, 12, aad, al, tag, 16, in, out) == 0;
  mbedtls_gcm_free(&g);
  return ok;
#endif
}
static void rmRandom(uint8_t *b, size_t n) {
#ifdef RM_HOST
  for (size_t i = 0; i < n; i++) b[i] = (uint8_t)(0xA0 + i);
#else
  esp_fill_random(b, n);
#endif
}
static size_t rmB64Enc(const uint8_t *in, size_t n, char *out) {                // base64url, no padding
  static const char T[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
  size_t o = 0, i = 0;
  for (; i + 2 < n; i += 3) { uint32_t v = (in[i] << 16) | (in[i + 1] << 8) | in[i + 2]; out[o++] = T[v >> 18]; out[o++] = T[(v >> 12) & 63]; out[o++] = T[(v >> 6) & 63]; out[o++] = T[v & 63]; }
  if (n - i == 1) { uint32_t v = in[i] << 16; out[o++] = T[v >> 18]; out[o++] = T[(v >> 12) & 63]; }
  else if (n - i == 2) { uint32_t v = (in[i] << 16) | (in[i + 1] << 8); out[o++] = T[v >> 18]; out[o++] = T[(v >> 12) & 63]; out[o++] = T[(v >> 6) & 63]; }
  out[o] = 0; return o;
}
static int rmB64Dec(const char *in, size_t n, uint8_t *out, size_t cap) {      // returns bytes, or -1
  uint32_t acc = 0; int bits = 0; size_t o = 0;
  for (size_t i = 0; i < n; i++) {
    char c = in[i]; int v;
    if (c >= 'A' && c <= 'Z') v = c - 'A'; else if (c >= 'a' && c <= 'z') v = c - 'a' + 26; else if (c >= '0' && c <= '9') v = c - '0' + 52;
    else if (c == '-') v = 62; else if (c == '_') v = 63; else return -1;
    acc = (acc << 6) | v; bits += 6;
    if (bits >= 8) { bits -= 8; if (o >= cap) return -1; out[o++] = (uint8_t)(acc >> bits); acc &= (1u << bits) - 1; }
  }
  if (bits >= 6) return -1;                                                      // a stray sixth bit: not valid base64url
  return (int)o;
}
static bool rmDerive(RmKeys &k, const uint8_t secret[32]) {
  uint8_t h[32]; k.ok = false;
  if (!rmHmac(secret, 32, "signhq/id", h)) return false;
  for (int i = 0; i < 16; i++) { static const char X[] = "0123456789abcdef"; k.id[2 * i] = X[h[i] >> 4]; k.id[2 * i + 1] = X[h[i] & 15]; }
  k.id[32] = 0;
  if (!rmHmac(secret, 32, "signhq/auth", h)) return false;
  rmB64Enc(h, 32, k.auth);
  if (!rmHmac(secret, 32, "signhq/enc", k.enc)) return false;
  k.ok = true; return true;
}
static void rmAad(const RmKeys &k, char dir, uint32_t seq, uint8_t aad[37]) {
  memcpy(aad, k.id, 32); aad[32] = (uint8_t)dir;
  aad[33] = seq >> 24; aad[34] = seq >> 16; aad[35] = seq >> 8; aad[36] = seq;
}
// Opens message m sent in direction dir ('d' app to sign, 'u' sign to app). Returns the plaintext length, or -1. The caller checks that seq is new.
static int rmOpen(const RmKeys &k, const char *m, size_t ml, char dir, uint32_t &seq, uint8_t *out, size_t cap) {
  size_t rc = ml * 3 / 4 + 4; uint8_t *raw = (uint8_t *)malloc(rc); if (!raw) return -1;
  int rl = rmB64Dec(m, ml, raw, rc);
  int res = -1;
  if (rl >= 4 + 12 + 16 && (size_t)(rl - 32) <= cap) {
    seq = ((uint32_t)raw[0] << 24) | ((uint32_t)raw[1] << 16) | ((uint32_t)raw[2] << 8) | raw[3];
    uint8_t aad[37], tag[16]; rmAad(k, dir, seq, aad); memcpy(tag, raw + rl - 16, 16);
    if (rmGcm(false, k.enc, raw + 4, aad, 37, raw + 16, rl - 32, out, tag)) res = rl - 32;
  }
  free(raw); return res;
}
// Seals plaintext p (length n) as direction dir with sequence number seq into out (needs (n + 32) * 4 / 3 + 4 bytes). Returns the length of m, or 0.
static size_t rmSeal(const RmKeys &k, char dir, uint32_t seq, const uint8_t *p, size_t n, char *out) {
  uint8_t *raw = (uint8_t *)malloc(n + 32); if (!raw) return 0;
  raw[0] = seq >> 24; raw[1] = seq >> 16; raw[2] = seq >> 8; raw[3] = seq;
  rmRandom(raw + 4, 12);
  uint8_t aad[37]; rmAad(k, dir, seq, aad);
  size_t r = 0;
  if (rmGcm(true, k.enc, raw + 4, aad, 37, p, n, raw + 16, raw + 16 + n)) r = rmB64Enc(raw, n + 32, out);
  free(raw); return r;
}
// ==== end of remote crypto ====
#define RM_URL "https://signhq.app"
static RmKeys rm = {false, "", "", {0}};
static int rmLastCode = 0; static unsigned long rmLastOkAt = 0;
static uint32_t rmLastDown = 0, rmLastUp = 0;                  // newest message numbers accepted from the app / sent to it (saved, so a replay is refused after a restart)
static long rmSince = 0;                                       // newest command version seen on the server
static unsigned long rmNextAt = 0, rmSnapAt = 0, rmFastUntil = 0;
static int rmBackoff = 0;
static bool rmRestart = false;

static void rmLoad() {
  Preferences p; p.begin("rmt", true);
  uint8_t sec[32]; bool have = p.getBytes("sec", sec, 32) == 32;
  rmLastDown = p.getUInt("ld", 0); rmLastUp = p.getUInt("lu", 0);
  p.end();
  if (have && rmDerive(rm, sec)) { rmNextAt = millis() + 8000UL; remoteSnapDue = true; }
  memset(sec, 0, sizeof sec);
}
static bool rmPair(const uint8_t sec[32]) {
  RmKeys k; if (!rmDerive(k, sec)) return false;
  Preferences p; p.begin("rmt", false);
  p.putBytes("sec", sec, 32); p.putUInt("ld", 0); p.putUInt("lu", 0);
  p.end();
  rm = k; rmLastDown = 0; rmLastUp = 0; rmSince = 0; rmBackoff = 0; rmLastCode = 0;
  rmNextAt = millis() + 1500UL; rmSnapAt = 0; rmFastUntil = millis() + 600000UL; remoteSnapDue = true;   // first 10 minutes: look for the mailbox every 15 s
  return true;
}
static void rmUnpair() {
  Preferences p; p.begin("rmt", false); p.clear(); p.end();
  memset(&rm, 0, sizeof rm); rmLastCode = 0; remoteSnapDue = false;
}
static bool rmKeyOk(const JsonDocument &known, const char *k) { return strcmp(k, "version") != 0 && !known[k].isNull(); }   // only settings the sign itself exports (never ssid, pass, osId, osSec, aero, stk)
static int rmApplySettings(JsonObjectConst set) {
  JsonDocument known; { String e = exportSettings(false); if (deserializeJson(known, e)) return 0; }
  JsonDocument f; int n = 0;
  for (JsonPairConst kv : set) {
    const char *k = kv.key().c_str();
    if (!rmKeyOk(known, k)) continue;
    JsonVariantConst v = kv.value();
    if (v.is<JsonObjectConst>() || v.is<JsonArrayConst>() || v.isNull()) continue;
    f[k] = v; n++;
  }
  if (!n) return 0;
  String body; serializeJson(f, body);
  bool wifi = false; int got = importSettings(body, &wifi);
  if (got > 0) { saveCfg(); parseAlias(cfg.alias); applyBrightness(); osToken = ""; osNextPoll = 0; planeKey[0] = 0; idleKey[0] = 0; }
  dbg("remote: %d settings applied\n", got);
  return got;
}
static void rmHandle(const char *m) {
  size_t ml = strlen(m); if (ml < 44 || ml > 4096) return;
  uint8_t *pt = (uint8_t *)malloc(3100); if (!pt) return;
  uint32_t seq = 0; int n = rmOpen(rm, m, ml, 'd', seq, pt, 3099);
  if (n < 0 || seq <= rmLastDown) { free(pt); dbg("remote: message refused (%s)\n", n < 0 ? "does not decrypt" : "not new"); return; }
  pt[n] = 0;
  JsonDocument d;
  if (deserializeJson(d, (const char *)pt)) { free(pt); dbg("remote: message refused (not JSON)\n"); return; }
  free(pt);
  rmLastDown = seq; { Preferences p; p.begin("rmt", false); p.putUInt("ld", seq); p.end(); }
  if (d["set"].is<JsonObject>()) rmApplySettings(d["set"].as<JsonObjectConst>());
  const char *msg = d["msg"] | "";
  if (*msg) {
    int sec = d["sec"] | 15; if (sec < 1) sec = 1; if (sec > 120) sec = 120;
    strlcpy(remoteMsg, msg, sizeof remoteMsg); remoteMsgUntil = (millis() + sec * 1000UL) | 1; remoteMsgDrawn = false;
  }
  if (d["snap"] | false) { remoteSnapDue = true; rmSnapAt = 0; }
  if (d["restart"] | false) rmRestart = true;
}
static int rmHttp(bool post, const String &url, const String &body, String &resp, int &nextSec) {
  WiFiClientSecure c; c.setInsecure(); c.setHandshakeTimeout(8);                         // the message itself is encrypted and signed; same TLS setting as the other services
  HTTPClient http; http.setConnectTimeout(5000); http.setTimeout(8000); http.useHTTP10(true); http.setReuse(false);   // HTTP/1.0: no chunked or kept-alive answer to wait on
  if (!http.begin(c, url)) return -1;
  http.addHeader("Authorization", String("Bearer ") + rm.auth);
  const char *hk[] = {"X-Next"}; http.collectHeaders(hk, 1);
  if (post) http.addHeader("Content-Type", "application/json");
  int code = post ? hPOST(http, body) : hGET(http);
  if (code > 0) { if (code == 200) resp = hStr(http); nextSec = http.header("X-Next").toInt(); }   // no body to read on a 204
  http.end();
  return code;
}
static int rmPoll() {
  String resp; int nx = 0;
  int code = rmHttp(false, String(RM_URL "/api/box/down?id=") + rm.id + "&since=" + rmSince, "", resp, nx);
  rmLastCode = code;
  if (code == 200 || code == 204) {
    rmBackoff = 0; rmLastOkAt = millis();
    if (code == 200) {
      JsonDocument d;
      if (!deserializeJson(d, resp)) {
        long v = d["v"] | 0; if (v > rmSince) rmSince = v;
        if (!nx) nx = d["next"] | 0;
        const char *m = d["m"] | ""; if (*m) rmHandle(m);
      }
    }
    if (nx <= 0) nx = 60;
  } else if (code == 404 || code == 401 || code == 402 || code == 403) {   // no mailbox yet, wrong key, or subscription lapsed: the server sets a slow pace
    rmBackoff = 0; if (nx <= 0) nx = 300;
    if (code == 404 && (long)(millis() - rmFastUntil) < 0) nx = 15;       // just paired: the app is about to create the mailbox
  } else {                                                      // network error or 5xx: 60 s, doubling up to 300 s
    rmBackoff = rmBackoff ? (rmBackoff * 2 > 300 ? 300 : rmBackoff * 2) : 60; nx = rmBackoff;
  }
  if (nx < 5) nx = 5; if (nx > 600) nx = 600;
  long jit = (long)nx * 100L; rmNextAt = millis() + nx * 1000UL + (unsigned long)((long)(esp_random() % (2 * jit + 1)) - jit);
  return code;
}
static bool rmSnapshot() {
  time_t now = time(nullptr);
  JsonDocument ex; if (deserializeJson(ex, exportSettings(false))) return false;
  ex.remove("version");
  JsonDocument d;
  d["fw"] = FW_VERSION; d["t"] = (uint32_t)now; d["rssi"] = WiFi.RSSI(); d["up"] = (uint32_t)(millis() / 1000UL);
  static const char *const big[] = {"alias", "trkl", "fence", "spt", "sts", "avi", "finc", "fexc", "ntp1", "ntp2"};
  JsonArray part = d["partial"].to<JsonArray>();
  for (size_t i = 0; i < sizeof big / sizeof big[0] && measureJson(ex) > 5700; i++) if (!ex[big[i]].isNull()) { ex.remove(big[i]); part.add(big[i]); }   // keep the whole message under the relay's 8192-character limit
  if (part.size() == 0) d.remove("partial");
  d["set"] = ex;
  String pt; serializeJson(d, pt);
  uint32_t seq = (uint32_t)now; if (seq <= rmLastUp) seq = rmLastUp + 1;
  char *m = (char *)malloc((pt.length() + 32) * 4 / 3 + 8); if (!m) return false;
  size_t ml = rmSeal(rm, 'u', seq, (const uint8_t *)pt.c_str(), pt.length(), m);
  bool ok = false;
  if (ml && ml <= 8192) {
    String body = String("{\"id\":\"") + rm.id + "\",\"m\":\"" + m + "\"}", resp; int nx = 0;
    int code = rmHttp(true, String(RM_URL "/api/box/up"), body, resp, nx);
    rmLastCode = code;
    if (code == 200) { ok = true; rmLastUp = seq; Preferences p; p.begin("rmt", false); p.putUInt("lu", seq); p.end(); remoteSnapDue = false; }
    dbg("remote: settings snapshot sent (%d, %u characters)\n", code, (unsigned)ml);
  }
  free(m); rmSnapAt = millis() | 1;
  return ok;
}
void remoteTick() {
  if (!rm.ok) return;
  if (WiFi.status() != WL_CONNECTED || time(nullptr) < 1700000000) return;
  unsigned long now = millis();
  if ((long)(now - rmNextAt) < 0) return;
  if (ESP.getMaxAllocHeap() < 45000) { rmNextAt = now + 30000UL; return; }      // not enough memory for a secure connection right now
  int code = rmPoll();
  if (rmRestart) { delay(500); ESP.restart(); }
  if (remoteSnapDue && (code == 200 || code == 204) && (rmSnapAt == 0 || millis() - rmSnapAt > 60000UL)) rmSnapshot();
}
void setupRemoteWeb() {
  server.on("/remote/pair", HTTP_POST, []() {                   // the app sends {"secret":"<64 hex characters>"} over the home network
    if (!checkAuth()) return server.requestAuthentication();
    JsonDocument d;
    if (deserializeJson(d, server.arg("plain"))) { server.send(400, "text/plain", "Send JSON like {\"secret\":\"64 hex characters\"}."); return; }
    const char *hx = d["secret"] | ""; uint8_t sec[32]; bool ok = strlen(hx) == 64;
    for (int i = 0; ok && i < 32; i++) { int a = hx[2 * i], b = hx[2 * i + 1]; auto v = [](int c) { return c >= '0' && c <= '9' ? c - '0' : (c >= 'a' && c <= 'f' ? c - 'a' + 10 : (c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1)); }; int x = v(a), y = v(b); if (x < 0 || y < 0) ok = false; else sec[i] = (uint8_t)(x * 16 + y); }
    if (!ok || !rmPair(sec)) { server.send(400, "text/plain", "The secret must be 64 hex characters."); return; }
    dbg("remote: paired with the SignHQ app\n");
    server.send(200, "application/json", String("{\"id\":\"") + rm.id + "\"}");
  });
  server.on("/remote/unpair", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    rmUnpair(); dbg("remote: turned off\n");
    server.send(200, "application/json", "{\"paired\":false}");
  });
  server.on("/remote/status", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String s = String("{\"paired\":") + (rm.ok ? "true" : "false");
    if (rm.ok) s += String(",\"id\":\"") + rm.id + "\",\"lastCode\":" + rmLastCode + ",\"lastOkSecondsAgo\":" + (rmLastOkAt ? (long)((millis() - rmLastOkAt) / 1000UL) : -1L) + ",\"pendingSnapshot\":" + (remoteSnapDue ? "true" : "false");
    server.send(200, "application/json", s + "}");
  });
}
void setupWeb() {
  setupRemoteWeb();
  server.on("/settings/export", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String fn = "flyoverwall-settings";
    struct tm t; if (getLocalTime(&t, 0)) { char b[16]; strftime(b, sizeof b, "-%Y-%m-%d", &t); fn += b; }
    server.sendHeader("Content-Disposition", "attachment; filename=" + fn + ".json");
    server.send(200, "application/json", exportSettings(server.hasArg("secrets")));
  });
  server.on("/settings/import", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    bool wifi = false;
    int n = importSettings(server.arg("plain"), &wifi);
    if (n < 0) { server.send(400, "text/plain", "That is not a settings file."); return; }
    saveCfg(); parseAlias(cfg.alias); applyBrightness();
    osToken = ""; osNextPoll = 0; planeKey[0] = 0; idleKey[0] = 0;
    dbg("Settings restored from file (%d values)\n", n);
    if (wifi) { server.send(200, "text/plain", "Restored " + String(n) + " values. Rebooting to join the Wi-Fi..."); delay(800); ESP.restart(); return; }
    server.send(200, "text/plain", "Restored " + String(n) + " values.");
  });
  server.on("/track", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>body{font-family:sans-serif;max-width:640px;margin:1em auto;padding:0 1em}label{display:block;margin:.5em 0}input,select{padding:.4em;font-size:1em}table{border-collapse:collapse;width:100%;font-size:.9em}td,th{border:1px solid #ccc;padding:3px 6px}button{padding:.6em 1.2em;font-size:1em}</style></head><body><h2>Track flights</h2>");
    if (server.hasArg("saved")) h += F("<p style='color:#070'>Saved.</p>");
    if (server.hasArg("err")) h += "<p style='color:#b00'>" + esc(server.arg("err")) + "</p>";
    h += usageHtml();
    h += F("<p>Add flights you want the display to follow. When a flight is inside the time window below, the display switches to your tracked flights and cycles through them with a counter (1/3, 2/3...). Nearby planes come back when none are inside their window. A tracked flight stays on for an hour after it lands.</p>"
           "<form method='POST' action='/track/opt'><label>Start showing a flight<select name='win'>");
    const int W[] = {168, 96, 72, 48, 24, 12, 0};
    for (int i = 0; i < 7; i++) h += String("<option value='") + W[i] + "'" + (cfg.trkWinH == W[i] ? " selected" : "") + ">" + (W[i] ? String(W[i]) + " hours before departure" : String("Same day")) + "</option>";
    h += F("</select></label><label>Live position refresh while airborne<select name='live'>");
    const int V[] = {2, 5, 10, 15, 30};
    for (int i = 0; i < 5; i++) h += String("<option value='") + V[i] + "'" + (cfg.trkLiveMin == V[i] ? " selected" : "") + ">every " + V[i] + " minutes</option>";
    h += F("</select></label><p><small>Each status or position refresh is one FlightAware lookup. If the plane is also in your area scan, its position is free. FlightAware only knows flights about 2 days ahead, so a longer window shows your own entries until then. Times are in the board's time zone.</small></p><p><button type='submit'>Save options</button></p></form>"
           "<form method='POST' action='/track/add'><h3>Add a flight</h3>"
           "<label>Flight number<input name='ident' placeholder='DL2170' maxlength='8' required></label>"
           "<label>Date of departure<input type='date' name='date' required></label>"
           "<label>Departure time (optional, 24 h, board's time zone)<input type='time' name='time'></label>"
           "<label>From (airport code, optional)<input name='from' placeholder='MCI' maxlength='4'></label>"
           "<label>To (airport code, optional)<input name='to' placeholder='ATL' maxlength='4'></label>"
           "<p><button type='submit'>Add flight</button></p></form><h3>Tracked flights</h3>");
    static const char *const SN[] = {"waiting", "scheduled", "in the air", "landed", "canceled"};
    time_t now = time(nullptr);
    bool any = false;
    h += F("<table><tr><th>Flight</th><th>Date</th><th>Route</th><th>Status</th><th></th></tr>");
    for (int i = 0; i < TRK_MAX; i++) {
      if (!trk[i].used) continue; any = true;
      Track &t = trk[i];
      bool on = now > 1700000000 && trkActive(t, now);
      h += "<tr><td>" + esc(t.ident) + "</td><td>" + esc(t.date) + (t.hhmm[0] ? String(" ") + t.hhmm : String("")) + "</td><td>" +
           esc(String(t.inf.orig[0] ? t.inf.orig : "?") + " &gt; " + (t.inf.dest[0] ? t.inf.dest : "?")) + "</td><td>" + SN[t.state] + (on ? " (on display)" : " (not yet)") +
           "</td><td><form method='POST' action='/track/del'><input type='hidden' name='n' value='" + String(t.src) + "'><button type='submit' style='padding:.2em .6em'>Delete</button></form></td></tr>";
    }
    if (!any) h += F("<tr><td colspan='5'>No flights yet.</td></tr>");
    h += F("</table><p><a href='/settings'>Settings</a> &middot; <a href='/log'>Log</a></p>" FW_FOOT "</body></html>");
    sendNavPage(h.c_str());
  });
  server.on("/track/opt", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    int w = server.arg("win").toInt(), v = server.arg("live").toInt();
    if (w == 0 || w == 12 || w == 24 || w == 48 || w == 72 || w == 96 || w == 168) cfg.trkWinH = w;
    if (v >= 2 && v <= 30) cfg.trkLiveMin = v;
    saveCfg(); planeKey[0] = 0;
    server.sendHeader("Location", "/track?saved=1"); server.send(303);
  });
  server.on("/track/add", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String id = server.arg("ident"), dt = server.arg("date"), tm = server.arg("time"), fr = server.arg("from"), to = server.arg("to");
    id.trim(); id.toUpperCase(); id.replace(" ", "");
    fr.trim(); fr.toUpperCase(); to.trim(); to.toUpperCase();
    if (fr.length() == 4 && fr[0] == 'K') fr.remove(0, 1);
    if (to.length() == 4 && to[0] == 'K') to.remove(0, 1);
    bool ok = id.length() >= 3 && id.length() <= 8 && dt.length() == 10 && dt[4] == '-' && dt[7] == '-' && (tm.length() == 0 || (tm.length() == 5 && tm[2] == ':')) &&
              (fr.length() == 0 || fr.length() == 3) && (to.length() == 0 || to.length() == 3);
    for (unsigned i = 0; ok && i < id.length(); i++) if (!isalnum((unsigned char)id[i])) ok = false;
    int cnt = 0; for (int i = 0; i < TRK_MAX; i++) if (trk[i].used) cnt++;
    if (!ok || cnt >= TRK_MAX) { server.sendHeader("Location", String("/track?err=") + (ok ? "You can track up to 12 flights." : "Check the flight number, date, and airport codes (3 letters).")); server.send(303); return; }
    if (cfg.trkList.length() > 0) cfg.trkList += ";";
    cfg.trkList += id + "|" + dt + "|" + tm + "|" + fr + "|" + to;
    saveCfg();
    dbg("Tracking %s on %s\n", id.c_str(), dt.c_str());
    server.sendHeader("Location", "/track?saved=1"); server.send(303);
  });
  server.on("/track/del", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    int n = server.arg("n").toInt(), ln = 0, i = 0, L = cfg.trkList.length();
    String out = "";
    while (i < L) {
      int e = cfg.trkList.indexOf(';', i); if (e < 0) e = L;
      if (ln != n) { if (out.length()) out += ";"; out += cfg.trkList.substring(i, e); }
      i = e + 1; ln++;
    }
    cfg.trkList = out; saveCfg(); planeKey[0] = 0;
    server.sendHeader("Location", "/track?saved=1"); server.send(303);
  });
  server.on("/logos/format", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    LittleFS.end(); bool ok = LittleFS.format() && LittleFS.begin(false);
    logoReady = ok; if (ok) { Preferences q; q.begin("fw", false); q.putBool("fsok", true); q.end(); }
    dbg("Logo storage format: %s\n", ok ? "ok" : "FAILED");
    server.sendHeader("Location", "/logos"); server.send(303);
  });
  server.on("/password", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>body{font-family:sans-serif;max-width:560px;margin:1em auto;padding:0 1em}input{padding:.4em;font-size:1em;width:100%}button{padding:.6em 1.2em;font-size:1em;margin-top:.6em}</style></head><body><h2>Password and reset</h2>");
    if (server.hasArg("err")) h += "<p style='color:#b00'>" + esc(server.arg("err")) + "</p>";
    if (server.hasArg("ok")) h += F("<p style='color:#070'>Password changed. Sign in again with the new one.</p>");
    h += F("<form method='POST' action='/password'><h3>Change password</h3><p>Used for these pages, Arduino IDE uploads and the FlyoverWall setup Wi-Fi. At least 8 characters.</p>"
           "<label>New password<input type='password' name='np' autocomplete='new-password'></label>"
           "<label>Again<input type='password' name='np2' autocomplete='new-password'></label><button type='submit'>Change password</button></form>"
           "<h3>If you forget it</h3><p>Switch the board off and on <b>5 times in a row</b>, each time letting it run for about 3 seconds (but under 10 seconds). On the fifth start the password goes back to <b>password</b>. Your other settings stay.</p>"
           "<h3>Factory reset</h3><p>Erases every setting, including Wi-Fi, keys, filters and tracked flights. Saved logos stay. The board restarts and offers its setup Wi-Fi <b>FlyoverWall-Setup</b> (password: <b>password</b>), then open <b>http://192.168.4.1/settings</b>.</p>"
           "<form method='POST' action='/reset' onsubmit=\"return confirm('Erase all settings?')\"><button type='submit' style='background:#b00;color:#fff'>Factory reset</button></form>"
           "<p><a href='/settings'>Settings</a></p>" FW_FOOT "</body></html>");
    sendNavPage(h.c_str());
  });
  server.on("/password", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String a = server.arg("np"), b = server.arg("np2");
    const char *err = nullptr;
    if (a != b) err = "The two passwords do not match.";
    else if (a.length() < 8 || a.length() > 40) err = "Use 8 to 40 characters.";
    else if (a == DEF_WEB_PASS) err = "Pick something other than the factory password.";
    if (err) { server.sendHeader("Location", String("/password?err=") + err); server.send(303); return; }
    cfg.webPass = a; saveCfg();
    ArduinoOTA.setPassword(cfg.webPass.c_str());
    dbg("Password changed\n");
    server.sendHeader("Location", "/password?ok=1"); server.send(303);
  });
  server.on("/restart", HTTP_POST, []() {                  // remote restart: settings are kept
    if (!checkAuth()) return server.requestAuthentication();
    dbg("Restart requested from the web page\n");
    dataSave();
    server.send(200, "text/html", "<html><head><meta http-equiv='refresh' content='25;url=/settings'></head><body style='font-family:sans-serif;max-width:560px;margin:1em auto'><h3>Restarting...</h3><p>The board will be back in about 20 seconds, and this page returns to Settings by itself. <a href='/settings'>Settings</a></p>" FW_FOOT "</body></html>");
    delay(600);
    ESP.restart();
  });
  server.on("/reset", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    server.send(200, "text/html", "<html><body style='font-family:sans-serif'><h3>Erased. Restarting...</h3><p>Join the Wi-Fi <b>FlyoverWall-Setup</b> (password: password) after about a minute and open http://192.168.4.1/settings</p>" FW_FOOT "</body></html>");
    delay(600);
    Preferences q; q.begin("fw", false); q.clear(); q.end();
    Preferences dq; dq.begin("dat", false); dq.clear(); dq.end();
    Preferences mq; mq.begin("mis", false); mq.clear(); mq.end(); missN = 0;
    Preferences fq; fq.begin("fly", false); fq.clear(); fq.end();
    ESP.restart();
  });
  server.on("/sports.js", HTTP_GET, []() { server.sendHeader("Cache-Control", "max-age=3600"); server.send_P(200, "application/javascript", SP_JS); });
  server.on("/spshow", HTTP_GET, []() {                    // "show it now" for testing
    if (!checkAuth()) return server.requestAuthentication();
    int kk = server.arg("k").toInt(); if (kk == 3) avForce = true; else spForce = kk == 2 ? 2 : 1; spShow.kind = 0;
    server.sendHeader("Location", "/settings"); server.send(303);
  });
  server.on("/about", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>body{font-family:sans-serif;max-width:640px;margin:1em auto;padding:0 1em}li{margin:.3em 0}</style></head><body><h2>About FlyoverWall</h2><p>Version " FW_VERSION ". Home: <a href='https://flyoverwall.com'>flyoverwall.com</a>. FlyoverWall shows live aircraft near you on an LED panel. It is not affiliated with or endorsed by FlightAware, the OpenSky Network, any airline, or any other flight-display product. Airline names and logos belong to their owners; this product ships without logos, and any you load are your own responsibility.</p>"
           "<h3>What you need, and what stays off</h3><p>FlyoverWall ships with no data and no keys. Everything below is off until you accept its terms on the <a href='/terms'>Terms page</a>. Keys are stored on this board only.</p><table style='border-collapse:collapse;width:100%;font-size:.92em'><tr><th align=left>Feature</th><th align=left>Service</th><th align=left>Your own</th></tr><tr><td>Planes</td><td>OpenSky Network</td><td>free account and API client</td></tr><tr><td>Routes, airline, aircraft, tracked flights</td><td>FlightAware AeroAPI</td><td>API key (may cost money)</td></tr><tr><td>Find location by map, address or ZIP</td><td>OpenStreetMap, Zippopotam.us</td><td>nothing</td></tr><tr><td>Weather beside the clock</td><td>Open-Meteo</td><td>nothing</td></tr><tr><td>Sports scores</td><td>ESPN and MLB public feeds</td><td>nothing</td></tr><tr><td>Stock quotes</td><td>Twelve Data</td><td>free API key</td></tr><tr><td>Airport weather</td><td>NOAA Aviation Weather Center</td><td>nothing</td></tr></table><p><small>Their terms apply to your use, including any limits on commercial use.</small></p>"
           "<h3>Open-source components</h3><ul>"
           "<li>ESP32-HUB75-MatrixPanel-I2S-DMA (display driver)</li>"
           "<li>Adafruit GFX Library (BSD license), copyright Adafruit Industries</li>"
           "<li>City-name fonts converted from Liberation Sans, Mono and Serif, copyright 2010 Google Corporation and 2012 Red Hat, Inc. (SIL Open Font License 1.1)</li>"
           "<li>ArduinoJson, copyright Benoit Blanchon (MIT license)</li>"
           "<li>Arduino core for ESP32 and ESP-IDF (Espressif; includes LGPL 2.1 and Apache 2.0 components)</li>"
           "<li>Leaflet 1.9.4 (BSD 2-Clause), copyright Volodymyr Agafonkin and contributors, loaded in your browser on the location page</li></ul>"
           "<h3>Data and credits</h3><ul>"
           "<li>Map data &copy; <a href='https://www.openstreetmap.org/copyright'>OpenStreetMap contributors</a> (ODbL), map tiles and address search (Nominatim) under the OpenStreetMap usage policies</li>"
           "<li>ZIP lookup: Zippopotam.us</li>"
           "<li>Weather (optional, clock screensaver): <a href='https://open-meteo.com/'>Weather data by Open-Meteo.com</a>, licensed CC BY 4.0, free for non-commercial use</li>"
           "<li>Sports (optional): scores from the public ESPN and MLB Stats feeds, which are unofficial and for personal, non-commercial use. Team names and marks belong to their owners; this product is not affiliated with or endorsed by any league or team. Stock quotes (optional): data from <a href='https://twelvedata.com/'>Twelve Data</a>, with the owner's own key</li>"
           "<li>Aviation weather (optional): METAR, TAF and airport data from NOAA's <a href='https://aviationweather.gov/'>Aviation Weather Center</a> (US government data). For interest only, not for flight planning</li>"
           "<li>Aircraft positions: The OpenSky Network</li>"
           "<li>Flight status and routes: FlightAware AeroAPI</li></ul>"
           "<h3>Original work</h3><p>The firmware, setup pages, screens, clock font and layouts are original work, &copy; 2026 Shane Curd, free software under the GNU General Public License version 3 or later, with no warranty. Home: flyoverwall.com. Source code: github.com/ShaneOPX/flyover-wall. The FlyoverWall name and logo are not covered by that license.</p><h3>Trademarks and affiliation</h3><p>Airline names, team names, league names, ticker symbols and logos belong to their owners and appear only to identify them. No airline logos come with this product; you add your own. Not for flight planning or any safety use.</p><h3>License texts</h3><p>Full license texts are in the LICENSES file that came with this product.</p>"
           "<p><a href='/settings'>Settings</a></p>" FW_FOOT "</body></html>");
    sendNavPage(h.c_str());
  });
  server.on("/terms", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>body{font-family:sans-serif;max-width:640px;margin:1em auto;padding:0 1em}.b{border:1px solid #ccc;border-radius:6px;padding:.6em 1em;margin:.8em 0}button{padding:.6em 1.2em;font-size:1em}summary{cursor:pointer;color:#06c;margin:.3em 0}h3{margin:1.2em 0 .2em}</style></head><body><h2>Online services and their terms</h2>"
           "<p>FlyoverWall includes no data service of its own. It connects to the services below with <b>your own</b> account or your own browser, and their terms are between you and them. <b>Tick only the services you will use.</b> Each one stays off until you tick it and press Save, and you can read what you are agreeing to first.</p>"
           "<form method='POST' action='/terms'>");
    { String on; const char *nm[] = {"OpenSky", "FlightAware", "Maps and ZIP", "Open-Meteo weather", "Sports", "Stocks", "Airport weather", "Free routes (adsbdb)", "Bitcoin pool"}; for (int i = 0; i < 9; i++) if (cfg.terms & (1 << i)) { if (on.length()) on += ", "; on += nm[i]; } h += String("<p style='background:#eef6ee;padding:.5em;border-radius:6px'><b>Accepted now:</b> ") + (on.length() ? on : String("nothing yet")) + "</p>"; }
    h += F("<h3>For planes</h3><p><small>Needed for Planes overhead, and for the information board when planes interrupt it. An information board only needs none of these.</small></p>");
    h += String("<div class='b'><label><input type='checkbox' name='os' value='1'") + ((cfg.terms & 1) ? " checked" : "") + "> <b>OpenSky Network</b> (aircraft positions)</label><p style='margin:.2em 0'><small>Needed for: planes. You need: your own free OpenSky account and API client.</small></p><details><summary>What you are agreeing to</summary><p>I have my own OpenSky account and API client, I have read the <a href='https://opensky-network.org/about/terms-of-use' target='_blank'>OpenSky terms of use</a>, and I will use it only as they allow (their free access is intended for non-commercial use).</p></details></div>";
    h += String("<div class='b'><label><input type='checkbox' name='fa' value='1'") + ((cfg.terms & 2) ? " checked" : "") + "> <b>FlightAware AeroAPI</b> (routes, aircraft, tracked flights)</label><p style='margin:.2em 0'><small>Optional. You need: your own FlightAware AeroAPI key (may cost money).</small></p><details><summary>What you are agreeing to</summary><p>I have my own FlightAware AeroAPI key, I have read the <a href='https://www.flightaware.com/about/termsofuse' target='_blank'>FlightAware terms</a>, I will use it only as my plan allows, and I understand lookups may cost me money.</p></details></div>";
    h += String("<div class='b'><label><input type='checkbox' name='ab' value='1'") + ((cfg.terms & 128) ? " checked" : "") + "> <b>adsbdb.com free routes</b> (optional: routes without a FlightAware key, or after its daily lookups run out)</label><p style='margin:.2em 0'><small>Optional. No key needed. Routes come from a callsign table, so they can be wrong.</small></p><details><summary>What you are agreeing to</summary><p>I understand this is a free public service from <a href='https://www.adsbdb.com' target='_blank'>adsbdb.com</a> (api.adsbdb.com, by mrjackwills) and that it can change or stop at any time. Its flight route data is credited to David Taylor and Jim Mason, and the service states that route data may not be copied, published or incorporated into other databases without David J Taylor's explicit permission. I will use it only for my own display at home, not commercially, and I will not copy or republish what it returns. The board asks about one callsign at a time over a secure connection, keeps the answers only in memory (the last 100 flights), and uses it when FlightAware is off or has used its daily lookups, and for a flight FlightAware found no route for.</p></details></div>";
#ifdef FW_MINER
    h += String("<div class='b'><label><input type='checkbox' name='mpl' value='1'") + ((cfg.terms & 256) ? " checked" : "") + "> <b>Bitcoin mining pool</b> (optional: the Bitcoin miner, ESP32-S3 sign only)</label><p style='margin:.2em 0'><small>Optional. No key needed. You type your own public Bitcoin address under Settings, tab 4.</small></p><details><summary>What you are agreeing to</summary><p>I understand that turning on the miner connects this sign to the Bitcoin mining pool I type under Settings (the default is the public solo pool public-pool.io) over a plain (not encrypted) connection, and that the pool sees my Bitcoin address, any worker name I add, and this sign's public IP address. I understand the sign adds only a tiny share of the network's work, so the chance of finding a block is essentially zero, that mining uses a little power and makes the chip warmer, and that it earns nothing unless a pool pays out. I will read the pool's own terms. The mining code follows <a href='https://github.com/BitMaker-hub/NerdMiner_v2' target='_blank'>NerdMiner v2</a> (GPL-3.0).</p></details></div>";
#endif
    h += String("<div class='b'><label><input type='checkbox' name='mp' value='1'") + ((cfg.terms & 4) ? " checked" : "") + "> <b>Map, address and ZIP lookup</b> (location page, runs in your browser)</label><p style='margin:.2em 0'><small>Optional. Used only to find your location. No key needed.</small></p><details><summary>What you are agreeing to</summary><p>I have read the <a href='https://operations.osmfoundation.org/policies/tiles/' target='_blank'>OpenStreetMap tile policy</a> and the <a href='https://operations.osmfoundation.org/policies/nominatim/' target='_blank'>Nominatim policy</a>, I will use the map lightly for setting up my own display, and I understand ZIP lookup uses <a href='https://zippopotam.us' target='_blank'>Zippopotam.us</a>.</p></details></div>";
    h += F("<h3>For the optional screens</h3><p><small>Sports, stocks and airport weather run on the screens you set up under Settings, tab 4. Weather runs on the clock screensaver.</small></p>");
    h += String("<div class='b'><label><input type='checkbox' name='wx' value='1'") + ((cfg.terms & 8) ? " checked" : "") + "> <b>Open-Meteo weather</b> (optional: today's weather on the clock screensaver)</label><p style='margin:.2em 0'><small>Optional. No key needed.</small></p><details><summary>What you are agreeing to</summary><p>I have read the <a href='https://open-meteo.com/en/terms' target='_blank'>Open-Meteo terms</a>. I will use it only as their free tier allows, which is for non-commercial personal use such as my own display at home. I understand the board sends my home coordinates to open-meteo.com about once an hour, over a plain (not encrypted) connection, and that weather data is by <a href='https://open-meteo.com' target='_blank'>Open-Meteo.com</a> under CC BY 4.0.</p></details></div>";
    h += String("<div class='b'><label><input type='checkbox' name='sp' value='1'") + ((cfg.terms & 16) ? " checked" : "") + "> <b>ESPN and MLB score feeds</b> (optional: sports screens)</label><p style='margin:.2em 0'><small>Optional. No key needed. You pick your teams under Settings, tab 4.</small></p><details><summary>What you are agreeing to</summary><p>I understand these are unofficial public feeds from ESPN (site.api.espn.com) and MLB (statsapi.mlb.com), not products made for this sign, and that they can change or stop at any time. I have read the <a href='https://disneytermsofuse.com/' target='_blank'>ESPN and Disney terms of use</a> and the <a href='http://gdx.mlb.com/components/copyright.txt' target='_blank'>MLB notice</a>, which allow personal, non-commercial use only. I will use them only that way, for my own display, and I understand the board asks them over a plain (not encrypted) connection about the teams I picked.</p></details></div>";
    h += String("<div class='b'><label><input type='checkbox' name='st' value='1'") + ((cfg.terms & 32) ? " checked" : "") + "> <b>Twelve Data stock quotes</b> (optional: stock screens)</label><p style='margin:.2em 0'><small>Optional. You need: your own free Twelve Data key.</small></p><details><summary>What you are agreeing to</summary><p>I have my own Twelve Data API key and have read the <a href='https://twelvedata.com/terms' target='_blank'>Twelve Data terms</a>. I will use the free plan only as it allows (individuals, not for commercial use). I understand my key is sent in the request, over a secure connection when the board has memory for one and otherwise over a plain connection, and that quotes may be delayed or limited by my plan.</p></details></div>";
    h += String("<div class='b'><label><input type='checkbox' name='av' value='1'") + ((cfg.terms & 64) ? " checked" : "") + "> <b>NOAA Aviation Weather Center</b> (optional: aviation weather screens)</label><p style='margin:.2em 0'><small>Optional. No key needed. For interest only, never for flight planning.</small></p><details><summary>What you are agreeing to</summary><p>I understand this is a free public data service of the US National Weather Service (aviationweather.gov), that it can change or be unavailable, and that the data is shown for interest only. It is not for flight planning, navigation or any safety-critical decision; for those I will use official sources. I will keep to the <a href='https://aviationweather.gov/data/api/' target='_blank'>Data API usage guidance</a>. The board asks for the airports I typed over a plain connection, or a secure one if the service requires it.</p></details></div>";
    if (cfg.termsAt > 1700000000) { char b[40]; struct tm tl; time_t e = cfg.termsAt; localtime_r(&e, &tl); strftime(b, sizeof b, "%b %d %Y %I:%M %p", &tl); h += String("<p><small>Last saved ") + b + ". Unticking a box switches that service off.</small></p>"; }
    h += F("<p><button type='submit'>Save my choices</button></p></form><p><a href='/settings'>Settings</a> &middot; <a href='/about'>About, credits and licenses</a> &middot; <a href='/setup?s=5'>Setup wizard</a></p>" FW_FOOT "</body></html>");
    sendNavPage(h.c_str());
  });
  server.on("/terms", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    int t = (server.hasArg("os") ? 1 : 0) | (server.hasArg("fa") ? 2 : 0) | (server.hasArg("mp") ? 4 : 0) | (server.hasArg("wx") ? 8 : 0) | (server.hasArg("sp") ? 16 : 0) | (server.hasArg("st") ? 32 : 0) | (server.hasArg("av") ? 64 : 0) | (server.hasArg("ab") ? 128 : 0)
#ifdef FW_MINER
      | (server.hasArg("mpl") ? 256 : 0)
#endif
      ;
    if (t != cfg.terms) { cfg.terms = t; time_t n = time(nullptr); cfg.termsAt = n > 1700000000 ? (long)n : 0; saveCfg(); osToken = ""; osNextPoll = 0; planeKey[0] = 0; idleKey[0] = 0; wxNext = 0; wxOk = false; spResetSched(); avReset(); dbg("Terms accepted: OpenSky %d, FlightAware %d, maps %d, weather %d, sports %d, stocks %d\n", t & 1, (t >> 1) & 1, (t >> 2) & 1, (t >> 3) & 1, (t >> 4) & 1, (t >> 5) & 1); }
    server.sendHeader("Location", "/terms"); server.send(303);
  });
  server.on("/setup", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    int st = server.arg("s").toInt();
    if (st < 0 || st > 10) st = 0;
    if (st == 10) { server.send(200, "text/html", obDonePage()); return; }
    if (st < 1) st = obAutoStep();
    String pg = obPage(st, server.arg("err"));
    server.send(200, "text/html", pg);
  });
  server.on("/setup/shield", HTTP_POST, []() {              // the answer to "can you read the setup screen?"
    if (!checkAuth()) return server.requestAuthentication();
    int v = server.arg("v").toInt() == 2 ? 2 : 1; bool ch = v != cfg.shield;
    flipConfirm(v);
    if (ch) {
      server.send(200, "text/html", "<html><body style='font-family:sans-serif;max-width:560px;margin:1em auto'><h3>Switching the sign to adapter V" + String(v) + ".x...</h3><p>Wait about 20 seconds, then <a href='/setup?s=1'>continue setup</a>. If the sign is readable, keep going. If not, come back to step 1 and choose the other version.</p></body></html>");
      delay(800); ESP.restart(); return;
    }
    server.sendHeader("Location", "/setup?s=1"); server.send(303);
  });
  server.on("/setup/save", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    int st = server.arg("s").toInt();
    String err = "";
    if (st == 1) {
      int ns = server.arg("shd").toInt() == 2 ? 2 : 1, np2 = panelsFromArg(server.arg("pnl").toInt()); if (server.hasArg("tlo")) cfg.tile = server.arg("tlo").toInt() == 1 ? 1 : 0;
      int nd = server.arg("cdp").toInt(); if (nd < 1 || nd > 8) nd = cfg.depth;
      bool ch = setupHw || ns != cfg.shield || np2 != cfg.panels || nd != cfg.depth; cfg.depth = nd;
      flipActive = false; cfg.shield = ns; cfg.panels = np2; cfg.hwDone = true; saveCfg();
      if (ch) { server.send(200, "text/html", "<html><body style='font-family:sans-serif;max-width:560px;margin:1em auto'><h3>Saved. Restarting the display with the new hardware settings...</h3><p>Wait about 20 seconds, then <a href='/setup?s=2'>continue setup</a>.</p></body></html>"); delay(800); ESP.restart(); return; }
    } else if (st == 2) {
      if (cfg.webPass == DEF_WEB_PASS) {
        String a = server.arg("np"), b = server.arg("np2");
        if (a != b) err = "The two passwords do not match.";
        else if (a.length() < 8 || a.length() > 40) err = "Use 8 to 40 characters.";
        else if (a == DEF_WEB_PASS) err = "Pick something other than the factory password.";
        else { cfg.webPass = a; saveCfg(); ArduinoOTA.setPassword(cfg.webPass.c_str()); }
      }
    } else if (st == 3) {
      String ns = server.arg("ssid"), np = server.arg("wp");
      if (ns.length() == 0 && WiFi.status() != WL_CONNECTED) err = "Pick your Wi-Fi name.";
      else if (ns.length() && (ns != cfg.ssid || np.length())) {
        cfg.ssid = ns; cfg.pass = np; saveCfg();
        server.send(200, "text/html", "<html><body style='font-family:sans-serif;max-width:560px;margin:1em auto'><h3>Saved. Restarting to join your Wi-Fi...</h3><p>Reconnect your phone or computer to your home Wi-Fi, wait about a minute, then open <b>http://flyoverwall.local/setup?s=3</b> (or the display's IP address).</p>" FW_FOOT "</body></html>");
        delay(800); ESP.restart(); return;
      }
    } else if (st == 4) {
      int m = server.arg("smd").toInt(); if (m < 0 || m > 3) m = 0;
      if (m != cfg.signMode) { cfg.signMode = m; saveCfg(); avReset(); spResetSched(); if (spShow.kind) spShow.kind = 0; dma->clearScreen(); lastMode = -1; idleKey[0] = 0; idlePx = -1; planeKey[0] = 0; logSig = -1; idleLast = -1; }
    } else if (st == 5) {
      String id = server.arg("osid"), sec = server.arg("ossec"), ak = server.arg("aero");
      id.trim(); sec.trim(); ak.trim();
      if (id.length()) cfg.osId = id;
      if (sec.length()) cfg.osSecret = sec;
      if (ak.length()) cfg.aeroKey = ak;
      if (signPlanes() && (!cfg.osId.length() || !cfg.osSecret.length())) err = "Enter your OpenSky client ID and secret.";
      else if (cfg.signMode == 3 && !cfg.aeroKey.length() && !ak.length()) err = "Tracked flights need your FlightAware key.";
      else if (signPlanes() && !server.hasArg("os")) err = "Tick the OpenSky terms box to continue.";
      else if (cfg.aeroKey.length() && !server.hasArg("fa")) err = "Tick the FlightAware terms box, or clear the key.";
      if (!err.length()) {
        cfg.terms = (server.hasArg("os") && cfg.osId.length() && cfg.osSecret.length() ? 1 : 0) | (server.hasArg("fa") && cfg.aeroKey.length() ? 2 : 0) | (server.hasArg("mp") ? 4 : 0) | (cfg.terms & 504);
        { time_t n = time(nullptr); cfg.termsAt = n > 1700000000 ? (long)n : 0; }
        cfg.needRoute = cfg.aeroKey.length() > 0;            // no FlightAware key: show planes without routes
        saveCfg(); osToken = ""; osNextPoll = 0; planeKey[0] = 0; idleKey[0] = 0;
      }
    } else if (st == 6) {
      String sy = server.arg("sts"), sk = server.arg("stk"), ap = server.arg("avi"); sy.trim(); sk.trim(); ap.trim();
      bool wsp = server.hasArg("sp"), wst = server.hasArg("st"), wav = server.hasArg("av");
      if (sy.length()) cfg.stSyms = sy;
      if (sk == "-") cfg.stKey = ""; else if (sk.length()) cfg.stKey = sk;
      cfg.avIds = ap;
      if (wst && !cfg.stKey.length()) err = "Stocks need your Twelve Data key. Enter it, or untick the stocks box.";
      else if (wav && !ap.length()) err = "Type at least one airport code (for example KMCI), or untick the airport weather box.";
      if (!err.length()) {
        int nt = (cfg.terms & ~(16 | 32 | 64)) | (wsp ? 16 : 0) | (wst ? 32 : 0) | (wav ? 64 : 0);
        if (nt != cfg.terms) { cfg.terms = nt; time_t n = time(nullptr); cfg.termsAt = n > 1700000000 ? (long)n : 0; }
        saveCfg(); spParseTeams(); spParseSyms(); avParseIds(); spResetSched(); avReset();
      }
    } else if (st == 7) {
      float la = server.arg("lat").toFloat(), lo = server.arg("lon").toFloat(), ra = server.arg("rad").toFloat();
      { const float K = cfg.units ? 1.60934f : 1.0f; float shown = roundf(cfg.radius * K * 10.0f) / 10.0f; ra = fabsf(ra - shown) < 0.05f ? cfg.radius : ra / K; }   // the box is in the chosen units
      String zn = server.arg("tz"), zrule = "", zname = zn; int uoff = 0;
      if (zn == "keep") { zrule = cfg.tz; zname = cfg.tzName; }
      else if (zn == "utc") { if (parseUtcOffset(server.arg("uo"), uoff)) zrule = utcRule(uoff, zname); }
      else { const char *u = usRule(zn); if (u) zrule = u; }
      if (la < -90 || la > 90 || lo < -180 || lo > 180 || (la == 0 && lo == 0)) err = "Enter a latitude and longitude.";
      else if (ra < 1 || ra > 30) err = cfg.units ? "Radius must be 2 to 48 kilometers." : "Radius must be 1 to 30 miles.";
      else if (!zrule.length()) err = zn == "utc" ? "Enter a UTC offset between -12 and +14, like -3 or +5:30." : "Pick a time zone.";
      else {
        cfg.lat = la; cfg.lon = lo; cfg.radius = ra; cfg.tz = zrule; cfg.tzName = zname;
        saveCfg(); ntpApply();
        osNextPoll = 0; planeKey[0] = 0; idleKey[0] = 0;
      }
    } else if (st == 8) {
      cfg.units = server.arg("unt").toInt() ? 1 : 0;
      int b = server.arg("bri").toInt(); if (b >= 5 && b <= 255) cfg.brightness = b;
      cfg.hidePriv = server.hasArg("hp");
      { int am = server.arg("alm").toInt(); cfg.alMode = (am >= 0 && am <= 2) ? am : 0; cfg.cntPos = server.arg("cnp").toInt() == 1 ? 1 : 0; }
      cfg.clk24 = server.arg("c24").toInt() == 1; { int df = server.arg("dfm").toInt(); cfg.dateFmt = (df >= 0 && df < 5) ? df : 0; }
      saveCfg(); applyBrightness(); idleLast = -1;
    } else {
      flipActive = false; cfg.obDone = true; saveCfg(); dbg("Setup finished\n");
      server.sendHeader("Location", "/setup?s=10"); server.send(303); return;
    }
    if (err.length()) { server.sendHeader("Location", "/setup?s=" + String(st) + "&err=" + err); server.send(303); return; }
    server.sendHeader("Location", "/setup?s=" + String(st + 1)); server.send(303);
  });
  server.on("/filters", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>body{font-family:sans-serif;max-width:640px;margin:1em auto;padding:0 1em}textarea{width:100%;height:9em;font-family:monospace;box-sizing:border-box}code{background:#eee;padding:0 3px}button{padding:.7em 1.4em;font-size:1em}</style></head><body><h2>Include and exclude lists</h2>");
    if (server.hasArg("saved")) h += "<p style='color:#070'><b>Saved:</b> " + String(incN) + " include and " + String(excN) + " exclude rules" + (ruleIgnored ? ", " + String(ruleIgnored) + " line(s) not understood and skipped" : "") + ".</p>";
    h += F("<p>One rule per line (or separated by commas). <b>Exclude always wins.</b> If the include list has anything in it, only matching flights are shown; if it is empty, everything is allowed. The hide switches on the settings page still apply too.</p>"
           "<table border=1 cellpadding=4 style='border-collapse:collapse;font-size:.9em'>"
           "<tr><th>Rule</th><th>Matches</th><th>Example</th></tr>"
           "<tr><td>2 or 3 letters</td><td>Airline: IATA code or the callsign prefix</td><td><code>DL</code> <code>UPS</code> <code>EJA</code></td></tr>"
           "<tr><td><code>air:</code></td><td>Airline (same as above, written out)</td><td><code>air:WN</code></td></tr>"
           "<tr><td><code>type:</code></td><td>Aircraft type code</td><td><code>type:B738</code> <code>type:C172</code> <code>type:B73*</code></td></tr>"
           "<tr><td><code>ap:</code></td><td>Origin or destination, 3-letter airport code</td><td><code>ap:MCI</code></td></tr>"
           "<tr><td><code>from:</code> <code>to:</code></td><td>Origin only / destination only</td><td><code>from:DEN</code> <code>to:OMA</code></td></tr>"
           "<tr><td><code>reg:</code> or <code>cs:</code></td><td>Registration or callsign (an N-number alone also works)</td><td><code>N123AB</code> <code>cs:EJA*</code></td></tr></table>"
           "<p>End any rule with <b>*</b> to match everything that starts with it (<code>type:A32*</code> = A320, A321...).</p>"
           "<p><small>Type and airport rules need the FlightAware lookup first, so a flight is held back until the board knows its type and route. That uses a few extra lookups. If FlightAware is out of calls, those flights stay hidden.</small></p>"
           "<form method='POST' action='/filters'><h3>Include (show only these)</h3><textarea name='inc'>");
    h += esc(cfg.inc);
    h += F("</textarea><h3>Exclude (never show these)</h3><textarea name='exc'>");
    h += esc(cfg.exc);
    h += F("</textarea><p><button type='submit'>Save lists</button></p></form><p><a href='/settings'>Settings</a> &middot; <a href='/airlines'>Airlines</a></p>" FW_FOOT "</body></html>");
    sendNavPage(h.c_str());
  });
  server.on("/filters", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    cfg.inc = server.arg("inc"); cfg.exc = server.arg("exc");
    if (cfg.inc.length() > 700) cfg.inc = cfg.inc.substring(0, 700);
    if (cfg.exc.length() > 700) cfg.exc = cfg.exc.substring(0, 700);
    saveCfg();
    dbg("Filter lists saved: %d include, %d exclude, %d skipped\n", incN, excN, ruleIgnored);
    planeKey[0] = 0;
    server.sendHeader("Location", "/filters?saved=1"); server.send(303);
  });
  server.on("/airlines", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>body{font-family:sans-serif;max-width:640px;margin:1em auto;padding:0 1em}textarea{width:100%;height:14em;font-family:monospace;box-sizing:border-box}table{border-collapse:collapse;font-size:.85em}td,th{border:1px solid #ccc;padding:2px 6px}button{padding:.7em 1.4em;font-size:1em}</style></head><body><h2>Airline names and associations</h2>");
    if (server.hasArg("saved")) h += F("<p style='color:#070'>Saved.</p>");
    h += F("<p>One rule per line: <b>OPERATOR,CODE,Name,LABEL</b></p><ul>"
           "<li><b>OPERATOR</b>: the 3-letter code in the flight's callsign (EDV3958 &rarr; EDV).</li>"
           "<li><b>CODE</b>: the 2-letter code shown in the flight number and used to find the logo (DL &rarr; DL2170, logo DL).</li>"
           "<li><b>Name</b>: the airline name on the top line.</li>"
           "<li><b>LABEL</b>: text in the logo box when there is no logo. Use | for a line break, up to 8 letters per line (optional).</li></ul>"
           "<p>Your rules come first, so a line here overrides the built-in list below. Example: <code>EDV,DL,Delta,DELTA</code> shows Endeavor Air flights as Delta.</p>"
           "<form method='POST' action='/airlines'><textarea name='rules'>");
    h += esc(cfg.alias);
    h += F("</textarea><p><button type='submit'>Save rules</button></p></form><h3>Built-in list (for reference)</h3><table><tr><th>Operator</th><th>Code</th><th>Name</th></tr>");
    for (size_t i = 0; i < sizeof(AIRLINES) / sizeof(AIRLINES[0]); i++)
      h += String("<tr><td>") + AIRLINES[i].icao + "</td><td>" + AIRLINES[i].iata + "</td><td>" + AIRLINES[i].name + "</td></tr>";
    h += F("</table><p><a href='/settings'>Settings</a> &middot; <a href='/logos'>Logos</a></p>" FW_FOOT "</body></html>");
    sendNavPage(h.c_str());
  });
  server.on("/airlines", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    cfg.alias = server.arg("rules");
    if (cfg.alias.length() > 3500) cfg.alias = cfg.alias.substring(0, 3500);
    saveCfg(); parseAlias(cfg.alias);
    dbg("Airline rules saved (%d rules)\n", uCount);
    planeKey[0] = 0;
    server.sendHeader("Location", "/airlines?saved=1"); server.send(303);
  });
  server.on("/logos", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    sendNavPage(LOGO_PAGE);
  });
  server.on("/logos/raw", HTTP_GET, []() {                  // the stored 48x48 file, for the preview thumbnails
    if (!checkAuth()) return server.requestAuthentication();
    String f = server.arg("f"); f.replace("/", ""); f.replace("..", "");
    File fl = logoReady ? LittleFS.open("/logos/" + f, "r") : File();
    if (!fl) { server.send(404, "text/plain", "none"); return; }
    server.setContentLength(CONTENT_LENGTH_UNKNOWN); server.send(200, "application/octet-stream", ""); logoSend(fl); server.sendContent(""); fl.close();
  });
  server.on("/logos/all", HTTP_GET, []() {                  // every stored logo in one answer: 8-byte code + 4608 bytes each (the backup format)
    if (!checkAuth()) return server.requestAuthentication();
    if (!logoReady) { server.send(404, "text/plain", "none"); return; }
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "application/octet-stream", "");
    File d = LittleFS.open("/logos");
    if (d) {
      for (File e = d.openNextFile(); e; e = d.openNextFile()) {
        if (!logoSizeOk(e.size())) continue;
        String nm = e.name(); int sl = nm.lastIndexOf('/'); if (sl >= 0) nm = nm.substring(sl + 1); nm.replace(".bin", "");
        char hd[8]; memset(hd, 0, 8); for (unsigned i = 0; i < nm.length() && i < 8; i++) hd[i] = nm[i];
        server.sendContent(hd, 8);
        logoSend(e);
        yield();
      }
    }
    server.sendContent("");
  });
  server.on("/logos/show", HTTP_GET, []() {                 // draw one logo on the panels for 12 seconds
    if (!checkAuth()) return server.requestAuthentication();
    String c = server.arg("f"); c.replace(".bin", "");
    strlcpy(previewCode, c.c_str(), sizeof previewCode);
    previewDrawn = false; previewUntil = millis() + 12000UL;
    server.send(200, "text/plain", "ok");
  });
  server.on("/logos/list", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String h;
    if (!logoReady) h = "Logo storage is not available.";
    else {
      File d = LittleFS.open("/logos"); int n = 0;
      if (d) { for (File e = d.openNextFile(); e; e = d.openNextFile()) {
        String nm = e.name(); int sl = nm.lastIndexOf('/'); if (sl >= 0) nm = nm.substring(sl + 1);
        h += "<div style='display:inline-block;margin:6px;text-align:center'><canvas data-f='" + nm + "' width=48 height=48 style='width:96px;height:96px;image-rendering:pixelated;border:1px solid #ccc'></canvas><br>" + nm + "<br><a href='#' class='sh' data-s='" + nm + "'>show on panel</a> &middot; <a href='/logos/del?f=" + nm + "'>delete</a></div>"; n++; } }
      h += String(n) + " logos &middot; free " + String((LittleFS.totalBytes() - LittleFS.usedBytes()) / 1024) + " KB of " + String(LittleFS.totalBytes() / 1024) + " KB";
    }
    server.send(200, "text/html", h);
  });
  server.on("/hwtest", HTTP_GET, []() {                     // count the lit panels, check order and orientation
    if (!checkAuth()) return server.requestAuthentication();
    String h = F("<html><head><meta name='viewport' content='width=device-width,initial-scale=1'><style>body{font-family:sans-serif;max-width:640px;margin:1em auto;padding:0 1em}label{display:block;margin:.6em 0}li{margin:.4em 0}</style></head><body>");
    h += F("<h2>Test the panels</h2><p>The board cannot sense how many panels are attached, so this test lets you check. For 45 seconds each 64-pixel panel shows a colored frame, an arrow pointing up and a big number.</p><ul>"
           "<li>Count the numbers that light up. That is how many panels the board is sending to.</li>"
           "<li>If your sign has more panels than numbers, choose 3 below and test again. If it has fewer, choose 2.</li>"
           "<li>The numbers should read 1, 2, 3 from left to right with every arrow pointing up. Backwards or upside down means the panels are chained or mounted the other way around.</li>"
           "<li>The frames should be red, green and blue. Wrong colors or scrambled dots usually mean the wrong adapter board version.</li></ul>");
    if (server.hasArg("shown")) h += F("<p style='background:#dfd;padding:.5em;border-radius:4px'><b>The test pattern is on the panels now.</b></p>");
    if (server.hasArg("bars")) h += F("<p style='background:#dfd;padding:.5em;border-radius:4px'><b>The color bars are on the panels now.</b> Left to right they are red, green, blue, yellow, cyan, magenta, white and gray, shown on the upper half and again on the lower half. If a color is missing on one half, that half has a weak or missing red, green or blue wire: a bar that should be yellow shows green when red is missing, magenta shows red when blue is missing, and white shows yellow when blue is missing.</p>");
    h += String("<form method='POST' action='/hwtest/run'><label>Number of panels in my sign<select name='pnl'>") + panelOpts(cfg.panels) + "</select></label>"
         "<label>SeenGreat adapter board version<select name='shd'><option value='1'" + (cfg.shield == 1 ? " selected" : "") + ">V1.x (rev 1.x)</option><option value='2'" + (cfg.shield == 2 ? " selected" : "") + ">V2.x (rev 2.x)</option></select></label>"
         "<button type='submit'>Save and show the test pattern</button></form>"
         "<form method='POST' action='/hwtest/bars' style='margin-top:.6em'><button type='submit'>Show color bars (checks the red, green and blue wires)</button></form>"
         + timingFormHtml() + "<form method='POST' action='/hwtest/stop' style='margin-top:.6em'><button type='submit'>Stop the test now</button></form>"
         "<p><small>If you change the panel count or board version, the display restarts first (about 20 seconds), then shows the pattern.</small></p>"
         "<p><a href='/settings'>Settings</a> &middot; <a href='/setup'>Setup wizard</a></p>" FW_FOOT "</body></html>";
    sendNavPage(h.c_str());
  });
  server.on("/hwtest/run", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    int np = panelsFromArg(server.arg("pnl").toInt()), ns = server.arg("shd").toInt() == 2 ? 2 : 1;
    if (setupHw || np != cfg.panels || ns != cfg.shield) {
      flipActive = false; cfg.panels = np; cfg.shield = ns; cfg.hwDone = true; saveCfg();
      Preferences q; q.begin("fw", false); q.putBool("hwt", true); q.end();               // show the pattern after the restart
      server.send(200, "text/html", "<html><body style='font-family:sans-serif'><h3>Saved. Restarting the display...</h3><p>The test pattern shows for 45 seconds after it starts. Reconnect in about 20 seconds: <a href='/hwtest'>test page</a></p></body></html>");
      delay(800); ESP.restart(); return;
    }
    hwTestBars = false; hwTestUntil = millis() + 45000UL; hwTestDrawn = false;
    server.sendHeader("Location", "/hwtest?shown=1"); server.send(303);
  });
  server.on("/wifi/scan", HTTP_GET, []() {                  // the Wi-Fi picker: nearby networks, strongest first, one line per name
    if (!checkAuth()) return server.requestAuthentication();
    int n = WiFi.scanNetworks();
    JsonDocument d; JsonArray a = d.to<JsonArray>(); String seen = "|";
    for (int k = 0; k < 20; k++) {                                         // up to 20 networks, strongest first
      int best = -1;
      for (int i = 0; i < n; i++) { String nm = WiFi.SSID(i); if (!nm.length() || seen.indexOf("|" + nm + "|") >= 0) continue; if (best < 0 || WiFi.RSSI(i) > WiFi.RSSI(best)) best = i; }
      if (best < 0) break;
      String nm = WiFi.SSID(best); seen += nm + "|"; int r = WiFi.RSSI(best);
      JsonObject o = a.add<JsonObject>(); o["s"] = nm; o["q"] = r > -55 ? 3 : r > -67 ? 2 : r > -78 ? 1 : 0; o["l"] = WiFi.encryptionType(best) != WIFI_AUTH_OPEN ? 1 : 0;
    }
    WiFi.scanDelete();
    String out; serializeJson(d, out); server.send(200, "application/json", out);
  });
  server.on("/hwtest/timing", HTTP_POST, []() {             // panel clock speed and phase, then restart and show the color bars
    if (!checkAuth()) return server.requestAuthentication();
    int mhz = server.arg("clk").toInt(); if (!(mhz == 8 || mhz == 10 || mhz == 16 || mhz == 20)) mhz = 10;
    { Preferences q; q.begin("fw", false); q.putInt("hclk", mhz); q.putBool("hcph", server.hasArg("cph")); q.putBool("hwb", true); q.end(); }
    server.send(200, "text/html", "<html><body style='font-family:sans-serif;max-width:560px;margin:1em auto'><h3>Saved. Restarting the display...</h3><p>The color bars show for 45 seconds after it starts. Reconnect in about 20 seconds: <a href='/hwtest'>test page</a></p></body></html>");
    delay(800); ESP.restart();
  });
  server.on("/hwtest/bars", HTTP_POST, []() {               // color bars: shows a missing or weak red, green or blue wire
    if (!checkAuth()) return server.requestAuthentication();
    hwTestBars = true; hwTestUntil = millis() + 45000UL; hwTestDrawn = false;
    server.sendHeader("Location", "/hwtest?bars=1"); server.send(303);
  });
  server.on("/hwtest/stop", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    if (hwTestUntil) hwTestUntil = millis();                // expires now; the screen cleans up on its next pass
    server.sendHeader("Location", "/hwtest"); server.send(303);
  });
  server.on("/logos/missing", HTTP_GET, []() {              // airlines shown without a logo, most-seen first
    if (!checkAuth()) return server.requestAuthentication();
    int idx[MISS_MAX], n = 0, hid = 0;
    for (int i = 0; i < missN; i++) {
      if (logoReady && LittleFS.exists(String("/logos/") + missL[i].code + ".bin")) continue;   // a logo was added some other way
      if (missL[i].ign) { hid++; continue; }
      int j = n++; while (j > 0 && missL[idx[j - 1]].cnt < missL[i].cnt) { idx[j] = idx[j - 1]; j--; } idx[j] = i;
    }
    JsonDocument d; d["hidden"] = hid; JsonArray a = d["list"].to<JsonArray>();
    for (int k = 0; k < n; k++) { const MissLogo &m = missL[idx[k]]; JsonObject o = a.add<JsonObject>(); o["c"] = m.code; o["n"] = m.name; o["k"] = m.cnt; o["t"] = m.last; }
    String out; serializeJson(d, out);
    server.sendHeader("Cache-Control", "no-store"); server.send(200, "application/json", out);
  });
  server.on("/logos/missing/act", HTTP_POST, []() {         // a=ign (ignore one), a=unign (show ignored again), a=drop (forget one)
    if (!checkAuth()) return server.requestAuthentication();
    String a = server.arg("a"), c = server.arg("c"); c.toUpperCase();
    if (a == "unign") { for (int i = 0; i < missN; i++) missL[i].ign = 0; missDirty = true; }
    else if (a == "ign") { for (int i = 0; i < missN; i++) if (c == missL[i].code) missL[i].ign = 1; missDirty = true; }
    else if (a == "drop") missDrop(c.c_str());
    if (missDirty) missSave();
    server.send(200, "text/plain", "ok");
  });
  server.on("/logos/del", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String f = server.arg("f"); f.replace("/", ""); f.replace("..", "");
    if (logoReady && f.length()) LittleFS.remove("/logos/" + f);
    planeKey[0] = 0;
    server.sendHeader("Location", "/logos"); server.send(303);
  });
  server.on("/logos/upload", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    server.send(logoReady ? 200 : 500, "text/plain", logoReady ? "ok" : "no storage");
  }, []() {
    static File lf; static bool okAuth = false; static String upCode;
    HTTPUpload &u = server.upload();
    if (u.status == UPLOAD_FILE_START) {
      okAuth = checkAuth() && logoReady;
      if (!okAuth) return;
      String nm = u.filename; int sl = nm.lastIndexOf('/'); if (sl >= 0) nm = nm.substring(sl + 1);
      String code; for (unsigned i = 0; i < nm.length() && nm[i] != '.' && code.length() < 5; i++) if (isalnum(nm[i])) code += (char)toupper(nm[i]);
      if (!code.length()) { okAuth = false; return; }
      upCode = code;
      LittleFS.mkdir("/logos");
      lf = LittleFS.open("/logos/" + code + ".bin", "w");
      dbg("logo upload %s", code.c_str());
    } else if (u.status == UPLOAD_FILE_WRITE) {
      if (okAuth && lf) lf.write(u.buf, u.currentSize);
    } else if (u.status == UPLOAD_FILE_END) {
      if (lf) lf.close();
      if (okAuth && upCode.length()) { missDrop(upCode.c_str()); if (missDirty) missSave(); }
      planeKey[0] = 0;
    }
  });
  server.on("/", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    if (!cfg.obDone && (WiFi.getMode() & WIFI_AP)) { server.sendHeader("Location", "/setup?s=0"); server.send(303); return; }   // on the setup network: go straight to setup
    sendNavPage(PAGE);
  });
  server.on("/location", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    if (!(cfg.terms & 4)) { server.sendHeader("Location", "/terms"); server.send(303); return; }
    sendNavPage(LOC_PAGE);
  });
  server.on("/location/cur", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String b = "{\"lat\":" + String(cfg.lat, 4) + ",\"lon\":" + String(cfg.lon, 4) + ",\"rad\":" + String(cfg.radius, 1) + ",\"u\":" + String(cfg.units ? 1 : 0) + ",\"fence\":\"" + (fenceN >= 3 ? cfg.fence : String("")) + "\"}";
    server.send(200, "application/json", b);
  });
  server.on("/location", HTTP_POST, []() {                  // changes only the search area, nothing else
    if (!checkAuth()) return server.requestAuthentication();
    float la = server.arg("lat").toFloat(), lo = server.arg("lon").toFloat(), ra = server.arg("rad").toFloat();
    if (server.arg("lat").length() == 0 || server.arg("lon").length() == 0 || la < -90 || la > 90 || lo < -180 || lo > 180 || (la == 0 && lo == 0)) {
      server.send(400, "text/plain", "Those coordinates are not valid."); return; }
    if (ra < 1) ra = cfg.radius; if (ra > 100) ra = 100;
    cfg.lat = la; cfg.lon = lo; cfg.radius = ra;
    if (server.hasArg("fence")) {                         // 3-20 corners, or empty to clear
      String f = server.arg("fence"), clean = ""; int cnt = 0, i = 0, n = f.length();
      while (i < n && cnt < FENCE_MAX) {
        int sc = f.indexOf(';', i); if (sc < 0) sc = n;
        int cm = f.indexOf(',', i);
        if (cm > i && cm < sc) {
          float a = f.substring(i, cm).toFloat(), b2 = f.substring(cm + 1, sc).toFloat();
          if (a >= -90 && a <= 90 && b2 >= -180 && b2 <= 180 && !(a == 0 && b2 == 0)) { char t[28]; snprintf(t, sizeof t, "%s%.4f,%.4f", cnt ? ";" : "", a, b2); clean += t; cnt++; }
        }
        i = sc + 1;
      }
      cfg.fence = cnt >= 3 ? clean : String("");
    }
    saveCfg(); planeKey[0] = 0; idleKey[0] = 0; osNextPoll = 0;
    dbg("Location saved: %.4f, %.4f, radius %.1f mi\n", cfg.lat, cfg.lon, cfg.radius);
    char b[160];
    if (fenceN >= 3) snprintf(b, sizeof b, "Saved: home pin %.4f, %.4f and a fence with %d corners. The board is re-scanning now.", cfg.lat, cfg.lon, fenceN);
    else snprintf(b, sizeof b, "Saved: %.4f, %.4f, radius %.1f mi. The board is re-scanning now.", cfg.lat, cfg.lon, cfg.radius);
    server.send(200, "text/plain", b);
  });
  server.on("/settings", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    sendSettings("");
  });
  server.on("/settings", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    saveSettingsFromForm();
  });
  server.on("/system", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String a = server.arg("m"), m = "";
    if (a == "keys") m = "Keys saved.";
    else if (a == "retest") m = "Keys saved. Signing in to OpenSky again now. The status line below and the log show the result.";
    else if (a == "removed") m = "Key removed.";
    else if (a == "data") m = "Data counters reset.";
    sendSystemPage(m);
  });
  server.on("/system/keys", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String clr = server.arg("clear"), m = "keys";
    if (clr == "os") { cfg.osId = ""; cfg.osSecret = ""; m = "removed"; }
    else if (clr == "aero") { cfg.aeroKey = ""; m = "removed"; }
    else {
      String a = server.arg("osId"), b = server.arg("osSec"), c = server.arg("aero");
      a.trim(); b.trim(); c.trim();
      if (a.length()) cfg.osId = a;
      if (b.length()) cfg.osSecret = b;
      if (c.length()) cfg.aeroKey = c;
      if (server.hasArg("retest")) m = "retest";
    }
    saveCfg();
    osToken = ""; osNextPoll = 0;                          // sign in again with the new keys
    server.sendHeader("Location", String("/system?m=") + m + "#keys");
    server.send(303);
  });
  server.on("/system/keys.json", HTTP_GET, []() {          // only used by the Show buttons on /system
    if (!checkAuth()) return server.requestAuthentication();
    JsonDocument d; d["osId"] = cfg.osId; d["osSec"] = cfg.osSecret; d["osTok"] = osToken; d["aero"] = cfg.aeroKey;
    String o; serializeJson(d, o);
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", o);
  });
  server.on("/system/data/reset", HTTP_POST, []() {
    if (!checkAuth()) return server.requestAuthentication();
    dataReset();
    server.sendHeader("Location", "/system?m=data#data");
    server.send(303);
  });
  server.on("/log", HTTP_GET, []() {
    if (!checkAuth()) return server.requestAuthentication();
    String h = F("<html><head><meta http-equiv='refresh' content='5'><meta name='viewport' content='width=device-width,initial-scale=1'></head><body style='font-family:monospace;font-size:13px'><h3>FlyoverWall log v" FW_VERSION "</h3>");
    h += usageHtml();
    if (prevTail.length()) { String pt = prevTail; pt.replace("&", "&amp;"); pt.replace("<", "&lt;"); pt.replace(">", "&gt;"); h += F("<h4>Just before the last restart (saved to flash, oldest first)</h4><pre>"); h += pt; h += F("</pre>"); }
    { String pl = logText(); pl.replace("&", "&amp;"); pl.replace("<", "&lt;"); pl.replace(">", "&gt;");
      h += F("<h4>Kept across restarts (oldest first; a power cut clears it)</h4><pre>"); h += pl; h += F("</pre><h4>Live log</h4>"); }
    h += "<pre>";
    for (int i = 0; i < logCount; i++) {
      String l = logLine(i); l.replace("&", "&amp;"); l.replace("<", "&lt;"); l.replace(">", "&gt;");
      h += l; h += "\n";
    }
    h += F("</pre><p>Newest first. <a href='/settings'>Settings</a> &middot; <a href='/log.txt'>Download log</a> &middot; <a href='/system'>System</a></p>" FW_FOOT "</body></html>");
    sendNavPage(h.c_str());
  });
  server.on("/log.txt", HTTP_GET, []() {                 // download the whole log as a text file
    if (!checkAuth()) return server.requestAuthentication();
    String t = "FlyoverWall log v" FW_VERSION "  (up " + String(millis() / 1000) + " s, newest first)\n";
    t += prevTail.length() ? "\n---- just before the last restart (saved to flash, oldest first) ----\n" + prevTail : String(); t += "\n---- kept across restarts (oldest first; a power cut clears it) ----\n"; t += logText(); t += "\n---- live log, newest first ----\n";
    for (int i = 0; i < logCount; i++) { t += logLine(i); t += "\n"; }
    server.sendHeader("Content-Disposition", "attachment; filename=flyoverwall-log.txt");
    server.send(200, "text/plain", t);
  });
  server.on("/update", HTTP_GET, []() { server.sendHeader("Location", "/system#firmware"); server.send(303); });
  server.on("/update", HTTP_POST,
    []() {
      if (!checkAuth() || uploadAuthFailed) { server.send(500, "text/plain", "Update FAILED"); return; }
      if (uploadBad) { server.send(400, "text/plain", String("Update REFUSED. ") + uploadBad + "\nNothing was changed; the sign keeps running its current firmware."); return; }
      if (Update.hasError() || !uploadStarted) {
        server.send(500, "text/plain", "Update FAILED");
        return;
      }
      server.send(200, "text/plain", "Update OK. Rebooting...");
      dataSave();
      delay(500);
      ESP.restart();
    },
    []() {
      HTTPUpload &up = server.upload();
      if (up.status == UPLOAD_FILE_START) {
        uploadAuthFailed = !checkAuth(); uploadBad = NULL; uploadStarted = false; uploadTagFound = false; uploadCarryN = 0;
        if (uploadAuthFailed) return;
      } else if (up.status == UPLOAD_FILE_WRITE) {
        if (uploadAuthFailed) return;
        if (!uploadStarted && !uploadBad) {                    // first chunk: look at the file before anything is written
          uploadBad = fwCheck(up.buf, up.currentSize);
          if (uploadBad) dbg("Web update refused: %s\n", uploadBad);
          else { drawUpdate("WEB UPDATE", -1); Update.begin(UPDATE_SIZE_UNKNOWN); uploadStarted = true; }
        }
        if (uploadStarted) {
          wdtFeed(); Update.write(up.buf, up.currentSize);
          if (!uploadTagFound) {                               // look for the FlyoverWall marker for this board in the whole file
            const size_t L = sizeof(fwIdTag) - 1, K = L - 1; uint8_t bt[2 * sizeof uploadCarry];
            size_t take = up.currentSize < K ? up.currentSize : K;
            memcpy(bt, uploadCarry, uploadCarryN); memcpy(bt + uploadCarryN, up.buf, take);
            if (memmem(bt, uploadCarryN + take, fwIdTag, L) || memmem(up.buf, up.currentSize, fwIdTag, L)) uploadTagFound = true;
            else if (up.currentSize >= K) { memcpy(uploadCarry, up.buf + up.currentSize - K, K); uploadCarryN = K; }
            else { size_t tot = uploadCarryN + up.currentSize, keep = tot < K ? tot : K; uint8_t t2[2 * sizeof uploadCarry]; memcpy(t2, uploadCarry, uploadCarryN); memcpy(t2 + uploadCarryN, up.buf, up.currentSize); memcpy(uploadCarry, t2 + tot - keep, keep); uploadCarryN = keep; }
          }
        }
      } else if (up.status == UPLOAD_FILE_END) {
        if (!uploadAuthFailed && uploadStarted) {
          if (uploadTagFound) Update.end(true);
          else {                                               // not a FlyoverWall build for this board: throw the upload away, the running firmware is untouched
            Update.abort();
            uploadBad = "This file is not a FlyoverWall firmware for this board (the FlyoverWall marker is missing). Builds older than 20261226d have no marker: for those use the Arduino IDE or a cable.";
            dbg("Web update refused: %s\n", uploadBad); drawStatus();
          }
        }
      }
    });
  server.begin();
}

// ---------- web update: check the uploaded file before writing anything ----------
static const char *fwCheck(const uint8_t *b, size_t n) {          // returns NULL when the file looks right, else the reason
  static char why[160];
  if (n >= 4 && b[0] == 0xFF && b[1] == 0xFF) return "This looks like a full-install file. Over Wi-Fi use the file ending in _update.bin (full-install files are for a cable or the first flash).";
  if (n < 40 || b[0] != 0xE9) return "This is not an ESP32 firmware file (it must be a compiled .bin from the release or the Arduino IDE).";
  unsigned chip = b[12] | (b[13] << 8);
#ifdef CONFIG_IDF_TARGET_ESP32S3
  const unsigned mine = 9; const char *mn = "ESP32-S3", *hint = "ESP32S3_update.bin";
#else
  const unsigned mine = 0; const char *mn = "ESP32", *hint = "ESP32_update.bin";
#endif
  if (chip != mine) {
    const char *fn = chip == 0 ? "ESP32" : chip == 9 ? "ESP32-S3" : chip == 2 ? "ESP32-S2" : chip == 5 ? "ESP32-C3" : "another chip";
    snprintf(why, sizeof why, "Wrong board: this file is for the %s, and this sign is an %s. Use the file ending in %s.", fn, mn, hint);
    return why;
  }
  if (!(b[32] == 0x32 && b[33] == 0x54 && b[34] == 0xCD && b[35] == 0xAB)) return "This looks like a full-install file. Over Wi-Fi use the file ending in _update.bin (full-install files are for a cable or the first flash).";
  return NULL;
}

// ---------- Arduino IDE OTA ----------
void setupOTA() {
  ArduinoOTA.setHostname(HOSTNAME);
  ArduinoOTA.setPassword(cfg.webPass.c_str());
  ArduinoOTA.onStart([]()  { dataSave(); drawUpdate("UPDATING", 0); });
  ArduinoOTA.onProgress([](unsigned int p, unsigned int t) { wdtFeed(); drawUpdate("UPDATING", p * 100 / t); });
  ArduinoOTA.onEnd([]()    { drawUpdate("DONE", 100); });
  ArduinoOTA.onError([](ota_error_t e) { drawUpdate("OTA ERROR", -1); });
  ArduinoOTA.begin();
}

bool webStarted = false, netStarted = false;
void startServices() {
  MDNS.begin(HOSTNAME);
  setupOTA();
  if (!webStarted) { setupWeb(); webStarted = true; }
  netStarted = true;
  ntpApply();
  servicesStarted = true;
  dbg("Wi-Fi up. IP: %s\n", WiFi.localIP().toString().c_str());
}

// the online lookups, one at a time, in their own task so the display never waits on the internet
#define NSTEP(name, stmt) do { netWhat = name; netBeat = millis() | 1; uint32_t t_ = millis(); stmt; uint32_t d_ = millis() - t_; \
  if (d_ > 4000) logAdd("%s took %lu ms", name, (unsigned long)d_); } while (0)
static void netTask(void *) {
  dLock();
  for (;;) {
    netBeat = millis() | 1; netWhat = "idle";
    if (servicesStarted) {
      if (signPlanes()) { NSTEP("flights", serviceFlights()); }      // modes 1 and 3 never look for flights overhead
      else { planeCount = 0; if (signTracks()) { NSTEP("tracks", serviceTracks()); } }
      if (cfg.signMode == 0) { NSTEP("weather", wxTick()); NSTEP("sports and stocks", spTick()); NSTEP("aviation weather", avTick()); }
      else if (cfg.signMode != 3) { NSTEP("info", infoTick()); }
      NSTEP("SignHQ app link", remoteTick());
    }
    netBeat = millis() | 1; netWhat = "idle";
    dUnlock(); vTaskDelay(pdMS_TO_TICKS(100)); dLock();
  }
}

void setup() {
  Serial.begin(115200);
  dataMux = xSemaphoreCreateRecursiveMutex(); dLock();
  logBoot();
  delay(300);
  dbg("flyoverwall.com  FlyoverWall screens " FW_VERSION "  (c) 2026 Shane Curd, shaneonthemoon.com  GPL-3.0-or-later, no warranty. Source: github.com/ShaneOPX/flyover-wall\n");
  loadCfg(); spParseTeams(); spParseSyms(); avParseIds(); rmLoad();
  setupHw = !cfg.hwDone && !cfg.obDone;                    // a new or erased board: one panel until the owner confirms the hardware
  dataLoad();
  missLoad();
  flyLoad();
  {                                                        // 5 quick power cycles = password back to the factory one
    Preferences r; r.begin("rst", false);
    int n = r.getInt("n", 0) + 1;
    if (n >= 5) { Preferences q; q.begin("fw", false); q.remove("wpw"); q.remove("cdp"); q.end(); cfg.webPass = DEF_WEB_PASS; cfg.depth = defDepth(cfg.panels); n = 0; dbg("Password and color depth reset by 5 quick power cycles\n"); }
    r.putInt("n", n); r.end();
  }
  parseAlias(cfg.alias);
  {                                                        // logo storage: format only the very first time, never after an update
    Preferences q; q.begin("fw", false);
    const esp_partition_t *fp = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_SPIFFS, NULL);
    uint32_t fsAddr = fp ? fp->address : 0, fsSaved = q.getUInt("fsad", 0);   // where logo storage lives now, and where it lived when it was last mounted
    logoReady = LittleFS.begin(false);
    if (logoReady) { if (!q.getBool("fsok", false)) q.putBool("fsok", true); if (fsSaved != fsAddr) q.putUInt("fsad", fsAddr); }
    else if (!q.getBool("fsok", false) || fsSaved != fsAddr) { logoReady = LittleFS.begin(true); if (logoReady) { q.putBool("fsok", true); q.putUInt("fsad", fsAddr); dbg("logo storage formatted (first use, or the partition table changed)\n"); } }
    else dbg("logo storage would not mount. Saved logos are NOT being erased. Open the web page and use Format only if you accept losing them.\n");
    q.end();
  }
  dbg("logo storage %s\n", logoReady ? "ok" : "FAILED");

  const int chainN = setupHw ? 1 : cfg.panels;
  if (setupHw) dbg("Hardware not confirmed yet: driving one panel\n");
  HUB75_I2S_CFG mxconfig(PANEL_RES_X, PANEL_RES_Y, chainN);
  const PinSet &pn = cfg.shield == 2 ? PINS_V2 : PINS_V1;
  dbg("Shield pin map: V%d.x (ESP32-S3)\n", cfg.shield);
  if (cfg.shield == 1 && ESP.getPsramSize()) dbg("WARNING: PSRAM is on and the V1.x map uses GPIO 35-37. Set PSRAM to Disabled in the Tools menu, or use an R2 module.\n");
  mxconfig.gpio.r1 = pn.r1;  mxconfig.gpio.g1 = pn.g1;  mxconfig.gpio.b1 = pn.b1;
  mxconfig.gpio.r2 = pn.r2;  mxconfig.gpio.g2 = pn.g2;  mxconfig.gpio.b2 = pn.b2;
  mxconfig.gpio.a  = pn.a;   mxconfig.gpio.b  = pn.b;   mxconfig.gpio.c  = pn.c;
  mxconfig.gpio.d  = pn.d;   mxconfig.gpio.e  = pn.e;
  mxconfig.gpio.lat = pn.lat; mxconfig.gpio.oe = pn.oe; mxconfig.gpio.clk = pn.clk;
  mxconfig.clkphase = hubPhase();
  { int mhz = hubClkMHz(); mxconfig.i2sspeed = mhz == 8 ? HUB75_I2S_CFG::HZ_8M : mhz == 16 ? HUB75_I2S_CFG::HZ_16M : mhz == 20 ? HUB75_I2S_CFG::HZ_20M : HUB75_I2S_CFG::HZ_10M; mxconfig.latch_blanking = mhz > 10 ? 8 : 4;
    if (mhz != 10 || mxconfig.clkphase) dbg("Panel signal timing: %d MHz, clock phase %s\n", mhz, mxconfig.clkphase ? "flipped" : "normal"); }
  mxconfig.driver   = HUB75_I2S_CFG::SHIFTREG;
  mxconfig.setPixelColorDepthBits(cfg.depth < 2 ? 2 : cfg.depth);   // the display library's minimum is 2 bits; "1" also snaps text and shapes to 8 colors (see C())

#ifdef FW_BIGSIGNS
  hw75 = new MatrixPanel_I2S_DMA(mxconfig);
  if (!hw75->begin()) {
    Serial.println("ERROR: display begin() failed");
    while (true) delay(1000);
  }
  dma = new FWView(hw75, chainN == 6 ? 192 : 64 * chainN, chainN == 6 ? 128 : 64);
#else
  dma = new MatrixPanel_I2S_DMA(mxconfig);
  if (!dma->begin()) {
    Serial.println("ERROR: display begin() failed");
    while (true) delay(1000);
  }
#endif
  { Preferences q; q.begin("fw", false); if (q.getBool("hwt", false)) { q.putBool("hwt", false); hwTestUntil = millis() + 45000UL; hwTestDrawn = false; }
    if (q.getBool("hwb", false)) { q.putBool("hwb", false); hwTestBars = true; hwTestUntil = millis() + 45000UL; hwTestDrawn = false; } q.end(); }   // restarted from /hwtest
  lsInit();
  applyBrightness();
  dma->clearScreen();
  dbg("Heap after display start: %u (biggest block %u)\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
  { const esp_partition_t *rp = esp_ota_get_running_partition(); dbg("Program space: %u of %u bytes used\n", (unsigned)ESP.getSketchSize(), (unsigned)(rp ? rp->size : 0)); }

  WiFi.onEvent([](arduino_event_id_t e, arduino_event_info_t i) {
    if (e == ARDUINO_EVENT_WIFI_STA_DISCONNECTED) logAdd("Wi-Fi lost, reason %d", (int)i.wifi_sta_disconnected.reason);
    else if (e == ARDUINO_EVENT_WIFI_STA_GOT_IP) logAdd("Wi-Fi joined, address %s", WiFi.localIP().toString().c_str());
  });
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(HOSTNAME);
  WiFi.setSleep(false);                                  // power-save off: steadier connections
  WiFi.setAutoReconnect(true);
  if (cfg.ssid.length() == 0 || cfg.ssid == "YOUR_WIFI_NAME") WiFi.begin();   // reuse the Wi-Fi the board already knows
  else WiFi.begin(cfg.ssid.c_str(), cfg.pass.c_str());
  cpuStart();
  startMiner();
  drawStatus();
  if (xTaskCreatePinnedToCore(netTask, "net", 7168, nullptr, 1, &netTaskH, 0) != pdPASS) logAdd("could not start the lookup task");
  wdtStart();
  logAdd("setup finished, free %u K, biggest block %u K", (unsigned)(ESP.getFreeHeap() / 1024), (unsigned)(ESP.getMaxAllocHeap() / 1024));
}

void loop() {
  wdtFeed(); netAbortCheck(); logHeartbeat();
  dataTick();
  if (flipActive && !flipTouched) {                      // new board, adapter version not confirmed: swap maps every 45 s until someone opens the setup pages
    if (WiFi.softAPgetStationNum() > 0 || WiFi.status() == WL_CONNECTED) flipTouched = true;
    else if (millis() > FLIP_MS) { Preferences q; q.begin("fw", false); q.putInt("fmap", cfg.shield == 2 ? 1 : 2); q.end(); dbg("Trying adapter V%d.x\n", cfg.shield == 2 ? 1 : 2); delay(200); ESP.restart(); }
  }
  if (lsTick()) applyBrightness();
  static bool triedFallback = false;                     // saved Wi-Fi not working? try what the board knew before
  if (!triedFallback && WiFi.status() != WL_CONNECTED && millis() > 45000) {
    triedFallback = true; dbg("Wi-Fi not joined, trying the previously known network\n");
    WiFi.disconnect(); WiFi.begin();
  }
  static bool cycleCleared = false;
  if (!cycleCleared && millis() > 10000) { cycleCleared = true; Preferences r; r.begin("rst", false); r.putInt("n", 0); r.end(); }
  if (!apOn && !servicesStarted && WiFi.status() != WL_CONNECTED && millis() > (flipActive ? 5000UL : ((cfg.ssid.length() == 0 || cfg.ssid == "YOUR_WIFI_NAME") ? 25000UL : 75000UL))) {   // no Wi-Fi: offer a setup network (sooner on a board that was never set up)
    apOn = true; WiFi.mode(WIFI_AP_STA); WiFi.softAP("FlyoverWall-Setup", cfg.webPass.c_str());
    if (!webStarted) { setupWeb(); webStarted = true; }
    servicesStarted = true;
    dbg("No Wi-Fi. Setup network FlyoverWall-Setup is on: open http://192.168.4.1/settings\n");
  }
  if (WiFi.status() == WL_CONNECTED && !netStarted) startServices();
  if (servicesStarted) {
    ArduinoOTA.handle();
    server.handleClient();
    // the online lookups (flights, tracks, weather, sports, aviation, info and the SignHQ app link) run in netTask()
  }
  if (millis() - lastDraw > (mnAllowed() && cfg.mFps < 4 ? 1000UL / cfg.mFps : 250UL)) {
    lastDraw = millis();
    applyBrightness();
    drawStatus();
    if (!splashOn()) drawBorder();
  }
  dUnlock(); vTaskDelay(pdMS_TO_TICKS(5)); dLock();   // the lookup task works while the display loop rests
}

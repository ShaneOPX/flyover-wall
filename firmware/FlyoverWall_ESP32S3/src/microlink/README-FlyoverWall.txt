MicroLink (https://github.com/CamM2325/microlink, MIT license, Copyright (c) 2025-2026 Cameron Malone)
Bundled with FlyoverWall for the experimental Tailscale option in the ESP32-S3 build.
Includes wireguard-lwip (BSD-3-Clause) and x25519 (MIT). License files are in this folder.
Changes made for FlyoverWall: the source files are placed in one folder so the Arduino IDE can build them, the include paths
are shortened to match, and ml_cfg.h (added) holds the build settings that ESP-IDF would normally take from menuconfig.

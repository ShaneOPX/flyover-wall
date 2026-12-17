# Contributing

Project home: [flyoverwall.com](https://flyoverwall.com)

Thanks for helping. Small fixes are very welcome. For anything big, start a discussion first so we do not duplicate work.

## Where things go
- **Question or setup help:** Discussions, Q&A.
- **Idea:** Discussions, Ideas. It becomes an issue if others want it too.
- **Bug:** open an Issue with the form. Include firmware version, board, panels and a log excerpt (remove keys and passwords).
- **Fix or feature:** open a Pull Request.

## Rules for changes
- Wi-Fi updates (ArduinoOTA and `/update`) must keep working in every build.
- No API keys, passwords or personal data in the code or in screenshots.
- Both builds matter: the ESP32 build and the ESP32-S3 build (`FW_BIGSIGNS`). Say which you tested.
- US English spellings. Show imperial units first with metric in parentheses.
- Keep new settings off by default when they call an online service.

## Sign your commits (DCO)
Every commit needs a `Signed-off-by` line. Add it with `git commit -s`. It certifies the Developer Certificate of Origin 1.1 (https://developercertificate.org): you wrote the change or have the right to submit it under the project's license.

## License of contributions
Code changes are licensed GPL-3.0-or-later, hardware changes CERN-OHL-S-2.0, and documentation CC BY-SA 4.0. The project owner may also offer the code under a separate commercial license to others; by signing off you agree to that.

## Conduct
Be kind and stay on topic. See [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).

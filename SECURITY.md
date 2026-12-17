# Security

## Report a problem privately
Please do not open a public issue for a security problem. Use **Report a vulnerability** on the repository's Security tab (a private report), or email shaneonthemoon@gmail.com. Say which firmware version you have and how to reproduce it. I aim to answer within a week.

## Supported versions
Only the newest release gets fixes.

## Things to know
- The sign's web pages and updater are protected by a password you set during setup. The factory password is `password`: **change it in the setup wizard**, and keep the sign off the public internet. Never forward its port through your router.
- HTTPS connections to data services currently accept any certificate (`setInsecure()`), so a hostile network could read or alter that data. Fixing this with real certificate checks is on the roadmap.
- API keys are stored on the sign. Anyone with the sign's password or physical access can read them. If you ever paste a key into a public place, revoke it and make a new one.
- Back-up files exported from the sign can contain keys. Do not post them.

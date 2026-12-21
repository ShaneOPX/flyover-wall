# Repo setup guide (for the owner)

Nothing here is pushed for you. Do these in order when you are ready to publish.

## 0. Before it goes public
1. Scan for secrets: run `git log -p | grep -i -E "api|key|secret|password"` on any old repository, or start this one fresh from this folder (recommended, so old history is not published).
2. Revoke and reissue any key or password that was ever pasted into chat or old code (OpenSky, FlightAware, Twelve Data, the old OTA password).
3. Read `docs/THIRD_PARTY_LICENSES.txt` once and add the full license text of each library you ship.
4. Have a lawyer glance at LICENSING.md and TRADEMARKS.md. Consider registering the name and logo as a trademark.

## 1. Create the repository
1. On github.com create **ShaneOPX/flyover-wall**, public, empty (no README, no license).
2. In a terminal inside this folder: `git init`, `git add .`, `git commit -s -m "Initial release 20261221b"`, add the remote, then push when you decide.

## 2. Turn on Issues and Discussions
Run `./setup_repo.sh` (needs `gh auth login` first). It enables Issues and Discussions and creates labels. Or do it by hand in Settings, General, Features.

## 2b. Profile picture
Upload `branding/FlyoverWall_avatar_500.png` as the picture of the ShaneOPX account or organization (Settings, Profile picture). For the repository's social preview image, go to the repository's Settings, General, Social preview, and upload `branding/FlyoverWall_social_preview_1280x640.png`. In the repository's About box (the gear next to About on the main page), set Website to `https://flyoverwall.com`.

## 3. Discussion categories (by hand)
Repo, Discussions, the pencil next to Categories. Create:
| Category | Format |
|---|---|
| Announcements | Announcement (only you can post) |
| Q&A | Question and answer |
| Show and tell | Open-ended (build photos) |
| Ideas | Open-ended |
| Hardware and 3D prints | Open-ended |
The forms in `.github/DISCUSSION_TEMPLATE/` match the category slugs `q-a`, `show-and-tell` and `ideas`. Pin a welcome post.

## 4. Security and moderation
- Settings, Code security: turn on **Private vulnerability reporting** (SECURITY.md points to it), secret scanning and push protection.
- Settings, Moderation: enable reported-content moderation if you like.
- Settings, Branches: protect `main` (require a pull request, no force pushes).
- Install the free **DCO** GitHub app so unsigned commits are flagged.

## 5. Donations
- The Sponsor button reads `.github/FUNDING.yml`. PayPal is already in it.
- GitHub Sponsors: apply at github.com/sponsors, wait for approval, then remove the `#` on the `github:` line.
- Venmo: add your profile link on the commented line.

## 6. Releases
For each build: Releases, Draft a new release, tag it (for example `v20261221b`), attach the `.ino` files for both boards and the partitions files, and paste the "New in" notes. Source code links appear automatically, which satisfies the GPL source requirement for downloads.

## 7. Selling signs (reminder)
Under GPL-3.0 you must give each buyer the source (a link in the box is fine) and not prevent re-flashing. Keep the OpenSky, FlightAware and other service terms in mind: each customer should use their own account.

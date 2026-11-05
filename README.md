# QzXLauncher

Custom Minecraft launcher. Discord: https://discord.gg/ybx6X2VSDz

## Build a Windows .exe (no local setup)

1. Create a GitHub repository and upload the contents of this folder.
2. Open the **Actions** tab, choose **Build QzXLauncher (Windows)**, press **Run workflow**.
3. After ~30-40 minutes download the artifact **QzXLauncher-Windows-x64** — `qzxlauncher.exe` is inside.

## Ely.by accounts

Settings -> Accounts -> **Add Ely.by**: log in with your Ely.by nickname/e-mail and password
(with 2FA enter `password:code`). The launcher downloads `authlib-injector.jar` automatically
on the first launch and starts the game with `-javaagent:...=ely.by`.
If the download is blocked, put `authlib-injector.jar` manually into the launcher data folder.

## Background image

Settings -> Appearance -> **Choose Image...** lets you pick any image or GIF as the main window background
(enable it with *View -> Meow*).

## License

This program is a modified version of Prism Launcher and is licensed under the GNU GPL v3 (see `LICENSE` / `COPYING.md`).

# PS3 WINDOWS X

An experimental homebrew desktop environment for PlayStation 3 (GameOS), targeting PS3 HEN 3.6.0 on firmware 4.93.

> This project is **not Windows** and does not run Windows .exe applications. It aims to provide a desktop-style interface and a collection of native PS3 homebrew tools.

## Target device

- Console: PlayStation 3
- Environment: HEN 3.6.0
- Firmware reported by user: 4.93
- Internal storage: 250 GB
- Primary input: DualShock 3
- Initial display target: 1280x720

## Development approach

- Develop and maintain source code from an Android phone.
- Use GitHub for version control and cloud build automation.
- Build native PS3 homebrew with the PS3DEV / PSL1GHT toolchain.
- Test each build on the console before adding more system features.

## Planned desktop v0.1

1. Native application startup and safe exit back to the XMB.
2. 720p desktop background and taskbar.
3. Controller-driven focus/navigation.
4. Start menu and basic application launcher.
5. Clock and a system-information panel.

## Planned modules

- Desktop and window manager
- File browser for supported PS3-visible storage
- Media viewer/player using supported PS3 libraries and codecs
- Text and configuration editor
- Settings
- Application library

## Important limitations

This is a homebrew application running inside the PS3 GameOS environment, not a replacement operating system. It cannot turn the PS3 into a general Windows PC, and Windows executables are not directly compatible. File-system and media-format support will depend on available PS3 libraries and permissions.

## Build status

The repository contains the project specification and an automated PS3DEV toolchain verification workflow. Run it from **Actions → PS3 SDK toolchain check → Run workflow**. This checks that the official toolchain package can be downloaded and that the PPU compiler/linker are available; it does **not** compile the desktop application. No executable, SELF, or PKG has been built or tested yet.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the initial technical plan.

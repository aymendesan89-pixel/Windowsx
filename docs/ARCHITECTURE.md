# Architecture — PS3 WINDOWS X

## 1. Execution model

PS3 WINDOWS X is planned as a native PS3 GameOS homebrew application built with PS3DEV and PSL1GHT. It is not a replacement for GameOS, a PC emulator, or a Windows compatibility layer.

## 2. Layers

- **Platform layer:** PS3 startup/shutdown callbacks, display mode, controller input, storage access.
- **Rendering layer:** 2D desktop composition, text, icons, focus indicators, and window surfaces.
- **Shell layer:** taskbar, Start menu, desktop shortcuts, clock, and navigation state.
- **Applications:** file browser, media tools, text viewer/editor, settings, and app library.

Keep platform-specific calls behind small interfaces so the shell and application logic can be tested separately where practical.

## 3. First milestone: Desktop 0.1

Acceptance criteria:

- Starts from the PS3 XMB as a homebrew application.
- Uses a supported video mode, initially targeting 1280x720 where available.
- Displays a desktop background and taskbar.
- Reads DualShock 3 directional and confirm/cancel input.
- Shows a Start menu with selectable placeholder entries.
- Exits cleanly back to the XMB using the supported application callback.
- Does not modify flash, system files, or user storage during startup.

## 4. Input mapping (initial proposal)

- D-pad: move focus
- Cross: activate
- Circle: back/close menu
- Triangle: context menu (when supported)
- Square: properties (when supported)
- Start: open shell menu
- Select: switch navigation mode

The final mapping must be validated against the controller API and user testing.

## 5. Storage and file safety

Storage browsing will be read-only by default in the first file-browser milestone. Copy, move, rename, and delete features must be explicit user actions with confirmation. Never operate on flash or protected system paths.

## 6. Build pipeline

Use the official ps3dev environment and PSL1GHT build rules. A build is considered successful only when the toolchain produces the expected artifact and the artifact is validated. A successful CI compile does not prove runtime compatibility; test on the target PS3 HEN setup.

References:
- https://github.com/ps3dev/ps3dev
- https://github.com/ps3dev/PSL1GHT

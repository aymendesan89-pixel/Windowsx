# Desktop shell core — milestone 0.1

This directory contains the first portable C state module for the PS3 WINDOWS X desktop shell.

## Implemented
- Desktop and Start-menu states.
- Five initial menu entries.
- D-pad up/down selection logic.
- Start button toggles the menu.
- Circle/cancel closes the menu.
- Safe handling of null state pointers and out-of-range menu labels.

## Current status
The GitHub Actions workflow cross-compiles this module into a PPU object file using `ppu-gcc`.

**This is not yet a bootable PS3 application.** It does not render graphics, poll the DualShock 3, or produce a SELF/PKG. Those require the next platform-integration milestone using verified PSL1GHT APIs and linker/startup rules.

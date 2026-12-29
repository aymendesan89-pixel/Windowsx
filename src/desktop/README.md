# Desktop module

This directory will contain the native PS3 desktop shell for milestone 0.1.

Planned components:

- display initialization and frame loop
- DualShock 3 input adapter
- desktop background and taskbar renderer
- focus/navigation state
- Start menu
- safe application exit callback

No PS3 executable source is added until the exact PSL1GHT sample APIs and build environment are pinned and verified. This avoids committing guessed API calls or a Makefile that cannot build.

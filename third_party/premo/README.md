# PREMO protocol core

This directory documents the upstream source used by the Android native module.

- Upstream project: https://github.com/Cruyfford/PS3-RemotePlay-iOS
- Source files: `Core/premo.c` and `Core/premo.h`
- Upstream revision: `e0092e3e45fca728dcad0b88f00ee217fc308fda` for `Core/premo.c`
- License: GPL-2.0; see [LICENSE](LICENSE).

The source states that its protocol logic follows Open Remote Play. This integration must retain GPL notices and provide the complete corresponding source when distributing binaries. The upstream project describes its protocol tests as mock-PS3 tests, not validation against a real console. Therefore, compiling this code does not establish real-console compatibility or working video.

The current Android integration only builds the native protocol library. It does not yet load the library, supply registration credentials, decode media, or display PS3 frames.

# discord-nova · architecture

Inspected [bc8e28b34b](https://github.com/Cavanshirpro/discord-nova/commit/bc8e28b34b8a741abaa7da539b7550ccc3a5e37a) on main. Read [agent rules](AGENTS.md) before editing. Use the IDs in the [roadmap](ROADMAP.md#verification-plan) to select the relevant section.

## System boundary

The shared C++ client model feeds a Qt GUI and a terminal application. The TUI has additional interactions and capture controls. Demo fixtures isolate local behavior from service availability.

**Local references** — [ROADMAP.md](ROADMAP.md).

**Verification entry point** — Run core and loopback checks, then compare the two demo surfaces without credentials.

Each section identifies the implementation or distribution surface and the behavior to preserve. The two checks are acceptance criteria. They do not certify the baseline.

## 1. Message state

[src/core.cpp](src/core.cpp) · [tests/core.cpp](tests/core.cpp)

A message identity must survive edits and disappear consistently on deletion.

### 1.1 Baseline

Replay create and edit fixtures and verify a single updated message.

### 1.2 Boundary case

Replay a delete before an older refresh and verify no stale resurrection.

## 2. Front-end parity

[src/gui.cpp](src/gui.cpp) · [src/tui/app.cpp](src/tui/app.cpp)

The richer TUI supplies behavior references for each planned GUI capability.

### 2.1 Baseline

Compare channel navigation and history selection in both demo views.

### 2.2 Boundary case

Switch rapidly between channels and verify late history cannot populate the wrong view.

## 3. Capture controls

[src/tui/capture.cpp](src/tui/capture.cpp) · [tests/media_transport_probe.cpp](tests/media_transport_probe.cpp)

Capture is a user decision separate from establishing transport.

### 3.1 Baseline

Use a synthetic input and check start and stop indicators follow user actions.

### 3.2 Boundary case

Cancel a session and check the input is released and the status clears.

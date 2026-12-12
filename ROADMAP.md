# Roadmap

The long-term target is a complete native C++ Discord client. GUI and TUI remain
entry points into discord.cpp-self. Development adopts the original, richer TUI;
the Qt GUI currently has a smaller feature set.

## v0.1.0 — First text client

- [x] GUI and TUI, shared session/message model.
- [x] Servers, text channels, existing DMs, latest history and text sending.
- [x] Live creates/edits/deletes and manual refresh.
- [x] Demo mode, offline REST/Gateway fixtures, multi-platform build/release CI.

## Next text-client milestones

- Bring the original TUI's replies, edits/deletes, reactions, new DMs, friends,
  pagination and local search to the GUI through a shared backend.
- Attachment upload, synchronized unread state and notifications.
- Rich text, links, emoji, avatars, accessibility and responsive terminal layouts.
- Better session recovery and optional OS keychain storage.
- Expand typed library coverage where the client needs it.

## Media

- Validate and package the original TUI's native-media backend on more toolchains.
- Extend its voice, video, screen sharing and recording flows to the GUI.
- Permission handling, device testing and platform-specific media packaging.

## Plugins (after the core is established)

- Define scope, lifecycle, permissions and version compatibility first.
- Add the plugin API and loader in a later release.
- Do not promise ABI compatibility before a versioned interface exists.

These are development directions, not dated delivery commitments.

## Proposed delivery order

Use the linked checks to identify gaps first. If the current implementation already passes, record the evidence and skip the change. These proposals carry no release commitment.

1. Stabilize shared message state during refresh and reconnect. [Checks 1.1 and 1.2](ARCHITECTURE.md#L15-L27)
2. Bring replies and history pagination to the GUI without regressing TUI navigation. [Checks 2.1 and 2.2](ARCHITECTURE.md#L29-L41)
3. Qualify explicit capture shutdown and worker cleanup on supported platforms. [Checks 3.1 and 3.2](ARCHITECTURE.md#L43-L55)

## Verification plan

Baseline `bc8e28b34b`. Read the [architecture preamble](ARCHITECTURE.md#system-boundary) and [agent rules](AGENTS.md). These proposed checks track evidence separately from feature delivery. Existing release plans and policies retain their priority.

Start with 1.1. Use its baseline for downstream comparisons. Within each group establish the normal case before the edge case. Record revision, environment, path, input and observed result beside each completed leaf. Keep partial work open and add child IDs without renumbering. Recheck parents after every change.

- [ ] 1.0 Message state — [contract](ARCHITECTURE.md#L15-L19)
  - [ ] 1.1 Replay create and edit fixtures and verify a single updated message. [Evidence criteria](ARCHITECTURE.md#L21-L23)
  - [ ] 1.2 Replay a delete before an older refresh and verify no stale resurrection. [Evidence criteria](ARCHITECTURE.md#L25-L27)

- [ ] 2.0 Front-end parity — [contract](ARCHITECTURE.md#L29-L33)
  - [ ] 2.1 Compare channel navigation and history selection in both demo views. [Evidence criteria](ARCHITECTURE.md#L35-L37)
  - [ ] 2.2 Switch rapidly between channels and verify late history cannot populate the wrong view. [Evidence criteria](ARCHITECTURE.md#L39-L41)

- [ ] 3.0 Capture controls — [contract](ARCHITECTURE.md#L43-L47)
  - [ ] 3.1 Use a synthetic input and check start and stop indicators follow user actions. [Evidence criteria](ARCHITECTURE.md#L49-L51)
  - [ ] 3.2 Cancel a session and check the input is released and the status clears. [Evidence criteria](ARCHITECTURE.md#L53-L55)

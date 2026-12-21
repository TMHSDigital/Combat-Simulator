---
id: 2026-11-23-01
date: 2026-11-23
goal: "Session 3: fix the audit issues (tooling, release safety, docs)"
start_sha: f240d7b44aa47ed2bcb8ed38c7d57e2c56ae77b2
end_sha: 54e12df3787cebaffa01dc899b9867b348bc40d4
decisions: [ADR-0014]
cameras: []
clip: null
---

# 2026-11-23-01: Session 3: fix the audit issues (tooling, release safety, docs)

## Narrative

This session worked through the issues that a full audit of the repository filed the same day. Twenty-five are closed.

The secrets scan, which is the only thing between private Steam values and a public repository, had real holes. Run on a folder or with no arguments it scanned nothing and reported success. It also missed Steam store links, `steam://` links and lines pasted from steamcmd. It now fails closed, knows those forms, matches this machine's own Steam values in any form, and also scans commit messages, file names, Issue text and decision text before they are published. The allow marker only works in test fixtures.

The release script is safer to run unattended. It masks the account name and IDs in steamcmd output, refuses its test-only switches on a real upload, and no longer leaves a pushed version bump behind when an upload fails. CI now runs the release script's tests on Windows, the workflow actions are current and pinned, and one `og check` command defines the repo checks for the commit hook, CI and the release gates.

In the game, a character spawned in the middle of a frame no longer crashes: a new test reproduced the crash and the physics body now starts one frame later in that case. The feel overlay shows the body state, the build version and the dev keys, and a tuning reload can turn dev tools back on.

The public site got working links between decisions, a builds page that links each commit and its changes, and an Atom feed. The README explains how to set up a clone.

Still open: the larger game features (things that can hit the character, pause and settings, tuning in the Steam build, a get-up motion), four refactors, and the owner's play-test of the movement. Next is a new build on the development branch with these fixes.

## Changes

- 2fea6cf fix: og secrets fails closed on empty, missing and directory inputs (#21)
- f97a90e fix: secrets scan covers Steam URLs, steamcmd output and local values (#22)
- a01623e fix: release.ps1 masks steamcmd output on the console and in the log (#23)
- 6ae291d fix: release.ps1 refuses test-only switches outside the test harness (#24)
- c071ce9 fix: a failed release no longer leaves a pushed version bump (#25)
- 4c97d94 fix: site rewrites links to .md docs and fails on broken links (#20)
- 74ad331 ci: upgrade workflow actions to current majors (#28)
- c7bbc2b ci: pin workflow actions to commit SHAs (#28)
- 069511c ci: enforce uv.lock in CI and the hook, add Dependabot (#42)
- 54c6384 ci: run the release script tests and pytest on Windows (#26)
- 321f205 refactor: one og check command for the hook, CI and release gates (#27)
- 7ea0da8 docs: skills and decisions 0007 and 0010 match decision 0014 (#29)
- 5b380b1 docs: clone setup in the README; session start warns without the hook (#30)
- 62275ef fix: tools/ue/env.ps1 reads UE_ROOT and CS_PACKAGE_DIR from .env (#45)
- 3d3729e fix: og session start refuses while a session is open (#46)
- 72de532 fix: og edge cases in decision refs, front matter, site build and errors (#47)
- 6274249 fix: scan commit messages, file names, issue text and clip OCR (#41)
- 899d495 test: env.ps1 checks do not depend on the default engine drive (#45)
- 0412138 chore: pin the MCP servers in .mcp.json.example (#44)
- 467d56f docs: export skill status, Game-Systems note and comments without plan refs (#54)
- bac11e3 feat: builds page links the commit, the changes and the release notes (#40)
- da8d417 feat: Atom feed for the devlog site (#55)
- 1c3d204 perf: secrets scan batches git reads and counts NULs in C; one git log per session (#31)
- e3fd542 fix: a tuning reload can turn dev tools back on (#48)
- 676b350 fix: a character spawned mid-frame starts its physics body a frame later (#19)
- 54e12df feat: feel overlay shows body state, build version and the dev keys (#36)

## Decisions touched

- ADR-0014

## Captures

_No captures._

## Clip

_No clip._

---
id: 2026-11-26-06
date: 2026-11-26
goal: "Fix the open audit issues, starting with #67 (saved tuning lost on a stale entry) and #69 (kicks counted as punches)"
start_sha: d1d5f95255cab724c72ae37b151a2c78d5016bc4
end_sha: 0d8fef1ae0295a70be3f81f92251f588c2338814
decisions: []
cameras: []
clip: null
---

# 2026-11-26-06: Fix the open audit issues, starting with #67 (saved tuning lost on a stale entry) and #69 (kicks counted as punches)

## Narrative

This session worked through the open audit issues on main, one commit per issue. Fully fixed: saved tuning lost on a stale entry (#67), kicks counted as punches (#69), and #59. Also fully fixed: input actions bound from one table (#32), key rebinding on the pause screen's Keys tab (#68), and a release gate that starts the packaged game once before upload (#39). Also fully fixed: one writer and reader per devlog format (#35), one shared test world (#33), new tests for the session and decisions command line (#52), and Python and PowerShell lint in CI (#51). Also fully fixed: a history of finished runs on the Run tab (#70), and editor-only content kept out of the Steam build (#53, checked with a Shipping package that passed its start check). Partly done, with the rest listed on each issue: tuning changes by event (#34), shared tooling helpers (#50), and the pause screen (#60) and contact and dummy (#61) leftovers. A flaky punch test (#71) was filed and now logs why a punch misses; it passed nine runs in a row. Per-character performance gating (#49) was looked at and left for a design pass: the camera rig also decides body facing, and the headless tests render nothing. Next: by-hand checks of key capture and the Run tab history, the owner's decisions, and the milestone 2 play-test (#57).

## Changes

- 388b1c4 fix: release status no longer reports a false development MISMATCH (#59)
- d3e0745 fix: saved tuning changes survive a stale entry after an update (#67)
- 5c7ec80 fix: run results call strikes strikes, not punches (#69)
- 2f228b4 refactor: bind character input from one table (#32)
- 25cff45 feat: rebind keys from the pause screen's Keys tab (#68)
- 44f7a6c feat: release starts the staged game once before upload (#39)
- a3cd561 refactor: one writer and reader for each devlog format (#35)
- 88337c6 refactor: physics body follows tuning changes by event (#34)
- f17d8c9 refactor: one test world and one input rig for every test (#33)
- 66addff refactor: one repo-root lookup and one template filler in og (#50)
- 5abdc0f test: cover the session and decisions CLI and their error paths (#52)
- c5c3125 ci: lint the Python with ruff and the PowerShell with PSScriptAnalyzer (#51)
- ffa35a9 fix: settings save on release, and pause-screen edge cases (#60)
- 99906ee fix: reset brings back lost dummies; ragdoll contacts leave the last hit (#61)
- fcd9893 feat: keep a history of finished runs and the best per setup (#70)
- d3d969d test: log why a play-test punch missed (#71)
- ede7672 build: keep editor-only content out of the Steam build (#53)
- 0d8fef1 docs: README points at session 2026-11-26-06

## Decisions touched

_None._

## Captures

_No captures._

## Clip

_No clip._

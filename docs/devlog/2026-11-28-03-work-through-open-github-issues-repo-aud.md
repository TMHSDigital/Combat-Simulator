---
id: 2026-11-28-03
date: 2026-11-28
goal: "Work through open GitHub issues (repo-audit fix-issues)"
start_sha: 69b6dbe3885ffc6c5fe901ce099094ca06379255
end_sha: 889629225f8b659fb4094ceb5b7c661c82ce4b30
decisions: [ADR-0023]
cameras: []
clip: null
---

# 2026-11-28-03: Work through open GitHub issues (repo-audit fix-issues)

## Narrative

A pass over the open GitHub issues, mostly the strike clip pipeline. An `--only` strike build now updates just its own clips in `strikes.json` instead of dropping the rest (#83). The build stops when the motion capture cuts are missing, so a fresh clone can no longer replace the captured jab and cross with the keyframed ones without anyone noticing. `extract_mocap.py --fetch` downloads the CMU takes the cuts need. On a simulated fresh clone the downloaded files, the cuts and the built table all came out identical to the existing ones (#84). Each clip now carries a digest of its keyed poses, so a rebuild writes only the FBX files that changed and the importer reimports only those clips (#85, the bind-pose warning is still open). The Blender path, the PNG size helper and the required engine version each live in one place now (#50, part 3). The high guard fix (#80) was set aside: every strike aims at the body, so a guard that covers only the head would let nearly every punch through. Where strikes aim and what the guard covers is an owner decision, written up on the issue. CI on main had been red for ten pushes, from a ruff warning in the strike builder and a hand-edited README Steam sentence. The README is fixed here and the rest is filed as #86. No game behaviour changed, so no development build was uploaded. Next: decide #80, fix #86.

## Changes

- 1573c25 Keep other clips in strikes.json on an --only strike build (#83)
- c6ce529 Stop the strike build when the capture cuts are missing (#84)
- 2f0fd29 Rewrite only changed strike clips on a rebuild (#85)
- 6523565 Share tool paths and helpers in conftest.py and env.ps1 (#50)
- 8896292 docs: README status for session 2026-11-28-03

## Decisions touched

- ADR-0023

## Captures

_No captures._

## Clip

_No clip._

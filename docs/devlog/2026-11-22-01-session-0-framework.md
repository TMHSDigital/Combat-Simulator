---
id: 2026-11-22-01
date: 2026-11-22
goal: "Session 0: framework"
start_sha: 4b825dc642cb6eb9a060e54bf8d69288fbee4904
end_sha: e86bea4bdde945541b1eb54934652621d474d3ce
decisions: []
cameras: [stage-closeup, stage-overview]
clip: null
---

# 2026-11-22-01: Session 0: framework

## Narrative

Session 0 built the framework the game will grow in, and no gameplay yet. The repo now has a source-available license, a secrets scanner and pre-commit hook for a public repo, a ledger that refuses unsuitable third-party licenses, a decision record tied to GitHub Issues, an Unreal 5.8 C++ project with build, test and package scripts, fixed-camera captures (the two images below), this session and milestone routine, a gated Steam release script that the owner runs by hand, and a public site built from the devlog and decisions. The tool and workflow docs and the map of what is reused from the owner's Game-Systems library were added last. Twelve questions are still open as decisions. The next one to settle is OD-001, the core loop: what a player actually does in the first ten minutes, because the modding surface, the art and the networking all hang off it.

## Changes

The start_sha is git's empty tree because this entry covers the whole framework build, from the first commit.

- a5991e6 Initial commit
- 226af6a chore: repo foundation, license, secrets scanner, LFS
- d61ccf5 chore: force LF for git hooks
- 5116cc2 fix: secrets scanner scans index, UTF-16, fails closed on images
- 916c300 fix: staged scan covers renames, LFS pointers and OCR sidecars
- 56adedb fix: staged LFS content verified against pointer and scanned fail-closed
- a5211e5 feat: third-party asset ledger, license check, credits
- a77871c feat: decision record, seed ADRs 0001-0009, open decisions OD-001..012
- 7ba942a fix: decision record uses owner-sourced alternatives, no silent row loss, crash-safe sync
- 9b0d462 feat: UE 5.8 project skeleton, capture stage map, build/test/package scripts
- aaf6531 chore: track git-lfs hook shims in tools/hooks
- 0bb4b9c feat: fixed-camera capture (CSCapture), cameras.json, webp conversion
- 4809a0a feat: session start/end routine, devlog, milestones
- 5c62552 fix: session end stages and scans before publishing; skip ended trailers; milestone tags last; clip failures warn
- aa1e6d3 feat: gated Steam release pipeline, BUILDS ledger, Steam branch tracking
- cd06fef feat: CI checks and public devlog site
- e86bea4 docs: tools, workflows, systems map; blender-to-unreal-export skill

## Decisions touched

_None._

## Captures

![stage-closeup](media/2026-11-22-01/stage-closeup.webp)
![stage-overview](media/2026-11-22-01/stage-overview.webp)

## Clip

_No clip._

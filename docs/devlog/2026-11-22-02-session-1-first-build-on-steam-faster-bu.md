---
id: 2026-11-22-02
date: 2026-11-22
goal: "Session 1: first build on Steam, faster builds, start OD-001"
start_sha: 8f1f56721a61d914142427a82666b820d390a920
end_sha: 8836caf2c38269d18f39aaf08b387a81dcb78a3e
decisions: [ADR-0004, ADR-0010]
cameras: [stage-closeup, stage-overview]
clip: null
---

# 2026-11-22-02: Session 1: first build on Steam, faster builds, start OD-001

## Narrative

Combat Simulator is on Steam. Build 0.1.1 (the empty capture stage, no gameplay yet) went through the full pipeline: every safety gate, a Shipping package, a SteamPipe upload, the build history and a GitHub prerelease. It is live on the password-protected development branch and, since the app is unreleased and has no store page, on the default branch for the owner only. It installs from the Steam library and launches to the stage.

Getting there turned up two things worth fixing. A Steam App ID left in the user environment by another project would have redirected the upload, so the repository's own settings now always win and the script warns when they disagree. And the first package took about an hour because every asset was re-cooked; with incremental cooking on, a package that changes nothing now takes under eight minutes. The owner decided to upload with their own Steam account rather than a separate build account (decision 0010).

Next is the first real design decision, OD-001: what a player does in the first ten minutes.

## Changes

- 70082d9 fix: release gate 7 scans every tracked file; scan published release text; strict -Branch
- 8aa1d8e fix: session end requires OCR text for desktop media; commit only its outputs
- 805232f fix: review cleanups: BSD SPDX ids, MCP auto-start off, Pages scope, hook modes, docs
- 1febf09 fix: CI secrets scan keeps lfs: false via --lfs-pointers-ok; ADR 0004 names BSD ids
- 533f47a docs: new README; no separate Steam build account (ADR 0010)
- 063ece4 docs: Steam setup steps 1 and 3 done (OS, launch option, publish)
- 0e2bef9 fix: repo .env wins over inherited Steam env vars in release.ps1
- a95ca1e docs: Steam setup step 6 done (.env)
- 3526814 docs: Steam setup step 5 done (steamcmd login)
- 8ab9f7f fix: site skips unsafe devlog ids and non-http clip links; exact index dedupe
- f4db912 chore: release 0.1.1
- 531ff7b docs: record Steam build 0.1.1 (BuildID 26854724)
- 65107c4 docs: development branch created; 0.1.1 live on development; Steam setup complete
- 620aaee feat: Claude may record a confirmed promotion (promoted -OwnerConfirmed)
- c6bc110 Revert "feat: Claude may record a confirmed promotion (promoted -OwnerConfirmed)"
- 8836caf perf: incremental cooking for packaging

## Decisions touched

- ADR-0004
- ADR-0010

## Captures

![stage-closeup](media/2026-11-22-02/stage-closeup.webp)
![stage-overview](media/2026-11-22-02/stage-overview.webp)

## Clip

_No clip._

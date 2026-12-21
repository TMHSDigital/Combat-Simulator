---
id: 2026-12-02-01
date: 2026-12-02
goal: "Audit the repo for real, reproducible problems and fix them"
start_sha: b697a757e82b5a424c94f8e7c6e8f570bf505cf4
end_sha: 09b6e5f1766017600c45c69be09a2cc4f8fddd71
decisions: [ADR-0014, ADR-0024]
cameras: [char-front, char-side, char-three-quarter, fp-owner-ahead, fp-owner-look-down, fp-owner-pitch-60, gym-lane, gym-ledges, gym-overview, gym-physics-boxes, gym-ragdoll, gym-ramps, gym-stairs-gaps, plane-overview, stage-closeup, stage-overview, tp-owner-front, tp-owner-shoulder]
clip: null
---

# 2026-12-02-01: Audit the repo for real, reproducible problems and fix them

## Narrative

This session was an audit of the whole repository, split four ways: the Python tooling and the site, the release and Unreal scripts with the CI, the game code, and the docs. Every fix was reproduced first, with a failing test where one fits.

In the game, five bugs were fixed. The one that changes play: a run's stamina settings (stamina off, recovery rate) never reached the player, only the run's dummies, because a run start respawns the player's character a frame later. The others: a guard or sprint stayed on after switching toggle back to hold; the tuning number box showed two decimals for a row stepped by 0.005; a strike whose clip could not play left the upper body on the animation; and a gamepad button could be rebound to a stick direction already used for Move or Look. The automation suite went from 145 to 150 tests.

In the release script, `promoted` now refuses to run off `main`, a failed ledger push or version bump commit is undone so the command can be run again, the test stand-in for steamcmd is refused outside the test harness, and the gates run `uv` with `--locked` as the hooks and CI do. CI now scans commit messages for secrets. The release suite went from 141 to 154 tests.

In the tooling, the secrets scanner now reads PNG text stored after the pixel data, flags armored PGP private keys and 17-digit SteamIDs, and honours its allow marker only in fixture paths matched from the repository root. `og session end` no longer drops the first letter of the first unstaged path, and the site escapes ledger cells in the builds page and no longer fails on a decision link in the README or a link to a file that is not a page. The git hooks have tests now.

The docs were checked against the code and brought in line: who runs uploads and records promotions (decisions 0014 and 0024), the release gates and exit codes, the pause screen's tabs and settings rows, the play-test scenarios and the tool list.

Left for the owner: the dependency advisory check was not run; a few release-process questions (what `promoted` should check on `main`, the `-SkipPackage` path); and some game findings that were not reproduced or are rule decisions, such as whether walking into a downed dummy should count as a hit. No decision was opened or closed. Next comes a development upload of this build.

## Changes

- 1130382 docs: who runs uploads and records a promotion, and what exit 40 means
- 1a1d3f4 docs: release skills match release.ps1
- 69e70c6 fix: scan PNG text chunks stored after the image data
- fc51e34 test: the malformed retired date check passed on any capture failure
- 8871b2b docs: TOOLS.md matches the tools as they are
- 0aefe35 docs: pause screen tabs, settings rows, test and play-test steps
- 64956a6 docs: session skill names start's open-session refusal and --replace
- 0d8990e fix: CI scans commit messages for secrets, as the commit-msg hook does
- 2339be9 fix: session end no longer drops the first letter of an unstaged path
- 78079cc fix: builds page only links a compare between two commits
- 47deae0 fix: site build no longer fails on a decision link in the README's build section
- 32ed3d9 fix: the scanner's allow marker only works in the fixture files themselves
- 4c95912 fix: the scanner flags a PGP private key block
- ec11acb fix: the scanner flags a Steam account in its 64-bit form
- 200915f test: run the commit-msg and pre-commit hooks as git runs them
- 78a2b62 fix: site build accepts a link to a repository file that is not a page
- 8688726 fix: the promote checklist kept 'promoted' to the owner's terminal
- 16707de fix: the fake steamcmd could answer for Steam outside the test harness
- 01fee77 fix: promoted on another branch pushed that branch to main
- ad7c1b6 fix: a failed ledger push left promoted half-recorded
- e5c500d fix: a bump commit that failed left the bumped ini in the tree
- 8830066 fix: the release gates ran uv without --locked
- 5f54776 test: cover -Notes in the VDF, a GitHub failure and repeated promoted
- 1470d9f docs: release.ps1 header said the environment wins over .env
- c50622e Merge branch 'constellation/audit-this-repo-for-real-reproducible-problems/tooling' into constellation/audit-this-repo-for-real-reproducible-problems/landing
- d7c8291 Merge branch 'constellation/audit-this-repo-for-real-reproducible-problems/release' into constellation/audit-this-repo-for-real-reproducible-problems/landing
- 301dd96 docs: release docs follow the merged release.ps1 fixes
- ee23916 docs: site link handling and commit message scans
- 49745d9 fix: a run's stamina settings reach the player's character
- 22f3a13 fix: switching block or sprint from toggle back to hold lets go of it
- c82bdb2 fix: the number box shows steps finer than a hundredth
- 234b687 fix: a strike whose clip cannot play gives the body back
- ca67621 fix: a stick direction cannot be bound while its stick is Move or Look
- 82c06e4 Merge branch 'constellation/audit-this-repo-for-real-reproducible-problems/game' into constellation/audit-this-repo-for-real-reproducible-problems/landing
- 858caae docs: toggle back to hold lets go, stick directions in use are refused
- 09b6e5f docs: README names session 2026-12-02-01

## Decisions touched

- ADR-0014
- ADR-0024

## Captures

![char-front](media/2026-12-02-01/char-front.webp)
![char-side](media/2026-12-02-01/char-side.webp)
![char-three-quarter](media/2026-12-02-01/char-three-quarter.webp)
![fp-owner-ahead](media/2026-12-02-01/fp-owner-ahead.webp)
![fp-owner-look-down](media/2026-12-02-01/fp-owner-look-down.webp)
![fp-owner-pitch-60](media/2026-12-02-01/fp-owner-pitch-60.webp)
![gym-lane](media/2026-12-02-01/gym-lane.webp)
![gym-ledges](media/2026-12-02-01/gym-ledges.webp)
![gym-overview](media/2026-12-02-01/gym-overview.webp)
![gym-physics-boxes](media/2026-12-02-01/gym-physics-boxes.webp)
![gym-ragdoll](media/2026-12-02-01/gym-ragdoll.webp)
![gym-ramps](media/2026-12-02-01/gym-ramps.webp)
![gym-stairs-gaps](media/2026-12-02-01/gym-stairs-gaps.webp)
![plane-overview](media/2026-12-02-01/plane-overview.webp)
![stage-closeup](media/2026-12-02-01/stage-closeup.webp)
![stage-overview](media/2026-12-02-01/stage-overview.webp)
![tp-owner-front](media/2026-12-02-01/tp-owner-front.webp)
![tp-owner-shoulder](media/2026-12-02-01/tp-owner-shoulder.webp)

## Clip

_No clip._

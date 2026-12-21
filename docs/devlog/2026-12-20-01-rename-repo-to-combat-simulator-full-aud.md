---
id: 2026-12-20-01
date: 2026-12-20
goal: "Rename repo to Combat-Simulator, full audit, polish existing systems and site, then plan the full game"
start_sha: 7879a1f14aa2a98049c85bc5edd68f9aaa1ec369
end_sha: febb97f9eb3b5ef901bd9d28a9be4395a1392d7d
decisions: [ADR-0032, OD-032, OD-031, OD-033]
cameras: [char-front, char-side, char-three-quarter, fp-owner-ahead, fp-owner-look-down, fp-owner-pitch-60, gym-lane, gym-ledges, gym-overview, gym-physics-boxes, gym-ragdoll, gym-ramps, gym-stairs-gaps, plane-overview, stage-closeup, stage-overview, tp-owner-front, tp-owner-shoulder]
clip: null
---

# 2026-12-20-01: Rename repo to Combat-Simulator, full audit, polish existing systems and site, then plan the full game

## Narrative

The repository was renamed to Combat-Simulator; the site moved to tmhsdigital.github.io/Combat-Simulator (the old address does not redirect). A full audit across the C++, tools, CI, config, docs, site and the running game filed 66 issues (#157 to #222); nothing sensitive turned up. Then the fixes: the results no longer reopen after Resume, the guard, stance and dodge caps now hold while crouched, the weapon menu refuses changes mid-strike or while down, run history tells line spacings apart, Settings gained a Graphics group (quality, window mode, vertical sync, frame rate limit), and the game window has its title, icon and company. On the tooling side, Dependabot pull requests can pass the checks again, compressed .blend files are scanned (which found and removed a home folder path in the base character file), .env is read one way by every script, and the captures and docs gates refuse stale or false evidence. The site got a facelift: the home page leads with what the game is, with six feature cards, small thumbnails and a phone layout that shows the game. Build 0.1.36 was recorded live on the default branch and 0.1.37 went to development.

The owner chose the full game's direction (decisions 0032 to 0034): challenges with medals that unlock a sandbox, built foundation first (content as data), then the front end and feel, arenas, opponents and the arsenal, toward an Early Access-ready slice; screens start from mockups approved in one batch, and fighters keep one body and wear period cosmetics. The design is written and waits for the owner's approval before the build plan. Late in the session, captures were moved off screen after a capture window kept taking focus; every launcher now renders off screen (CLAUDE.md rule 10).

## Changes

- ffa2d8c Rename the repo to Combat-Simulator
- a2deb09 Allow GitHub's support address in the secrets scan so Dependabot PRs can pass
- 65c902b Scan the content of compressed .blend files, and save the base character without UI data
- 7e71826 Read .env one way everywhere, so an inherited STEAM_APPID cannot win
- 2977e23 Let a slow third-party host warn instead of failing the links check
- 77af83b Refuse a --capture-dir that cannot stand for the current build
- 3dd8212 Ask the README to name the newest build live on development, not the newest upload
- 219b233 Do not reopen the results after Resume when a run is ended from the pause screen
- ef8c631 Keep capture runs from pausing when their window loses focus
- 67f548d Apply the stance, guard and dodge speed caps while crouched
- c5619d5 Name a line's dummy spacing in the setup the run history ranks by
- 1272920 Refuse weapon menu changes mid-strike, down or getting up
- cafced2 Log a refused pause under the game's own category
- 65035f0 Give the packaged game its title, icon, company and copyright
- 5b605ec Add a Graphics group to Settings: quality, window mode, vsync, frame rate limit
- 2ff07fd Never write over a settings file from a newer build
- 7ed7dad Expect the newer-settings warning as a warning in its test
- b994baf Site: small sized thumbnails, lazy images and readable camera names
- af20a83 Site: title milestone pages by their heading, with a description
- c2245ae Site: no sideways scrollbar from the full-bleed hero; label open-question cells
- 43d1082 Site facelift: lead with what the game is, stack the hero on phones
- d6f46f9 TOOLS.md: list the weaponmenu and logcheck play-tests and every CMU take fetched
- b10483d Docs: the Graphics settings group, and this session's devlog in the README
- 74b24f4 Fix the build: rename the settings choice-row helper
- c6f87a9 Do not count a broken guard as a hit under the guard
- 0e45968 CSCharacter plugin docs: weapons, bruising, two guards and the captured clips
- d6ab254 Decision 0032: the first build-out is challenges that unlock a sandbox, built foundation first
- a6355f2 README: decision 0032 is the latest block
- 998d795 Test a broken guard with a weaker guard tuning
- 5a996ba Decisions 0033 and 0034: screens from approved mockups; period cosmetics on one body
- 1349333 docs: record Steam build 0.1.36 live on default
- a964d37 README: build 0.1.36 is live on the default branch
- 3548dee chore: release 0.1.37
- 5d8260a docs: record Steam build 0.1.37 (BuildID 27558503)
- a756135 CLAUDE.md: never open a visible window or take focus; headless and off-screen only
- febb97f Captures, the release start check and play-tests run off screen only

## Decisions touched

- ADR-0032
- OD-032
- OD-031
- OD-033

## Checked in the game

Play-test `20261220-181134-all`: Played to the end. Checks: 141 of 141 passed. Log: 44 distinct error, ensure or game warning line(s), 0 not allowed (tools/ue/playtest-log-allow.txt).

## Captures

![char-front](media/2026-12-20-01/char-front.webp)
![char-side](media/2026-12-20-01/char-side.webp)
![char-three-quarter](media/2026-12-20-01/char-three-quarter.webp)
![fp-owner-ahead](media/2026-12-20-01/fp-owner-ahead.webp)
![fp-owner-look-down](media/2026-12-20-01/fp-owner-look-down.webp)
![fp-owner-pitch-60](media/2026-12-20-01/fp-owner-pitch-60.webp)
![gym-lane](media/2026-12-20-01/gym-lane.webp)
![gym-ledges](media/2026-12-20-01/gym-ledges.webp)
![gym-overview](media/2026-12-20-01/gym-overview.webp)
![gym-physics-boxes](media/2026-12-20-01/gym-physics-boxes.webp)
![gym-ragdoll](media/2026-12-20-01/gym-ragdoll.webp)
![gym-ramps](media/2026-12-20-01/gym-ramps.webp)
![gym-stairs-gaps](media/2026-12-20-01/gym-stairs-gaps.webp)
![plane-overview](media/2026-12-20-01/plane-overview.webp)
![stage-closeup](media/2026-12-20-01/stage-closeup.webp)
![stage-overview](media/2026-12-20-01/stage-overview.webp)
![tp-owner-front](media/2026-12-20-01/tp-owner-front.webp)
![tp-owner-shoulder](media/2026-12-20-01/tp-owner-shoulder.webp)

## Clip

_No clip._

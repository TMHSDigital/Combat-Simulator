---
id: 2026-12-20-02
date: 2026-12-20
goal: "Build-out Phase 0: content as data, player profile, front-end plumbing and the Phase 1 mockups (decision 0032)"
start_sha: 9fe869c1ecda2becd975f7641db55ac47baa2b7a
end_sha: 69416b6fc76f1c4e484194548bc1f8421a7a0115
decisions: [ADR-0032, ADR-0034, ADR-0033]
cameras: [char-front, char-side, char-three-quarter, fp-owner-ahead, fp-owner-look-down, fp-owner-pitch-60, gym-lane, gym-ledges, gym-overview, gym-physics-boxes, gym-ragdoll, gym-ramps, gym-stairs-gaps, plane-overview, stage-closeup, stage-overview, tp-owner-front, tp-owner-shoulder]
clip: null
---

# 2026-12-20-02: Build-out Phase 0: content as data, player profile, front-end plumbing and the Phase 1 mockups (decision 0032)

## Narrative

<!-- narrative -->

## Changes

- 3639c67 Turn off Dependabot version updates
- 1bbffab Weapons are data assets read through a content registry (decision 0032)
- 0c86f87 Strike moves and opponent styles are data assets; the opponent fights in any character
- 733da04 Give a cold play-test start 900 s, and never leave the game running when it fails
- d86882a Attack tests settle on game time, time out on the wall clock
- d16f7b7 Arenas are data; run setups save weapons by id and history ranks by a stable key
- 04301f0 Weapon run-setup test: setups are version 3 now
- fdde3c8 Looks: a cosmetic set worn over the one body, never touching combat (decision 0034)
- 6636593 Challenges, medals and a player profile (decision 0032)
- 663b307 Decide what a hit does apart from the physics that carries it out
- 613fee2 Front-end routes and the shared screen style
- 87e8953 Docs: content as data, the profile, hit resolution and looks; this session in the README
- 1ef661f Broken content can no longer pass unseen
- 23365be Docs: the content checks now fail play-tests and the release start check
- c1833a7 chore: release 0.1.38
- 69416b6 docs: record Steam build 0.1.38 (BuildID 27564054)

## Decisions touched

- ADR-0032
- ADR-0034
- ADR-0033

## Checked in the game

Captures of the current build, taken as the session ended.

## Captures

![char-front](media/2026-12-20-02/char-front.webp)
![char-side](media/2026-12-20-02/char-side.webp)
![char-three-quarter](media/2026-12-20-02/char-three-quarter.webp)
![fp-owner-ahead](media/2026-12-20-02/fp-owner-ahead.webp)
![fp-owner-look-down](media/2026-12-20-02/fp-owner-look-down.webp)
![fp-owner-pitch-60](media/2026-12-20-02/fp-owner-pitch-60.webp)
![gym-lane](media/2026-12-20-02/gym-lane.webp)
![gym-ledges](media/2026-12-20-02/gym-ledges.webp)
![gym-overview](media/2026-12-20-02/gym-overview.webp)
![gym-physics-boxes](media/2026-12-20-02/gym-physics-boxes.webp)
![gym-ragdoll](media/2026-12-20-02/gym-ragdoll.webp)
![gym-ramps](media/2026-12-20-02/gym-ramps.webp)
![gym-stairs-gaps](media/2026-12-20-02/gym-stairs-gaps.webp)
![plane-overview](media/2026-12-20-02/plane-overview.webp)
![stage-closeup](media/2026-12-20-02/stage-closeup.webp)
![stage-overview](media/2026-12-20-02/stage-overview.webp)
![tp-owner-front](media/2026-12-20-02/tp-owner-front.webp)
![tp-owner-shoulder](media/2026-12-20-02/tp-owner-shoulder.webp)

## Clip

_No clip._

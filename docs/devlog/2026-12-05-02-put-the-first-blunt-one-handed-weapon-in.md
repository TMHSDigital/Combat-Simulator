---
id: 2026-12-05-02
date: 2026-12-05
goal: "Put the first blunt one-handed weapon into the game (decision 0028)"
start_sha: bfc971bdcd0a5b79032dca4333a196a3c20ba708
end_sha: 4edd563d635f347671405bafaea146d86c7afc6c
decisions: [ADR-0029, OD-028, ADR-0028]
cameras: [char-front, char-side, char-three-quarter, fp-owner-ahead, fp-owner-look-down, fp-owner-pitch-60, gym-lane, gym-ledges, gym-overview, gym-physics-boxes, gym-ragdoll, gym-ramps, gym-stairs-gaps, plane-overview, stage-closeup, stage-overview, tp-owner-front, tp-owner-shoulder]
clip: null
---

# 2026-12-05-02: Put the first blunt one-handed weapon into the game (decision 0028)

## Narrative

Weapons are in the game. Decision 0029 settles how a fighter gets one: the Run tab hands it out, E draws it from the right hip or puts it away, and E also picks up a weapon lying in reach in front, while G (or holding E) drops it. A weapon never comes loose on its own, even on a knockdown. The six blunt weapons from the CC0 pack were exported with their pivot at the grip and brought into Unreal. Their two swings, a level forehand and the backhand after it, were cut from CMU motion-captured swordplay and played twice as fast. The capture's hand markers held the pipe straight up, so the weapon is aimed along the swing instead. The owner looked at the swings before anything was built on them. With a weapon in hand the attack key swings, the whole weapon past the fist can hit, and its hits land harder than a punch through the same rules for staggering, knockdowns, the guard and bruising. A fighting dummy given a weapon swings where it used to jab. The movement gym has all six weapons beside the start. An independent review found that the exported weapon files recorded a temp path naming the account and that a packaged build would not have contained the weapon meshes. Both were fixed before anything was pushed, and the secrets scan now catches such paths. Build 0.1.27 is on the development branch. Next is tuning: one pipe forehand currently throws a dummy through the air, which is far too strong, and a few smaller issues from the review remain (holding the weapon key through a swing, pausing with E held, armed dummies still hooking with the weapon hand).

## Changes

- 0c376e9 docs: decision 0029, how weapons are held, gained and swung (OD-028)
- dfc859b assets: export and import the six blunt weapons (decision 0028)
- 5f7b78f art: build weapon swings from CMU swordplay (decision 0029)
- bcd78db art: weapon forehand and backhand swings from CMU swordplay (decision 0029)
- ab5f6b3 feat: weapon data, weapon actor and holding a weapon (decision 0029)
- 7e20920 feat: weapon swings and weapon hits (decision 0029)
- 2551480 feat: weapon and drop keys (decision 0029)
- 0d45d24 feat: weapons in the run setup (decision 0029)
- d505a73 feat: an armed opponent swings its weapon (decision 0029)
- fd23352 feat: weapon rack in the gym and a weapon play-test scenario (decision 0029)
- c7ede0d docs: weapons in the README, systems map, workflows and tools; always cook the weapons
- a069e9f fix: keep account names out of exported assets
- ea8b363 docs: the home-path secrets rule in TOOLS; tidy a test import
- 242f4d4 chore: release 0.1.27
- 4edd563 docs: record Steam build 0.1.27 (BuildID 27170849)

## Decisions touched

- ADR-0029
- OD-028
- ADR-0028

## Captures

![char-front](media/2026-12-05-02/char-front.webp)
![char-side](media/2026-12-05-02/char-side.webp)
![char-three-quarter](media/2026-12-05-02/char-three-quarter.webp)
![fp-owner-ahead](media/2026-12-05-02/fp-owner-ahead.webp)
![fp-owner-look-down](media/2026-12-05-02/fp-owner-look-down.webp)
![fp-owner-pitch-60](media/2026-12-05-02/fp-owner-pitch-60.webp)
![gym-lane](media/2026-12-05-02/gym-lane.webp)
![gym-ledges](media/2026-12-05-02/gym-ledges.webp)
![gym-overview](media/2026-12-05-02/gym-overview.webp)
![gym-physics-boxes](media/2026-12-05-02/gym-physics-boxes.webp)
![gym-ragdoll](media/2026-12-05-02/gym-ragdoll.webp)
![gym-ramps](media/2026-12-05-02/gym-ramps.webp)
![gym-stairs-gaps](media/2026-12-05-02/gym-stairs-gaps.webp)
![plane-overview](media/2026-12-05-02/plane-overview.webp)
![stage-closeup](media/2026-12-05-02/stage-closeup.webp)
![stage-overview](media/2026-12-05-02/stage-overview.webp)
![tp-owner-front](media/2026-12-05-02/tp-owner-front.webp)
![tp-owner-shoulder](media/2026-12-05-02/tp-owner-shoulder.webp)

## Clip

_No clip._

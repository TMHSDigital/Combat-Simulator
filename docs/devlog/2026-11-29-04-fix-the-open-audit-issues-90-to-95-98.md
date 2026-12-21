---
id: 2026-11-29-04
date: 2026-11-29
goal: "Fix the open audit issues (#90 to #95, #98)"
start_sha: 38a79df61ece40f53bcf3a9788e39da984f1c225
end_sha: 8ee5277e13b616012590dc7ed21fd5949e9f6394
decisions: []
cameras: [char-front, char-side, char-three-quarter, fp-owner-ahead, fp-owner-look-down, fp-owner-pitch-60, gym-lane, gym-ledges, gym-overview, gym-physics-boxes, gym-ragdoll, gym-ramps, gym-stairs-gaps, plane-overview, stage-closeup, stage-overview, tp-owner-front, tp-owner-shoulder]
clip: null
---

# 2026-11-29-04: Fix the open audit issues (#90 to #95, #98)

## Narrative

A strike pressed while another is still under way is now kept and thrown as soon as the first can be cut short, so a one-two pressed a little early lands as a one-two (#91). The window is 0.4 s from the press, because every punch can only be cut short about 0.35 s after it starts. Block and sprint can each be set to hold or toggle in a new Controls group of the settings (#92); a toggled guard drops when it has to and stays down until pressed again. A Hit pause setting turns the freeze on landed hits down or off (#95). The run history now keeps lines this build cannot read instead of deleting them (#93). A strike that falls back from its clip to the old procedural path now logs a warning, and a test checks that every move's clip loads and plays (#90, steps 1 and 2; whether the fallback stays is the owner's call). The kick text no longer says the leg is simulated (#94). The fp-look-down camera, which sat inside the realistic head, is retired in favour of fp-owner-look-down, and captures and the gallery skip it from now on (#98). A movement test that read a freed object and once blocked the release gate is fixed (#99). Build 0.1.25 is on the development branch. Next: a play-test of the buffer and the toggles, which no one has tried by hand yet, and the decision on the procedural strike (#90).

## Changes

- 3a95c4f fix: run history keeps lines it cannot read (#93)
- 999a73a docs: the clip kick does not simulate the leg (#94)
- f5c8380 fix: warn when a strike falls back to the procedural path (#90)
- 1ede7ea fix: retire the fp-look-down camera (#98)
- 79838cf feat: Hit pause setting scales the hit-stop (#95)
- 050762b feat: keep a strike pressed during the current one (#91)
- f060b9b feat: hold or toggle for block and sprint (#92)
- 6e5bfed docs: README status for session 2026-11-29-04
- a1750db test: keep the landing probe alive in the landing test (#99)
- 663afd5 chore: release 0.1.25
- 8ee5277 docs: record Steam build 0.1.25 (BuildID 27017565)

## Decisions touched

_None._

## Captures

![char-front](media/2026-11-29-04/char-front.webp)
![char-side](media/2026-11-29-04/char-side.webp)
![char-three-quarter](media/2026-11-29-04/char-three-quarter.webp)
![fp-owner-ahead](media/2026-11-29-04/fp-owner-ahead.webp)
![fp-owner-look-down](media/2026-11-29-04/fp-owner-look-down.webp)
![fp-owner-pitch-60](media/2026-11-29-04/fp-owner-pitch-60.webp)
![gym-lane](media/2026-11-29-04/gym-lane.webp)
![gym-ledges](media/2026-11-29-04/gym-ledges.webp)
![gym-overview](media/2026-11-29-04/gym-overview.webp)
![gym-physics-boxes](media/2026-11-29-04/gym-physics-boxes.webp)
![gym-ragdoll](media/2026-11-29-04/gym-ragdoll.webp)
![gym-ramps](media/2026-11-29-04/gym-ramps.webp)
![gym-stairs-gaps](media/2026-11-29-04/gym-stairs-gaps.webp)
![plane-overview](media/2026-11-29-04/plane-overview.webp)
![stage-closeup](media/2026-11-29-04/stage-closeup.webp)
![stage-overview](media/2026-11-29-04/stage-overview.webp)
![tp-owner-front](media/2026-11-29-04/tp-owner-front.webp)
![tp-owner-shoulder](media/2026-11-29-04/tp-owner-shoulder.webp)

## Clip

_No clip._

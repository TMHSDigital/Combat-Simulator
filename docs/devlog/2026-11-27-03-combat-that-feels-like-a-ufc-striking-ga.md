---
id: 2026-11-27-03
date: 2026-11-27
goal: "Combat that feels like a UFC striking game: authored strikes, physics hit reactions and hit feedback"
start_sha: c84520b994e435b57ea67c46f23db5725f77720c
end_sha: c903c235d937254a766b03f9426315b0b1d7c6e7
decisions: [ADR-0025, OD-024]
cameras: []
clip: null
---

# 2026-11-27-03: Combat that feels like a UFC striking game: authored strikes, physics hit reactions and hit feedback

## Narrative

Combat now aims at the feel of a UFC-style striking game, without grappling or clinching. The owner chose authored strikes with physics only for the hit reaction (decision 0025), replacing the fist that was pushed at the target by the physics engine. The stance and the strikes (a jab, a cross, both hooks and a rear push kick) are keyframed by a Blender script on the character's own rig, with fists, a hip turn, a heel pivot and a chin tuck, and exported through the export skill, whose animation export is now verified. In the game a strike plays its clip while the upper body shows it over the simulation; the fist is swept along the animated path and hits at the move's tuned speed, a clean head shot snaps the head back, a strike thrown out of reach steps in first, and a new hit breaks a strike off. Fighters hold an orthodox guard on an upper-body layer while they move. Hits are heard (CC0 impact sounds from Kenney, heavier for bigger hits and dull on the guard), shake the camera and freeze the world for a moment sized by the hit. With the clips every punch case lands, the point-blank one too (#76 fixed); all 133 tests and every play-test check pass, and build 0.1.15 is on the development branch. Next: motion capture boxing in place of the keyframed clips, footwork in the stance so the feet do not slide on a moving strike, a blocking animation, and gloves.

## Changes

- 8755c4e docs: decision 0025, strikes are authored motion with physics hit reactions (OD-024)
- 9a8f7af feat: authored strikes, a fighting guard and hit feedback (decision 0025)
- 34d0ff3 chore: release 0.1.14
- 2a32bc1 docs: record Steam build 0.1.14 (BuildID 26984743)
- b04c6c7 fix: a strike out of reach gives the step in more time
- 22f04d7 chore: release 0.1.15
- 10c0eaa docs: record Steam build 0.1.15 (BuildID 26985032)
- c903c23 docs: README points at session 2026-11-27-03

## Decisions touched

- ADR-0025
- OD-024

## Captures

_No captures._

## Clip

_No clip._

---
id: 2026-11-28-01
date: 2026-11-28
goal: "Fix the flaky gym box check (#78), then refine combat animations"
start_sha: af96b18c7d1e4f861f924772b2f3cdad6eda0f55
end_sha: c5359c2a788e6f17b919135e18c01f7473b56e18
decisions: [ADR-0023]
cameras: []
clip: null
---

# 2026-11-28-01: Fix the flaky gym box check (#78), then refine combat animations

## Narrative

The flaky gym box check (#78) had two causes. The box step put the player back on the old lane after the lane had placed it, so the run only grazed the box. And the character pushed props with the engine's flat force, which is tuned for heavy props and threw the 10 to 40 kg gym boxes 5 to 12 m. The push is now per kilogram, a new check fails if a box is thrown more than 5 m, and ten gym runs in a row passed with the boxes shoved about 2 m. Making the animated legs ignore props was tried first. It changed nothing, because the capsule was doing the throwing, so it was reverted.

The jab and the cross are now motion-captured, the first clips from the CMU database under decision 0023. A new script cuts single strikes out of two boxers' takes. The strike builder adds their motion onto the game's own guard: the turn and travel are limited per strike, the fist is steered onto the strike's target along its path, and the motion fades back to the guard. The captured jab shifts the weight into the punch, and the cross turns the hips and pivots the rear heel. The CMU terms are now allowed by name in the asset policy, and the lab's acknowledgement is in the credits. The longer captured recovery made the one-two drop its second press, so a new strike can now cut the last one's recovery short, the usual combination rule. The hooks stay keyframed for now: the captured cuts roll the torso so far that the fist only reaches with a straight arm (#79). Fighters stay bare-handed, as the owner asked; no gloves until weapons. Build 0.1.19 is on the development branch. Next comes the hooks from capture, with limits on the lean, and then capture for the stance and the footwork.

## Changes

- f5ac264 fix: walking into a light prop shoves it instead of throwing it (#78)
- 25c4fcd feat: a new strike cuts the last one's recovery short
- e6a57c7 feat: motion-captured jab and cross from CMU boxing takes (decision 0023)
- e5ebb73 chore: release 0.1.19
- e71a101 docs: record Steam build 0.1.19 (BuildID 26995299)
- c5359c2 docs: README status for session 2026-11-28-01

## Decisions touched

- ADR-0023

## Captures

_No captures._

## Clip

_No clip._

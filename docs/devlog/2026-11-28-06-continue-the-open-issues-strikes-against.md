---
id: 2026-11-28-06
date: 2026-11-28
goal: "Continue the open issues: strikes against a crouched player (#88), then #50 and the rest"
start_sha: 203007f3e95d6434e757c549ff1ab2283ea6737f
end_sha: b9fd8a22e898e205328be18d8273b4ae76ed60c4
decisions: []
cameras: []
clip: null
---

# 2026-11-28-06: Continue the open issues: strikes against a crouched player (#88), then #50 and the rest

## Narrative

A crouched player is no longer a free dodge (#88). The strike target finder used chest heights to tell another floor apart, and a crouched chest fell outside its limit, so the opponent's strikes had no target and no step-in. It now compares feet. The punches still passed over a crouched player, because they are authored at standing height, so the opponent now kicks a crouched target instead. In the fight test, both kicks against a crouched body guard landed, reduced by the guard. Before, all three strikes missed by about 80 cm. The rest of #50 is done except two small leftovers. The release script's upload is now gate, build and record steps, and the two map scripts share one set of helpers and one lighting rig, checked by comparing captures before and after. For #49, a new test measures 30 fighters standing, staggered and ragdolled. A stagger now writes only the struck motors, and a ragdoll looks for a fallback stand spot far less often. The gains are small, and the measurement showed the biggest cost is elsewhere: every character's nearby-body overlap, which needs its own design. Build 0.1.22 is on the development branch. Next: the tracking cost (#49), and the tuning regroup (#34) as its own change.

## Changes

- a619e78 Split the release upload into gate, build and record steps (#50)
- 3b1606d Kick a crouched player, and find a crouched target at all (#88)
- 035c5d4 Share the map scripts' helpers and lighting rig in cs_editor.py (#50)
- 422196c Write only struck motors in a stagger; throttle the ragdoll stand search (#49)
- 2620ffb chore: release 0.1.22
- d6a75ae docs: record Steam build 0.1.22 (BuildID 26999733)
- b9fd8a2 docs: README status for session 2026-11-28-06

## Decisions touched

_None._

## Captures

_No captures._

## Clip

_No clip._

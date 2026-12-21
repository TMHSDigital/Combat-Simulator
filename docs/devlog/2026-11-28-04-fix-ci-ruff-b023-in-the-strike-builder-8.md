---
id: 2026-11-28-04
date: 2026-11-28
goal: "Fix CI: ruff B023 in the strike builder (#86)"
start_sha: e0f07636371942ffa2abe5003028d9832a424e15
end_sha: fba792ede8ad32cece6f6970478d206bda2054c7
decisions: []
cameras: []
clip: null
---

# 2026-11-28-04: Fix CI: ruff B023 in the strike builder (#86)

## Narrative

CI on main is green again after ten red pushes (#86). The last cause was ruff's B023 in the strike builder: a nested helper in the motion capture path read two loop variables by closure. They are now bound as default arguments. A full scratch build of the strikes gives a table identical to the committed one, keyed-pose digests included, so no clip changed. The other cause, the README Steam sentence, was fixed in the previous session. No game behaviour changed, so there was no development upload. Next: the high guard decision (#80).

## Changes

- 1f77b27 Bind loop values in the mocap pose helper to clear ruff B023 (#86)
- fba792e docs: README status for session 2026-11-28-04

## Decisions touched

_None._

## Captures

_No captures._

## Clip

_No clip._

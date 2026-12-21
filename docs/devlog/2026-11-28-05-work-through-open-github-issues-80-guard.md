---
id: 2026-11-28-05
date: 2026-11-28
goal: "Work through open GitHub issues (#80 guards, #60 Escape, and the rest)"
start_sha: fae53625ec4d50fb25a052583adc1f87eb5d9029
end_sha: 2782fb287f99fa6f64f03433c36aa78f1879f02b
decisions: [ADR-0026, OD-025]
cameras: []
clip: null
---

# 2026-11-28-05: Work through open GitHub issues (#80 guards, #60 Escape, and the rest)

## Narrative

A pass over the open issues, built around the owner's guard decision (0026). The block held standing is now the high guard and held crouched is the body guard. Each blocks hits at its own height, split at the upper chest, and takes a falling share of hits at the other height, which land. A body kick through a high guard now lands, as #80 asked. Building it showed that the opponent's punches meet the forearms of a high guard, so it still blocks them. It also showed that a crouched player is mostly missed altogether, because strikes are not steered down to a crouched target; that is filed as #88. On the pause screen, Escape in a number box now drops the typed text before it closes anything, and the Tuning tab rebuilds when its character is replaced (#60). A ball thrown from point-blank range now hits with the speed it was thrown at (#61). The strike importer no longer logs a harmless bind-pose warning per clip (#85), and the punch test passed ten runs in a row (#71). On the tooling side (#50), the release script's upload modes live in one table, and both copies of the setup-checklist rule are checked against one fixture. Build 0.1.21 is on the development branch. Next: #88 (strikes against a crouched player), and the owner's play-test of the guards.

## Changes

- 25b0c01 Decide two guards, high and body (ADR-0026, OD-025)
- 254f61f Share the decision label lookup and the checklist fixture (#50)
- f829b64 Two guards: block covers only its own height (#80, ADR-0026)
- dcecab0 Escape in a number box cancels the edit; rebuild a stale Tuning tab (#60)
- 2899963 Seed nearby velocity when a ball is thrown point-blank (#61)
- 6944d9e Leave out the bind-pose warning on strike imports (#85)
- b673b24 docs: README names decision 0026
- 13d4186 Put the release upload modes in one table (#50)
- cd83180 chore: release 0.1.21
- d9535a5 docs: record Steam build 0.1.21 (BuildID 26998765)
- 2782fb2 docs: README status for session 2026-11-28-05

## Decisions touched

- ADR-0026
- OD-025

## Captures

_No captures._

## Clip

_No clip._

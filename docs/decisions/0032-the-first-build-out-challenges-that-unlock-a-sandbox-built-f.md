# 0032: The first build-out: challenges that unlock a sandbox, built foundation first

Status: Accepted
Date: 2026-12-20
Issue: [#223](https://github.com/TMHSDigital/Combat-Simulator/issues/223)
Supersedes: none

## Context

What does the full game become in its first build-out, and in what order is it built?

The prototype has systems but no game around them: no title screen, one grey plane, one scripted opponent and closed C++ tables for weapons, moves and run options. Without a direction every next block is picked one at a time and content keeps costing C++ edits.

## Decision

A new player starts with a ladder of hand-made challenges with goals and medals; medals unlock content, and everything unlocked stays available in the free sandbox, which is the run builder grown up. The build-out covers, in this order, the front end and feel, arenas, opponents and the arsenal, and aims at an Early Access-ready slice. It starts with a foundation: weapons, moves, opponent styles, arenas and challenges become data the game reads, with the front-end shell, before content is added.

## Consequences

- The game needs a front end it does not have: a title screen and a start flow into the challenges or the sandbox, plus a first-run guide. The pause screen stays the in-run menu.
- Challenges are runs with a fixed setup, a goal and medal thresholds. The run director, run setup and run history (decision 0016) become their base, so a challenge and a sandbox run share one code path.
- Unlocks need a small saved profile per machine (medals earned, content unlocked). There is no XP economy to balance; nothing is lost on failure (instant retry stays).
- The first weeks go to foundation work with little new on screen: weapons, strike moves, opponent styles, arenas and challenges move from C++ tables to data assets (audit issues #176, #177, #181). After that, an arena, an opponent style or a weapon is mostly data and art, and the data shape is the one mods would use later (OD-003 is still open).
- Early Access-ready is a quality bar, not a date: publishing stays the owner's call, and the store page is not published.
- Costs: the foundation delays visible content; every new kind of content needs its own data type, validation and tests; the challenge ladder needs hand-made design and tuning.

## Alternatives

- Sandbox builder first, with hand-made scenarios as presets: closest to the runs that exist, but gives a new player no direction. Rejected for the first hour; the sandbox stays, reached through the challenges.
- A career fighter built up over many fights: most structure, but needs records, ranks and gear systems before any of the four content areas. Rejected.
- Everything open from the start: simplest, but leaves the challenges without a reward. An XP and unlock tree: most long-term pull, most balancing. Deciding later: risked building the content around no progression at all. Medals from challenges were chosen as the smallest model that gives the ladder a purpose.
- Content first on the current code, refactoring later: soonest visible progress, but every arena, opponent and weapon would add to the closed tables the audit flagged. A vertical slice through all four areas: proves the loop early, but builds the foundation only where the slice needs it and leaves the rest closed. Both rejected for the foundation-first order.

## Links

- Issue: [#223](https://github.com/TMHSDigital/Combat-Simulator/issues/223)
- Open decision: OD-032
- Related: decision 0016 (simulation runs), OD-003 (modding technology), audit issues #157, #158, #176, #177, #181

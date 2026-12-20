# 0034: Every fighter keeps the one body and wears period cosmetic sets

Status: Accepted
Date: 2026-12-20
Issue: [#224](https://github.com/TMHSDigital/Combat-Simulator/issues/224)
Supersedes: none

## Context

How do opponents look different from each other and from the player?

There is one realistic fighter body. Opponent styles that differ only in behaviour are hard to read in a fight, and new bodies per style would be the biggest art task of the build-out.

## Decision

Opponents, and later the player, keep the one realistic body (decision 0022) and wear cosmetic sets that show fighters from different civilizations and times, for example Roman or Greek, made as original, historically inspired clothing. A look is separate from a behaviour style, so any style can wear any look. Cosmetics never change combat: the body, its physics and its hit detection stay the base character's, and hands stay bare.

## Consequences

- A new data type for looks (a cosmetic set: era, pieces worn, tints) sits beside the opponent style; challenges fix both, the sandbox lets the player mix them, and looks are unlock rewards.
- Pieces are made for the one skeleton and follow the body; no new physics assets or retargeted moves are needed, and bruising (decision 0027) still shows on the skin that is visible.
- Periods are a first step toward runs set in different eras; the first arenas are still present-day places, so an era-themed arena is the natural next addition.
- Costs: modelling or sourcing clothing pieces that fit one body and deform with it, and checking each look against clipping in the strikes and falls.
- Every look is an original, historically inspired design, not a copy of any game's or film's costumes.

## Alternatives

- A new body per style (different builds and heights): the most distinct, but each body needs a physics asset, retargeted moves and its own tests; the biggest art task of the build-out. Rejected.
- No visual difference this build-out: least work, but styles would be hard to tell apart in a fight. Rejected.

## Links

- Open decision: OD-033

# 0033: New screens start from clickable mockups the owner approves in one batch

Status: Accepted
Date: 2026-12-20
Issue: [#148](https://github.com/TMHSDigital/Combat-Simulator/issues/148)
Supersedes: none

## Context

Should every new game screen start from a mockup the owner approves before any Slate code is written?

Screens built straight in Slate are only seen by the owner once they exist, so layout and hierarchy problems are found late and fixed in code; the next screens (a title or main menu, new HUD elements) have no agreed look to build or check against.

## Decision

For the first build-out (decision 0032), every new game screen (title, challenge ladder, briefing, results, sandbox builder, HUD, controls guide) starts as a clickable HTML mockup. The owner reviews the mockups of a phase together, once, and approves or marks them up before any Slate code for those screens is written.

## Consequences

- The owner sees every new screen before it exists, and reviews a phase's screens in one sitting instead of one stop per screen.
- Phase 1 of the build-out starts with mockups (static pages that can be clicked through), so its Slate work waits on one review. Changes found in review cost a page edit, not a rebuild.
- The mockups are throwaway: the shipped screens follow them but are written in Slate.
- Costs: a mockup pass before each phase's screens, and a wait for the review.

## Alternatives

- Build the screens straight away and review them in the running game: fastest, but every change found then costs a rebuild. Rejected.
- A mockup and an approval per screen: the most control, but one stop per screen. Rejected for one batched review per phase.

## Links

- Open decision: OD-031

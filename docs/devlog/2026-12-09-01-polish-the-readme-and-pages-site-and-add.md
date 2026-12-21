---
id: 2026-12-09-01
date: 2026-12-09
goal: "Polish the README and Pages site, and add hosted CI"
start_sha: c76f4937072a27b4750fd29959c611fb34603649
end_sha: 60a6268be20d2be60a3c91721c9da44839c7721d
decisions: [ADR-0031]
cameras: []
clip: null
---

# 2026-12-09-01: Polish the README and Pages site, and add hosted CI

## Narrative

The README and the site were checked against the build and the repository, and both are now current. The fight stills on the home page and in the README were from 2026-11-28, before decision 0031 made the kick and the cross full-body captures. They were replaced with frames from a play-test of build 0.1.36 (scenarios moves, weapon and fight; 39 of 40 checks passed, and the one that failed was a frame-time budget on the last segment). The new stills show the kick, the cross, a forehand with the pipe and a punch taken. The home page no longer says walking and running use stand-in clips. Every page now has a 1200 by 630 JPEG social image with its size and alt text, Twitter tags, and an og:url equal to its canonical address. The home page has a real title. The not-found page is kept out of search results and its links work at any depth. The hero frames the fighters clear of the text, and on phones its text stays above 4.5:1 contrast.

On CI, the `checks` workflow had been red on main for 29 runs: `tools/ue/env.ps1` used Join-Path on the default engine drive, which throws on a runner that has no such drive. It now builds those paths with `[IO.Path]::Combine`, and `checks` is green. The tests, `og check`, the decisions check, the relative link check and a Pages build on pull requests were already there. Three things were added. A `links` workflow follows the external links in the README, the docs and the built site (on changes, weekly and by hand). A `verify` job in `pages` confirms the live site serves the build it just deployed. Superseded pull-request runs of `checks` are cancelled. TOOLS and WORKFLOWS describe all three workflows.

Next: the play-test script gave up after 300 s on a cold start while the editor was still loading the map, and only a second run, with warm caches, played. It also left the game running. Both are issue #152.

## Changes

- b03bcfc Fix the Windows CI job: load env.ps1 without the engine drive
- 6071ffe Add a links workflow for the external links of the README, docs and site
- f9ab6af Site: current-build stills, social tags, a not-found page that works at any depth
- cd1e437 docs: the hosted CI and the site in WORKFLOWS and TOOLS
- f6f467f Check the not-found page's root-path links in the site build, not in lychee
- ef4a1d4 Site: frame the hero kick right of the text
- 26dd05a Site: keep the hero text readable on phones
- 60a6268 docs: README names session 2026-12-09-01

## Decisions touched

- ADR-0031

## Checked in the game

_No game or art change this session._

## Captures

_No captures._

## Clip

_No clip._

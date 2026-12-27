# Change log

## 27 December 2026 — Wokwi simulator refresh

- Set the supplied Wokwi project as the primary Project 1 simulator.
- Added the live project link to the root README, Project 1 guides and Windows PowerShell launcher.
- Updated the pin map, component inventory, simulation instructions, manual run guide and presentation/evidence references to describe the Wokwi circuit.
- Updated the CI Arduino compilation step to compile the synchronized Wokwi sketch.
- Kept the primary Arduino implementation and the uploaded Wokwi sketch unchanged because they already match byte-for-byte.
- Kept live simulation results pending; source compilation and diagram validation are not represented as proof of a live Wokwi run.
- Preserved the existing Git history. This refresh is recorded through new commits with their actual creation dates; earlier commits are not backdated or rewritten.

The recorded automated verification snapshot remains the one referenced in `docs/test_results.md`. A new GitHub Actions run is required to verify the changes in this refresh.

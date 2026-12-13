# Precision Analyzer (prototype)

A Geode 6.1.0 / Geometry Dash 2.2091 editor prototype. Click **Scan** near the upper-right of the editor. Each scan is saved locally; scan other levels to build a reference collection. The popup lists the five closest saved scans, excluding the current level. Lower distance means more similar layout statistics, **not** a verified difficulty or precision match. Local levels with the same name and creator share a key; renaming creates a new entry. Scans are saved in Geode's mod data.

## What it actually measures

The scan counts orbs, automatic pads, and hazards, and reports playable-object horizontal span, orb/hazard counts per 100 blocks, and minimum/median horizontal distance between distinct orb X positions. The comparison uses log-scaled differences in span, hazard density, orb density, and median orb spacing. It ignores decoration for span, and does not count pads as clicks. Orb X-spacing is not click timing: orbs may be optional, simultaneous alternatives, unreachable, moved by triggers, or in different sections. A zero span has zero reported density and cannot be used to infer difficulty.

**It does not measure click or release windows, simulate physics, estimate actual difficulty, or connect to public level databases.** This prototype has no preloaded levels; scan copies in your editor to create the local collection. Accurate timing/difficulty comparison would require route-aware physics simulation or recorded attempts, calibrated data, and access to analyzed external level databases. Do not treat these numbers as precision ratings.

## Build

Install the Geode CLI and Geode SDK 6.1.0 configured for a supported GD platform, set `GEODE_SDK`, then run `geode build` in this directory. A platform-specific SDK/toolchain is required; Linux is not a Geode game target. To run the standalone geometry and matching tests without Geode:

```sh
g++ -std=c++20 -Wall -Wextra -pedantic tests/core.cpp src/PrecisionAnalyzer.cpp src/LevelDatabase.cpp -o /tmp/precision-tests
/tmp/precision-tests
```

## Automated Windows build

The included GitHub Actions workflow runs the core tests and attempts to produce a Windows `.geode` artifact when pushed. This workflow has not been run or verified in this environment.

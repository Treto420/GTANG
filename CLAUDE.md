# Rules for agents (and humans) working on GTANG

Read this and [DASHBOARD.md](DASHBOARD.md) at the start of every session.

## The dashboard
- `DASHBOARD.md` is the single shared status board. Keep it true.
- Before starting work: pull `main`, move the task to **In progress** with your owner name and branch. Don't take a task someone else owns.
- When code is done but not tested in the real games: move it to **Needs testing** with a one-line "what PASS looks like".
- Only a human who ran it in GTA + BeamNG moves it to **Done**.
- Update the "Last updated" line. Change only the rows you touch.

## Git
- Never push to `main`. Branch as `<owner>/<short-task>` (e.g. `systemdetonation/f7-menu`) and open a PR.
- One feature per PR. Treto420 merges.
- Pull `main` before editing; if DASHBOARD.md conflicts, keep both sides' rows.

## Code
- GTA side: `source/` (C++, Script Hook V). BeamNG side: `BeamNG/gtabridge` (Lua). Content/tuning lives in the `GTA/*.json` and `.ini` files, not hardcoded.
- Build: `source/build_vs2022.bat` (Windows) or `source/test/build_all.sh` (zig, CI). Run the tests in `source/test` before marking Needs testing.
- Story mode only. GTA V Legacy for now.
- Legal: no decompiled GTA/BeamNG code, no game files or other authors' assets in the repo. MIT; keep credits.

## Tell the humans
Short and plain: what changed, how to install, what PASS looks like, which logs to send if it fails.

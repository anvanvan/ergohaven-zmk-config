---
status: closed
landing: e7a8b6b
---
# Trail: maustaste-endpoint

## Ziel

"bitte starte eine neue Session im ZMK Ergohaven Projekt, um zu schauen, ob der Fehler upstream behoben ist und/oder ob wir das dort fixen können.mappe dort auch die Taste zu BLE."

## Route

- Upstream: config/west.yml → ergohaven-zmk main → zmkfirmware/zmk v0.3.0. zmk_endpoints_clear_current() (v0.3.0) / zmk_endpoint_clear_reports() (main) clears the mouse report but sends only keyboard + consumer to the old endpoint. Not fixed upstream; no issue/PR found (gh search: "mouse endpoint", "mouse button stuck").
- Fix site: no ZMK fork; the config repo becomes a Zephyr module (zephyr/module.yml → ZMK_EXTRA_MODULES in the ergohaven workflow). Listener on zmk_endpoint_changed sends the already-cleared mouse report to the transport just left. Cause site stays in ZMK (zmk_endpoints_clear_current); upstream one-line fix = send the mouse report there.
- Keymap: velvet_v3_ui.keymap adj layer &out OUT_TOG → &out OUT_BLE.
- Repro: needs hands on the board (hold mouse button, switch endpoint). Not drivable from here.

## Proofs

- CI run 46832352495 on d31ab8f: all targets green. velvet_v3_ui_right log: `Building C object modules/ergohaven-zmk-config/.../src/endpoint_mouse_release.c.obj`, Kconfig ZMK_POINTING=y, ZMK_SPLIT_ROLE_CENTRAL=y. Left half (peripheral) does not build the module, by design.
- /simplify: dead NULL check + unused log dropped, file compiled into app target (2f19a2c). CI run 46835019292 green, log: `Building C object CMakeFiles/app.dir/.../src/endpoint_mouse_release.c.obj`. Skipped: keymap revert (user asked for OUT_BLE), CMake guard move (#if needed: symbols undefined when transport off), last-transport state (rare events).
- securitybot ddfdb94: lint-slop in .qlty/qlty.toml (from unpushed 74480b6, template ~/.claude lib/ruby/qlty_baseline/baseline.json) spliced ${target} into sh -c → file name p$(touch SECBOT_PWNED).sh ran touch. Fix: "$@" + `sh ${target}`. Rerun before: injected (exit 1); after: clean. Positive control after: `# ... existing code` in .py/.rb/.sh still reported. Template fix handed to claude-config session.
- bugbot fd1158c note: rg got "$f" without --, file -slop.sh read as options, slop dropped (also --pre=cmd risk). Fix: rg ... --json -- "$f". bugbot rerun after: ok (both files reported); securitybot rerun still clean.
- Hardware repro before/after: open, needs the user (flash, hold mouse button, switch endpoint).

## Landing

- First try blocked: project was no pr-gate project; hook refused a direct push to main. #611 ran /setup-cycle (gate project ergohaven-zmk-config), then pr-gate land. Branch cycle/2026-12-02-maustaste-endpoint pushed to origin. Local main d70fea3 was 3 commits ahead of origin/main before this cycle.

---
status: open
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
- Hardware repro before/after: open, needs the user (flash, hold mouse button, switch endpoint).

## Landing

- First try blocked: project was no pr-gate project; hook refused a direct push to main. #611 ran /setup-cycle (gate project ergohaven-zmk-config), then pr-gate land. Branch cycle/2026-12-02-maustaste-endpoint pushed to origin. Local main d70fea3 was 3 commits ahead of origin/main before this cycle.

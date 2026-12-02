---
status: closed
landing: 35129da
---
# Trail: setup

## Ziel
> Projekt für pr-gate einrichten, damit Branch cycle/2026-12-02-maustaste-endpoint (Maus-Release-Fix, CI grün) regulär auf main landen kann.

## Route
- Skill `setup-cycle` §1–§7, Start-sha `d70fea3` (lokales main, 3 Commits vor origin/main). Worktree auf d70fea3 vorgespult, damit `.qlty/` nicht add/add kollidiert.
- `verify/soll.toml` → `.claude/cycle.toml`. Nutzerantworten 2026-12-02: `[test] full/affected = "none"` + `gate.test = "full"` (Gate ohne Testlauf, CI-Build nach Push prüft), kein `main_test`/`revert`, kein `[deploy]`, `commit.trailers = ["Co-Authored-By"]`, kein `commit.format` (Standardregel von commit.rb).
- Gate früh freigegeben: `cycle.toml` lag nach `--apply` im Main-Checkout, #606 per `river dep signal` geweckt.
- §2: doctor übersprungen (Projekt-Setup), review-memories übersprungen (Memory-Ordner leer), Altbestand übersprungen (keine Hooks/Agents/Workflows, keine Git-Hooks). review-instructions als Subagent.
- §6: create-deploy-skill → Nutzer wählt „nur Deploy:-Zeile“: `Deploy: bin/deploy flash (velvet_v3_ui_right)`.

## Belege
- `verify/dry-run.txt`, `verify/apply.txt`: Plan und Schreiben der `cycle.toml`.
- `TEST_AFFECTED_DRY_RUN=1 test-affected.rb --files config/velvet_v3_ui.keymap` → `tests: n/a (… [test] sagt none …)`.
- `pr-gate status` listet `ergohaven-zmk-config` als Gate-Projekt.
- Secret-Scan git-Beweis (`verify/secret-scan-proof.txt`): clean-fixture angekommen, leak-fixture `secret-scan: BLOCKED — 1 finding(s)`, `ls-remote` nur clean-fixture; `proof git: stamped (sha256-75a5047004fbd58f, betterleaks 1.9.0, 2026-12-02T07:43:08Z)`.
- qlty: `qlty-baseline derive --apply` = Stempel v1-fa8abb9c → v1-dbd2e2c3 + semgrep `extra_packages`, 0 Plugin-Änderungen; `check` 0 Findings.

- review-instructions: 14 Karten, Nutzerexport 14/14 angenommen (2 weg, 2 gekürzt, 10 bleiben) + Pass 2 (cycle.toml-Verweis, Deploy-Zeile). CLAUDE.md 26 → 30 Zeilen, 2.201 → 2.054 B.

## Offen
- Verify-Skill fehlt: `/create-verification-skill` in eigener Session.

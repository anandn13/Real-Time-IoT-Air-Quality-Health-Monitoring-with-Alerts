## 🤝 Contributing Guidelines

Thank you for considering a contribution! This monorepo hosts multiple components (ESP32 firmware, Mesh tools, Anti‑Drone simulation, TinyML, Android sample). Please follow the guidance below to keep changes clear and safe.

---

## 📌 Ground Rules
- Follow the `CODE_OF_CONDUCT.md`.
- Keep PRs focused and small. One logical change per PR.
- Update docs, examples, and comments alongside code.
- Add or update tests when applicable.

---

## 🧱 Project Structure (high level)
- `mesh-comm/` — ESP‑NOW mesh and Streamlit tools
- `Anti-Drone Defense Simulation/` — CV simulation app (software‑only)
- `firmware/esp32/` — Air quality & vitals monitor
- `src/tinyml/` — TinyML inference example
- `flows/` — Node‑RED dashboards
- `android/` — Minimal MQTT alert app

---

## 🛠️ Development Setup
```bash
# Mesh tools
cd mesh-comm && pip install -r requirements.txt

# Anti-drone simulation
cd "Anti-Drone Defense Simulation" && pip install -r requirements.txt
```

For ESP32, use PlatformIO or Arduino IDE. Ensure you can build before submitting PRs.

---

## 🔁 Branching & Commits
- Create feature branches from `main`: `feat/short-desc`, `fix/issue-123`.
- Conventional Commit style (recommended):
  - `feat(mesh): add duplicate packet suppression`
  - `fix(sim): handle empty frame safely`
  - `docs: update readme quickstart`

---

## ✅ Pull Requests
- Link related issues (`Closes #123`).
- Include screenshots/logs for UI/CLI changes.
- Add tests or explain why not applicable.
- Ensure `README.md` or component docs reflect changes.

### PR Checklist
- [ ] Builds locally (and runs linters/tests if applicable)
- [ ] Docs updated
- [ ] No secrets/keys committed
- [ ] Follows code style

---

## 🧪 Testing
- Python: prefer `pytest` where relevant.
- Firmware: include reproducible steps; provide serial logs.
- Flows/UI: attach export files and screenshots.

---

## 🔒 Security
Do not open public issues for vulnerabilities. Refer to `SECURITY.md` for the responsible disclosure process.

---

## 🗣️ Communication
- Open an issue for bugs/feature requests.
- Use GitHub Discussions (if enabled) for Q&A.
- For general help, see `SUPPORT.md`.



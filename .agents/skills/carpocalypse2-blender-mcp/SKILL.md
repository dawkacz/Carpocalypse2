---
name: carpocalypse2-blender-mcp
description: >-
  Build and iterate art-heavy Carpocalypse2 assets with Blender via MCP / bpy
  (cars, track detailing, props). Use whenever the task involves Blender, the
  blender or willitblender MCP servers, .blend scenes, mesh modelling for
  vehicles/tracks/props, or choosing between Blender and the procedural
  scripts/testdata generators. Prefer Blender for art-heavy work; keep pure
  Python generators only for simple layout data where they still win.
---

# Carpocalypse2 Blender MCP Asset Pipeline

Prefer **Blender (MCP / bpy)** over pure procedural Python for cars, track
detailing, and other art-heavy assets. Keep the procedural package under
`scripts/testdata/` for simple layout data, smoke DATA trees, and anything that
still beats hand/Blender work for speed or determinism.

Related: Project preference in the Agent Store (`preferences.md`); VM setup
notes live outside git in the Project store (`docs/blender-mcp-setup.md`).

## When to use this skill

Read and follow this skill when you:

- Model or refine a vehicle, prop, smashable, or track detail mesh
- Drive Blender from Cursor (MCP tools) or from a cloud VM shell (socket + Xvfb)
- Decide whether a new asset should be Blender-authored vs generated in
  `scripts/testdata/`
- Export from Blender toward Carmageddon II / testdata formats

Do **not** use this skill for C port work, physics bugs, or crashes — those are
`carpocalypse2-port-verification`, `carpocalypse2-gameplay-diagnostics`, and
`carpocalypse2-runtime-debugging`.

## Prerequisites

| Piece | Notes |
|---|---|
| Repo MCP config | [`.cursor/mcp.json`](../../../.cursor/mcp.json) — `blender` (`uvx mcp-for-blender`) and `willitblender` (remote URL) |
| Local / desktop | Blender with the **MCP for Blender** addon enabled; MCP server talking to that Blender instance |
| Cloud Project VM | Blender + addon + Xvfb session may already be installed under `~/blender`, `~/.config/blender/…/addons/blender_mcp.py`, tmux `blender-mcp` on `localhost:9876` — see Project store setup doc (not committed) |
| `uv` / `uvx` | Needed for the `mcp-for-blender` stdio server on the Cursor side |

**Never commit** Blender binaries, home-dir installs (`~/blender`, `~/.config/blender`), addon copies from the user profile, smoke `.blend` caches, or secrets. Only commit repo paths you intentionally own (skill, `AGENTS.md`, `.cursor/mcp.json`, exporters under `scripts/testdata/` once chosen).

After editing MCP settings, fully quit/reopen Cursor (or toggle the server) so tools appear in the agent tool list. Cloud agents only see MCP servers Cursor has loaded for the run.

## MCP config (in-repo)

```json
{
  "mcpServers": {
    "blender": {
      "command": "uvx",
      "args": ["mcp-for-blender"]
    },
    "willitblender": {
      "url": "https://willitblender.dev/mcp"
    }
  }
}
```

- **`blender`** ([mcp-for-blender](https://github.com/ahujasid/mcp-for-blender)): needs a running Blender with the addon (GUI or Xvfb). Best on a desktop with Blender open; on cloud VMs use the socket fallback below when Cursor MCP tools are not attached.
- **`willitblender`**: hosted remote MCP (`https://willitblender.dev/mcp`). No local Blender. Requires Login in Cursor Settings → MCP. Free tier is limited — fine for light exploration, not a substitute for a proven local scene.

Discover tool schemas with the run's MCP discovery tools before calling them; do not invent tool names or argument shapes.

## Driving Blender

### A. Cursor MCP tools (preferred when available)

1. Confirm `blender` and/or `willitblender` appear in the agent tool list.
2. Inspect each tool's schema, then call scene/info and code-execution tools as documented by the server.
3. Prefer small, reversible `bpy` snippets: create/name objects clearly, avoid wiping the whole scene unless the task says so.
4. Screenshot / viewport checks when the environment supports them; otherwise verify via `get_scene_info`-style queries and exported mesh stats.

### B. Cloud VM socket (when MCP tools are not loaded)

If the agent cannot see Blender MCP tools but the Project VM has the live socket:

```bash
# JSON lines to 127.0.0.1:9876 — same protocol the addon expects
{"type": "get_scene_info", "params": {}}
{"type": "execute_code", "params": {"code": "import bpy; ..."}}
```

Restart the headless GUI MCP process if the port is down (Project VM helpers; adjust if your environment differs):

```bash
tmux -f /exec-daemon/tmux.portal.conf attach -t blender-mcp
# or:
/tmp/run-blender-mcp.sh
```

Use Xvfb-backed Blender on headless hosts; do not assume a real display. Keep bpy scripts idempotent enough to re-run after a restart.

### C. Direct `blender -b` (batch)

For offline export or regression of a checked-in `.blend` / script under the repo (once you have one), `blender -b … -P script.py` is fine. Prefer MCP/socket for interactive modelling loops.

## Export / handoff into game and testdata formats

Blender GLB / OBJ / FBX is **not** a Carmageddon II mesh. The engine still wants BRender-style assets (`.DAT` / `.ACT` / `.TXT` / `.WAM`, plus materials and crush data). High-level handoff:

1. **Author in Blender** — keep scale/orientation intentional; name objects to match game actor/part conventions where known (e.g. flap/detach names used by vehicles).
2. **Export an interchange mesh** (GLB/OBJ/FBX) or write verts/faces from bpy into a small intermediate.
3. **Convert into testdata / game formats** — place or extend converters under `scripts/testdata/` once a path is chosen; wire into the existing DATA tree writers (`make_boot_data.py` and the modular generators) rather than inventing a parallel tree.
4. **Prove one asset end-to-end** (one vehicle or one track prop) before replacing procedural generators wholesale.

Do not delete or gut the procedural package until a Blender path is proven for at least one real asset. Until converters exist, treat Blender output as art source + intermediate, and keep loading smoke tests on the synthetic DATA tree.

### Proven path: vehicle bodies

Vehicle body actors go through Blender end to end, and Blender is now their only source: the old
box-built bodies (`procedural_vehicle_mesh`) were removed, so a new stem needs a design in
`build_vehicles.py` before it can be generated.

- **Author:** `scripts/testdata/blender/build_vehicles.py` (bpy; runs under `blender -b -P … --` or the
  PyPI `bpy` wheel when no Blender/MCP is attached, e.g. on a cloud VM). It imports the testdata specs, so
  shells are cut round the procedural flaps, bumpers and panes.
- **Assets:** `assets/vehicles/<design>/<design>.{blend,obj,png}` (see `assets/vehicles/README.md`).
  With MCP, open the `.blend`, edit the `BODY (exported)` collection, then re-run the script (or export the
  same way) so `.obj` and `.png` stay in step.
- **Convert:** `scripts/testdata/vehicles/body_asset.py` reads the OBJ (game units, role materials) into
  `brfile.Mesh`; `vehicle_mesh(spec)` uses it when the spec has `body_asset`.
- **Limits:** a crushable model must stay at or under 1024 vertices (`crush.c` / `flap.c` abort above
  0x400); bodies are budgeted to 1000. Every bevel/boolean segment costs vertices — check the script's
  per-object report. `scripts/testdata/test_body_assets.py` (CTest `vehicle_asset_tests`) holds the
  committed assets to the contract.
- **Extra actors:** a detachable part that is shaped art rather than crush data (the loader's bucket)
  can be modelled in Blender too: the design calls `b.actor("<suffix>")`, the script exports that
  collection to `<design>_<suffix>.obj`, and a small module (`vehicles/loader.py`) wraps it as a part
  with its own `.WAM` record. Each actor is its own model, so each gets its own vertex budget — that is
  the legitimate way to spend more detail without touching the engine's limits.

## What not to do with procedural generators

- **Do not** rewrite cars, rich props, or track detailing as huge pure-Python mesh programs when Blender can produce the shape faster and more controllably.
- **Do not** rip out `scripts/testdata/` generators that still win for simple layout (road centreline math, menu stubs, deterministic smoke DATA, palette/HUD helpers).
- **Do not** mix a half-Blender / half-procedural mesh for the same actor without a clear ownership boundary (one authoring source of truth per asset).
- **Do not** commit generated retail-sized DATA dumps or Blender caches from home directories.

## Quick decision guide

| Asset | Prefer |
|---|---|
| Vehicle body, flaps, chrome, glass panes | Blender MCP / bpy |
| Smashable shop / barn / detailed prop | Blender MCP / bpy |
| Track kerb / road ribbon / elevation math already in `track/` | Keep procedural until a Blender track pipeline exists |
| Menu stubs, fonts, sound placeholders, pack smoke trees | Procedural `scripts/testdata/` |
| One-off art exploration without game load | Blender (local or willitblender) |

## Checklist before finishing an asset task

- [ ] Skill followed; Blender preferred for art-heavy work
- [ ] No Blender binaries / `~/…` installs staged for commit
- [ ] Interchange export path noted; converter work under `scripts/testdata/` if started
- [ ] Crushable models under the 1024-vertex crush limit; `test_body_assets.py` passes
- [ ] Procedural generators left intact unless the task explicitly replaces a proven piece
- [ ] MCP config changes (if any) stay in `.cursor/mcp.json` only

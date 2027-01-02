"""Check the game-owned manifest, referenced files, initial level and docs."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

def load(path):
    return json.loads((ROOT / path).read_text(encoding="utf-8"))

class ProjectTests(unittest.TestCase):
    def test_manifest_and_references(self):
        manifest = load("project.json")
        self.assertEqual(manifest["projectId"], "nachtsignal")
        assets = {asset["id"]: asset["path"] for asset in manifest["assets"]}
        self.assertEqual(len(assets), len(manifest["assets"]))
        for asset_id, path in assets.items():
            self.assertEqual(load(path)["id"], asset_id)
        self.assertEqual(manifest["startLevel"], "levels/signal-recovery.json")
        self.assertEqual(set(manifest["levels"]), {"levels/station.json", "levels/sentry-lab.json"})
        level = load(manifest["startLevel"])
        self.assertEqual(level["camera"], "eyes")
        self.assertEqual(level["world"]["era"], "modern")
        for rule in level["world"]["spawnRules"]:
            self.assertIn(rule["prefabAsset"], assets)

    def test_station_terminal(self):
        manifest = load("project.json")
        asset = next(asset for asset in manifest["assets"] if asset["id"] == "station-terminal")
        prefab = load(asset["path"])
        components = prefab["entities"][0]["components"]
        model = next(component for component in components if component["type"] == "mesh.model")
        self.assertEqual(model["fields"]["mesh"], "station-terminal")
        level = load("levels/station.json")
        authored = {item["id"]: item for item in level["authored"]}
        self.assertNotIn("spawn", authored)  # default entrance portal direction
        self.assertEqual(authored["preview-anchor"]["prefabAsset"], "marker")
        self.assertEqual(authored["entry-diagnostics"]["prefabAsset"], "station-terminal")
        for name in ("entry-panel-west", "entry-panel-east"):
            self.assertEqual(authored[name]["prefabAsset"], "station-bulkhead")
        self.assertFalse(level["world"]["furnish"])
        rules = [rule for rule in level["world"]["spawnRules"]
                 if rule["prefabAsset"] == "station-terminal"]
        self.assertEqual([(rule["roomType"], rule["count"]) for rule in rules],
                         [(None, 1)])

    def test_station_lighting(self):
        station = load("levels/station.json")
        self.assertTrue(0 < station["world"]["gloom"] < 1)
        markers = {item["id"]: item for item in station["authored"]}
        for name in ("light-diagnostics", "light-warning", "light-entry-fill"):
            self.assertEqual(markers[name]["prefabAsset"], "marker")
            x, y, z = markers[name]["transform"]["translation"]
            self.assertTrue(1.4 < x < 7.6 and 1.4 < z < 7.6 and y == 0)

    def test_mission_environment(self):
        for level_path, prefix, count, lamp_names in (
            ("levels/station.json", "entry", 1, ()),
            ("levels/sentry-lab.json", "lab-portal", 1, ("lab-key", "lab-rim", "lab-alert")),
            ("levels/signal-recovery.json", "power-portal", 2,
                ("mission-entry-key", "mission-entry-alert", "mission-relay-key", "mission-relay-fill",
                 "mission-calibration", "mission-verification", "nav-central", "nav-service", "nav-lock", "mission-extract")),
        ):
            level = load(level_path)
            ids = {item["id"]: item for item in level["authored"]}
            self.assertEqual(len(ids), len(level["authored"]))
            self.assertEqual(ids[prefix + "-header"]["prefabAsset"], "station-portal-header")
            headers = [item for item in ids.values() if item["prefabAsset"] == "station-portal-header"]
            self.assertEqual(len(headers), count)
            for item in headers:
                self.assertGreaterEqual(item["transform"]["translation"][1], 2.4)
            for name in lamp_names:
                self.assertEqual(ids[name]["prefabAsset"], "marker")

    def test_localization(self):
        manifest = load("texts/languages.json")
        self.assertIn(manifest["default"], manifest["names"])
        tables = [load(f"texts/{language}/device.json") for language in manifest["names"]]
        for table in tables:
            self.assertEqual(set(table), set(tables[0]))
            self.assertTrue(all(isinstance(value, str) and value for value in table.values()))

    def test_device_audio(self):
        manifest = load("project.json")
        self.assertEqual(manifest["formatVersion"], 2)  # audio is a v2-only field
        audio = load(manifest["audio"])
        self.assertEqual(audio["version"], 1)
        self.assertEqual(set(audio["sounds"]), {"device.pulse", "device.charge", "device.ready", "device.empty"})
        seeds = set()
        for cue in audio["sounds"].values():
            self.assertEqual(len(cue["files"]), 1)
            for path in cue["files"]:
                recipe = load(path)
                self.assertEqual(recipe["type"], "synth")
                self.assertGreater(len(recipe["layers"]), 0)
                self.assertTrue(0 < recipe["seconds"] <= 1)
                self.assertNotIn(recipe["seed"], seeds)
                seeds.add(recipe["seed"])

    def test_signal_recovery(self):
        manifest = load("project.json")
        self.assertEqual(manifest["startLevel"], "levels/signal-recovery.json")
        level = load("levels/signal-recovery.json")
        placements = {p["id"]: p for p in level["authored"]}
        assets = {item["id"] for item in manifest["assets"]}
        for placement in placements.values():
            self.assertIn(placement["prefabAsset"], assets)
        for rule in level["logic"]["rules"]:
            if rule["when"]["event"] in {"zone_enter", "zone_stay", "zone_exit"}:
                self.assertEqual(placements[rule["when"]["source"]]["prefabAsset"], "mission-zone")
        # The restart screenshot waypoint must be invisible and outside all
        # mission triggers. It is not a new game objective or spawn override.
        restart_anchor = placements["restart-preview-anchor"]
        self.assertEqual(restart_anchor["prefabAsset"], "marker")
        self.assertEqual(restart_anchor["transform"]["translation"], [4.5, 0, 1.8])
        self.assertNotIn("spawn", placements)
        self.assertNotIn("restart-preview-anchor", [rule["when"].get("source") for rule in level["logic"]["rules"]])
        stage = next(var for var in level["logic"]["variables"] if var["id"] == "mission-stage")
        self.assertEqual((stage["initial"], stage["min"], stage["max"]), (0, 0, 5))
        for name in ("power", "signal", "calibration", "verification", "extract"):
            self.assertEqual(placements[name + "-zone"]["prefabAsset"], "mission-zone")
            self.assertEqual(placements[name + "-terminal"]["prefabAsset"], "station-terminal")
        suit = next(var for var in level["logic"]["variables"] if var["id"] == "suit-integrity")
        self.assertEqual((suit["initial"], suit["min"], suit["max"]), (4, 0, 4))
        alarm = next(timer for timer in level["logic"]["timers"] if timer["id"] == "sentry-field")
        self.assertEqual((alarm["seconds"], alarm["autostart"], alarm["repeat"]), (2, False, True))
        messages = {action["text"] for rule in level["logic"]["rules"]
                    for action in rule["then"] if "text" in action}
        messages.update(variable["label"] for variable in level["logic"]["variables"])
        messages.update(timer["label"] for timer in level["logic"]["timers"])
        for language in load("texts/languages.json")["names"]:
            table = load(f"texts/{language}/mission.json")
            self.assertEqual(set(table), messages)
            self.assertTrue(all(isinstance(value, str) and value for value in table.values()))

    def test_sentry_lab(self):
        manifest = load("project.json")
        self.assertIn("levels/sentry-lab.json", manifest["levels"])
        level = load("levels/sentry-lab.json")
        self.assertEqual(level["camera"], "eyes")
        placements = {item["id"]: item for item in level["authored"]}
        self.assertEqual(placements["sentry-spawn"]["prefabAsset"], "marker")
        self.assertNotIn("spawn", placements)
        prefab = load("prefabs/sentry-agent.json")
        agent = next(item for item in prefab["entities"][0]["components"] if item["type"] == "npc.agent")
        self.assertEqual(agent["fields"]["behavior"], "guard")
        self.assertEqual(agent["fields"]["radius"], .58)
        self.assertEqual(agent["fields"]["height"], 1.82)
        mission = load("levels/signal-recovery.json")
        mission_placements = {item["id"]: item for item in mission["authored"]}
        self.assertEqual(mission_placements["sentry-spawn"]["prefabAsset"], "marker")
        self.assertNotIn("sentry-spawn", {item["id"] for item in load("levels/station.json")["authored"]})
        clearance = next(var for var in mission["logic"]["variables"] if var["id"] == "relay-unlocked")
        self.assertEqual((clearance["initial"], clearance["min"], clearance["max"]), (0, 0, 1))

    def test_pin(self):
        revision = (ROOT / "engine.commit").read_text().strip()
        self.assertRegex(revision, r"^[0-9a-f]{40}$")
        # The human-readable inventory must point at the actual build revision.
        credits = (ROOT / "CREDITS.md").read_text(encoding="utf-8")
        engine_links = re.findall(r"https://github\.com/FuhMhanShu/FuhGameEngine/commit/([0-9a-f]{40})", credits)
        self.assertEqual(engine_links, [revision])

    def test_doc_links(self):
        for path in [*ROOT.glob("*.md"), *ROOT.glob("docs/**/*.md")]:
            for target in re.findall(r"\]\(([^)]+)\)", path.read_text(encoding="utf-8")):
                if target.startswith(("https://", "http://", "#")):
                    continue
                self.assertTrue((path.parent / target.split("#")[0]).exists(), f"{path}: {target}")

if __name__ == "__main__":
    unittest.main()

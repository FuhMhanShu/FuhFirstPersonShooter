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
        rules = [rule for rule in load(manifest["startLevel"])["world"]["spawnRules"]
                 if rule["prefabAsset"] == "station-terminal"]
        self.assertEqual([(rule["roomType"], rule["count"]) for rule in rules],
                         [("entrance", 1), (None, 1)])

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
        self.assertIn("levels/signal-recovery.json", manifest["levels"])
        level = load("levels/signal-recovery.json")
        placements = {p["id"]: p for p in level["authored"]}
        assets = {item["id"] for item in manifest["assets"]}
        for placement in placements.values():
            self.assertIn(placement["prefabAsset"], assets)
        for rule in level["logic"]["rules"]:
            if rule["when"]["event"] == "zone_enter":
                self.assertEqual(placements[rule["when"]["source"]]["prefabAsset"], "mission-zone")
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
        self.assertNotIn("sentry-spawn", {item["id"] for item in load("levels/signal-recovery.json")["authored"]})

    def test_pin(self):
        self.assertRegex((ROOT / "engine.commit").read_text().strip(), r"^[0-9a-f]{40}$")

    def test_doc_links(self):
        for path in [*ROOT.glob("*.md"), *ROOT.glob("docs/**/*.md")]:
            for target in re.findall(r"\]\(([^)]+)\)", path.read_text(encoding="utf-8")):
                if target.startswith(("https://", "http://", "#")):
                    continue
                self.assertTrue((path.parent / target.split("#")[0]).exists(), f"{path}: {target}")

if __name__ == "__main__":
    unittest.main()

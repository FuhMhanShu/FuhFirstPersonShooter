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
        level = load(manifest["startLevel"])
        authored = {item["id"]: item for item in level["authored"]}
        self.assertEqual(authored["spawn"]["prefabAsset"], "marker")
        self.assertEqual(authored["entry-diagnostics"]["prefabAsset"], "station-terminal")
        self.assertFalse(level["world"]["furnish"])
        rules = [rule for rule in level["world"]["spawnRules"]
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

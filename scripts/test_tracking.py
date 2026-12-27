"""Exercise the release checklist with local data. No network is needed."""
import csv
import io
import tempfile
import unittest
from pathlib import Path

import tracking as t


class TestTracking(unittest.TestCase):
    def setUp(self):
        self.cfg = t.config()
        self.ja = t.catalog("ja")
        self.en = t.catalog("en")

    def build(self):
        return t.compile_records(self.cfg, self.ja, self.en)

    def test_missing_id(self):
        self.en[1].pop("F07")
        with self.assertRaisesRegex(ValueError, "F07"):
            self.build()

    def test_duplicate(self):
        with tempfile.TemporaryDirectory() as tmp:
            guide = Path(tmp) / "docs/guide"
            guide.mkdir(parents=True)
            body = (t.ROOT / "docs/guide/physics-checks.md").read_text("utf-8")
            line = next(line for line in body.splitlines() if line.startswith("| P01 |"))
            (guide / "physics-checks.md").write_text(body + "\n" + line, encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "Duplicate or orphan P01"):
                t.catalog("en", Path(tmp))

    def test_bilingual_area_drift(self):
        self.en[1]["F07"]["group"] = "8"
        with self.assertRaisesRegex(ValueError, "Translation mismatch F07"):
            self.build()

    def test_duplicate_milestone_assignment(self):
        # The fixture must still check for duplicates after all scheduled IDs ship.
        self.cfg["planned"] = {
            "v9.0.0": dict(milestone=11, implementation=99, validation=100, ids=["P02"]),
            "v9.1.0": dict(milestone=12, implementation=101, validation=102, ids=["P02"]),
        }
        with self.assertRaisesRegex(ValueError, "Duplicate plan P02"):
            self.build()

    def test_cannot_promote_a_partial_result(self):
        self.cfg["evidence"]["P10"]["state"] = "verified"
        with self.assertRaisesRegex(ValueError, "Missing verification record P10"):
            self.build()

    def test_change_invalidates_evidence(self):
        self.ja[1]["F26"]["test"] += " Compare yaw."
        with self.assertRaisesRegex(ValueError, "Criterion changed F26"):
            self.build()

    def test_missing_video_reference(self):
        self.cfg["evidence"]["F26"]["span"] = ""
        with self.assertRaisesRegex(ValueError, "Incomplete evidence F26"):
            self.build()

    def test_ids_roundtrip(self):
        out = dict(t.exports(self.cfg, self.ja, self.en))
        self.assertEqual(len(out), 4)
        for lang in ("ja", "en"):
            data = out[t.ROOT / f"docs/public/tracking-{lang}.csv"].decode("utf-8-sig")
            page = out[t.ROOT / "docs" / t.GUIDE[lang] / "tracking.md"].decode()
            rows = list(csv.DictReader(io.StringIO(data)))
            self.assertEqual(len(rows), 106)
            self.assertEqual({r["id"] for r in rows}, self.ja[1].keys())
            for row in rows:
                self.assertEqual(page.count("{#" + row["id"].lower() + "}"), 1)
                self.assertEqual(row["details"].split("#")[-1], row["id"].lower())
                self.assertIn(row["group_issue"], page)
                self.assertEqual(bool(row["verified_tag"]), row["state"] == "verified")

    def test_moved_issue(self):
        groups = self.cfg["group_issues"]
        ms = self.cfg["planning_milestone"]
        issues = {groups["1"]: {"milestone": {"number": 101}, "state": "open"}}
        with self.assertRaisesRegex(ValueError, "Planning issue"):
            t.verify_github(self.cfg, issues, {ms: {"state": "open"}})


if __name__ == "__main__":
    unittest.main()

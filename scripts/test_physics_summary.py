"""Guard against missing, duplicate or mis-labelled CI data."""
import unittest

from physics_summary import report


LOG = """25 to 0.5 m/s, distance (m) dry=26.801 left=29.517 right=29.518 full=35.715 drift (m) L=-2.576 R=2.576
gauge kPa at 0/20/80 C = 179.442 / 200 / 261.673
cooling 10s idle=574.479 moving=497.246
PASS drag N (head/calm/tail) 782.04 439.898 195.51; lateral m/s2 0.296 -0.296; shift m 3 -3; wake fraction (peak/edge) 1 0; invalid 3/3
"""
COMMIT = "c" * 40


class Measurements(unittest.TestCase):
    def test_values_units_and_direction(self):
        md = report(LOG, COMMIT)
        self.assertIn(COMMIT, md)
        self.assertEqual(md.count("### "), 4)
        self.assertEqual(md.count("█" * 18), 4)
        for label in ("Dry 乾燥 | 26.801", "Fully wet 全面濡れ | 35.715",
                      "20 °C | 200.000", "108 km/h 走行 | 497.246",
                      "Calm 無風 | 439.898", "-2.576 m / +2.576 m", "+3.000 m / -3.000 m"):
            self.assertIn(label, md)

    def test_no_hard_coded_results(self):
        self.assertIn("Dry 乾燥 | 25.123", report(LOG.replace("26.801", "25.123"), COMMIT))

    def test_invalid_results_do_not_produce_a_summary(self):
        for invalid in (LOG.partition("\n")[2], LOG + LOG, LOG.replace("35.715", "nan"),
                        LOG.replace("3 -3", "3 -1e700"), LOG.replace("200", "0")):
            with self.subTest(data=invalid), self.assertRaises(ValueError):
                report(invalid, COMMIT)

    def test_unknown_revision(self):
        with self.assertRaises(ValueError):
            report(LOG, "main")


if __name__ == "__main__":
    unittest.main()

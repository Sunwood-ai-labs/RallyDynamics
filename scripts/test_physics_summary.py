"""Guard against missing, duplicate or mis-labelled CI data."""
import unittest

from physics_summary import report


LOG = """25 to 0.5 m/s, distance (m) dry=26.801 left=29.517 right=29.518 full=35.715 drift (m) L=-2.576 R=2.576
gauge kPa at 0/20/80 C = 179.442 / 200 / 261.673
cooling 10s idle=574.479 moving=497.246
PASS 120 steps @ 2 ms, wheel sums N: straight Fx/Fy/Fz 3264.07/0.02/11880.85, brake Fx -9530.37, turn Fy L/R 5340.78/-5341.02; airborne 4x50 zero; read/control 1000 identical
PASS drag N (head/calm/tail) 782.04 439.898 195.51; lateral m/s2 0.296 -0.296; shift m 3 -3; wake fraction (peak/edge) 1 0; invalid 3/3
"""
LOG += "P06 4/8 kN peak 5537.618/9746.208 N ratio 1.76000000, slope 61527.986/108289.256 N/rad\n"
for case in range(1, 7):
    LOG += f"P01 ID {case} held 8 stages to 24 m/s, ay 11.50/-11.50 m/s2, worst 0.000343%, max force/cap 1.000000000\n"
    LOG += f"P08 ID {case} 5 points |Fy| 5218.71 -> 2997.54 N\n"
COMMIT = "c" * 40


class Measurements(unittest.TestCase):
    def test_values_units_and_direction(self):
        md = report(LOG, COMMIT)
        self.assertIn(COMMIT, md)
        self.assertIn("+5340.78 N / -5341.02 N", md)
        self.assertIn("-9530.37 N", md)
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
                        LOG.replace("3 -3", "3 -1e700"), LOG.replace("200", "0"), LOG.replace("-5341.02", "5341.02"),
                        LOG.replace("airborne 4x50 zero", "airborne failure")):
            with self.subTest(data=invalid), self.assertRaises(ValueError):
                report(invalid, COMMIT)

    def test_curve_measurements(self):
        result = report(LOG.replace("11.50/", "11.49/"), COMMIT)
        self.assertIn("5537.618 / 9746.208 N", result)
        self.assertIn("61527.986 / 108289.256 N/rad", result)
        self.assertEqual(result.count("+11.490 / -11.500"), 6)
        self.assertEqual(result.count("5218.71 → 2997.54"), 6)
        for old, new in (("P01 ID 2", "P01 ID 1"), ("P08 ID 6", "P08 ID 7"),
                         ("2997.54", "5300"), ("-11.50", "11.50"), ("1.76000000", "2")):
            with self.subTest(old=old), self.assertRaises(ValueError):
                report(LOG.replace(old, new), COMMIT)

    def test_unknown_revision(self):
        with self.assertRaises(ValueError):
            report(LOG, "main")


if __name__ == "__main__":
    unittest.main()

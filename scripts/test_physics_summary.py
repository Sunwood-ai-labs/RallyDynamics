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
for kind, start, end in [("steer", 0.596598755, 0.596655437), ("brake", 0.348125625, 0.348464801)]:
    for speed, distance in [(10, start), (20, end)]:
        LOG += (f"{kind} speed={speed} Lx=0.350 Ly=0.600 D63={distance} "
                "steady_delta=2428.84316 residual_delta=5.01e-06\n")
for grade, delta in [("+0", 497.981), ("+5", 527.406), ("-5", 452.528)]:
    LOG += (f"PASS {grade}% reverse min=-1e-11 hold=2.46e-11 drift=3.7e-12 wheel=0 kap=1.03e-9 "
            f"flips(v/k/w)=0/0/0 end=-4.758\n  lock=564 stop=606 deltaFx_below_0.1mps_N={delta} rebound_N=1.8\n")


def grip_log(cold=4600):
    lines = []
    for temp, peak in [(20, cold), (90, 5600)]:
        for wheel in ("FL", "FR", "RL", "RR"):
            for lag in (0, 1):
                for x in (-1, 0, 1):
                    for y in (-1, 0, 1):
                        if x or y:
                            lines.append(
                                f"P05 {wheel} {temp}C lag={lag} dir={x}/{y} peak_N={peak} "
                                f"limit_N={peak * .84:g} return_N={peak} zero_N={lag * .0123:g} "
                                f"reapply_N={peak} cap_ratio=1")
    return "\n".join(lines + ["P05 128/128 sweeps passed", ""])


OTHER = LOG
LOG += grip_log()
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

    def test_response_and_stopping_tables(self):
        result = report(LOG, COMMIT)
        for reading in ("0.596599", "0.596655", "0.0095%", "0.348126", "0.348465", "527.406", "452.528"):
            self.assertIn(reading, result)
        for before, after in (("steer speed=20", "steer speed=10"), ("0.596655437", "0.75"),
                              ("0.348464801", "nan"), ("+5% reverse", "+1% reverse"),
                              ("452.528", "-4.2"), ("5.01e-06", "2400")):
            with self.subTest(change=before), self.assertRaises(ValueError):
                report(LOG.replace(before, after), COMMIT)

    def test_grip_sweeps(self):
        result = report(OTHER + grip_log(4500), COMMIT)
        self.assertIn("P05", result)
        for value in ("4500.00", "3780.00", "5600.00", "4704.00", "0.01230"):
            self.assertIn(value, result)
        self.assertIn("Return / 戻し", result)
        self.assertIn("Reapply / 再負荷", result)

    def test_bad_grip_coverage_and_values(self):
        data = grip_log()
        bad = [("", ""), ("RR 90C", "RL 90C"), ("20C", "21C"), ("FL", "XX"),
               ("lag=0", "lag=2"), ("dir=-1/-1", "dir=0/0"), ("128/128", "127/128"),
               ("peak_N=4600", "peak_N=nan"), ("peak_N=4600", "peak_N=1e999"),
               ("limit_N=3864", "limit_N=4600"), ("limit_N=3864", "limit_N=-1"),
               ("return_N=4600", "return_N=4000"), ("zero_N=0", "zero_N=-1"),
               ("zero_N=0", "zero_N=0.1"), ("reapply_N=4600", "reapply_N=0"),
               ("cap_ratio=1", "cap_ratio=1.1"), ("cap_ratio=1", "cap_ratio=1 extra")]
        for old, new in bad:
            with self.subTest(old=old, new=new), self.assertRaises(ValueError):
                report(OTHER + (data.replace(old, new, 1) if old else ""), COMMIT)
        for broken in (data.partition("\n")[2], data + data, data.split("P05 128")[0],
                       data + "P05 unexpected\n", data.splitlines(True)[0] + data):
            with self.assertRaises(ValueError):
                report(OTHER + broken, COMMIT)

    def test_unknown_revision(self):
        with self.assertRaises(ValueError):
            report(LOG, "main")


if __name__ == "__main__":
    unittest.main()

"""Publish the C++ tests' own measurements in the current GitHub Actions run."""
import argparse
import math
from pathlib import Path
import re

VALUE = r"([+-]?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][+-]?\d+)?)"


def series(text, pattern):
    matches = re.findall(pattern.replace("{}", VALUE), text, flags=re.MULTILINE)
    if len(matches) != 1:
        raise ValueError(f"Expected exactly one set of measurements for {pattern}")
    values = [float(n) for n in matches[0]]
    if not all(math.isfinite(n) for n in values):
        raise ValueError("Non-finite measurement")
    return values


def circle_table(text):
    low, high, ratio, slope_low, slope_high = series(
        text, r"^P06 4/8 kN peak {}/{} N ratio {}, slope {}/{} N/rad$")
    if not (0 < low < high < 2 * low and 0 < slope_low < slope_high and
            math.isclose(high / low, ratio, rel_tol=1e-5)):
        raise ValueError("Inconsistent load sensitivity")
    rows = ["**50 m circle / 半径50 mの定常円** · 6 synthetic specifications / 合成6仕様", "",
            f"- Peak / ピーク 4 / 8 kN　{low:.3f} / {high:.3f} N",
            f"- Slope / 初期勾配 4 / 8 kN　{slope_low:.3f} / {slope_high:.3f} N/rad",
            "- |Fy| at 4 kN / 横力の大きさ　κ = 0 → −0.16", "",
            "| ID | m/s | Left / Right 左右 m/s² | Worst 差 | Max F / μFz | \\|Fy\\| N |",
            "|---:|---:|---:|---:|---:|---:|"]
    for case in range(1, 7):
        count, speed, left, right, error, cap = series(
            text, f"^P01 ID {case} " + r"held {} stages to {} m/s, ay {}/{} m/s2, worst {}%, max force/cap {}$")
        start, end = series(text, f"^P08 ID {case} " + r"5 points \|Fy\| {} -> {} N$")
        if not (count >= 1 and count.is_integer() and speed > 0 and left > 0 > right and
                0 <= error <= 1 and 0 < cap <= 1.000000001 and start >= end >= 0):
            raise ValueError(f"Invalid circle or combined grip result for ID {case}")
        rows.append(f"| {case} | {speed:g} | {left:+.3f} / {right:+.3f} | {error:.6f}% | "
                    f"{cap:.9f} | {start:.2f} → {end:.2f} |")
    return rows + [""]


def transient_tables(text):
    rows = ["**Tyre response / 63%応答距離** · 2 ms · Lx = 0.35 m · Ly = 0.60 m", "",
            "| Input / 入力 | 10 m/s (m) | 20 m/s (m) | Difference / 差 | Max residual / 最大残差 (N) |",
            "|---|---:|---:|---:|---:|"]
    for mode, title in (("steer", "Steering / 操舵"), ("brake", "Braking / 制動")):
        samples = []
        for speed in (10, 20):
            d63, peak, residual = series(text, f"^{mode} speed={speed} " +
                                        r"Lx=0\.350 Ly=0\.600 D63={} steady_delta={} residual_delta={}$")
            if not (0 < d63 < 12 and peak > 0 and 0 <= residual < peak * 1e-4):
                raise ValueError(f"Invalid step response for {mode} at {speed} m/s")
            samples.append((d63, residual))
        (d10, r10), (d20, r20) = samples
        error = abs(d20 / d10 - 1) * 100
        if error > 5:
            raise ValueError("Speed affects response distance by more than 5%")
        rows.append(f"| {title} | {d10:.6f} | {d20:.6f} | {error:.4f}% | {max(r10, r20):.4g} |")
    rows += ["", "Residual after 12 m with the input removed / 解除後12 mでの残差", "",
             "**Stopping / 停止直前** · 2 ms · |v| < 0.1 m/s", "",
             "| Grade / 勾配 | Max per-wheel change in Fx (N) / 各輪の縦力変化の最大値 |",
             "|---:|---:|"]
    for grade in ("+0", "+5", "-5"):
        delta, _ = series(text, "^PASS " + re.escape(grade) +
                          r"% reverse [^\n]*\n +lock=\d+ stop=\d+ deltaFx_below_0\.1mps_N={} rebound_N={}\b")
        if delta < 0:
            raise ValueError("Negative maximum force change")
        rows.append(f"| {grade}% | {delta:.3f} |")
    return rows + [""]


def grip_table(text):
    lines = [line for line in text.splitlines() if line.lstrip().startswith("P05")]
    if len(lines) != 129 or lines[-1] != "P05 128/128 sweeps passed":
        raise ValueError("Expected 128 P05 sweeps and a successful total")
    pattern = re.compile(
        r"P05 (FL|FR|RL|RR) (20|90)C lag=([01]) dir=(-1|0|1)/(-1|0|1) "
        + ("peak_N={} limit_N={} return_N={} zero_N={} reapply_N={} cap_ratio={}").replace("{}", VALUE))
    sweeps = {}
    for line in lines[:-1]:
        match = pattern.fullmatch(line)
        if not match:
            raise ValueError("Malformed P05 measurement")
        key = match.groups()[:5]
        if key in sweeps or key[-2:] == ("0", "0"):
            raise ValueError("Duplicate or invalid P05 sweep")
        force = tuple(map(float, match.groups()[5:]))
        peak, limit, back, zero, again, ratio = force
        if not (all(map(math.isfinite, force)) and peak > 0 and .83 < limit / peak < .85
                and abs(back / peak - 1) < .001 and abs(again / peak - 1) < .001
                and 0 <= zero < min(.1, limit) and 0 < ratio <= 1.000000001):
            raise ValueError("Inconsistent P05 forces")
        sweeps[key] = force
    # The 128 unique keys exhaust the 4 × 2 × 2 × 8 valid combinations.
    columns = [list(zip(*(v for k, v in sweeps.items() if k[1] == temp))) for temp in ("20", "90")]
    scale = max(min(col[i]) for col in columns for i in (0, 1, 2, 4))

    def bar(value):
        n = round(12 * value / scale)
        return f"{value:.2f} `{'█' * n}{'░' * (12 - n)}`"

    rows = ["**P05 · Grip recovery / 滑りと回復** · 4 kN per wheel / 各輪 4 kN", "",
            "64 sweeps per temperature / 各温度64条件（4輪 × 8方向 × 緩和の有無）", "",
            "| Force / 合力 | 20 °C (N) | 90 °C (N) |", "|---|---:|---:|"]
    for i, label in [(0, "Peak / ピーク"), (1, "Post-limit / 限界後"),
                     (2, "Return / 戻し"), (4, "Reapply / 再負荷")]:
        rows.append(f"| {label} | " + " | ".join(bar(min(col[i])) for col in columns) + " |")
    rows.append("| Zero slip / 滑り解消後 | " + " | ".join(f"{max(col[3]):.5f}" for col in columns) + " |")
    return rows + ["", "Minimum forces, maximum residual / 合力は最小値、滑り解消後の残留力は最大値。", ""]


def report(text, commit):
    if not re.fullmatch(r"[0-9a-f]{40}", commit):
        raise ValueError("Expected a full Git commit")
    wet = series(text, r"^25 to 0\.5 m/s, distance \(m\) dry={} left={} right={} full={} drift \(m\) L={} R={}$")
    tyre = series(text, r"^gauge kPa at 0/20/80 C = {} / {} / {}$")
    brake = series(text, r"^cooling 10s idle={} moving={}$")
    wind = series(text, r"^PASS drag N \(head/calm/tail\) {} {} {}; .*?shift m {} {};")
    wheel = series(text, r"^PASS 120 steps @ 2 ms, wheel sums N: straight Fx/Fy/Fz {}/{}/{}, "
                         r"brake Fx {}, turn Fy L/R {}/{}; airborne 4x50 zero; read/control 1000 identical$")
    if not (wheel[0] > 0 > wheel[3] and wheel[2] > 0 and wheel[4] > 0 > wheel[5]):
        raise ValueError("Wheel forces have the wrong sign")
    groups = [
        ("Braking · 制動距離", "90 → 1.8 km/h", "m",
         ["Dry 乾燥", "Wet left 左濡れ", "Wet right 右濡れ", "Fully wet 全面濡れ"], wet[:4]),
        ("Tyre gauge pressure · タイヤ内圧", "200 kPa at 20 °C", "kPa",
         ["0 °C", "20 °C", "80 °C"], tyre),
        ("Rotor temperature · ディスク温度", "600 °C → 10 s", "°C",
         ["Stopped 停止", "108 km/h 走行"], brake),
        ("Drag · 空気抵抗", "108 km/h", "N",
         ["10 m/s headwind 向かい風", "Calm 無風", "10 m/s tailwind 追い風"], wind[:3]),
    ]
    out = ["## RallyDynamics · 物理試験", "",
           f"Commit `{commit}` · C++17 simulation · 物理モデルの計算値", "",
           "Each bar starts at zero and is scaled to the largest value in its group. "
           "各グループ内の最大値を基準に表示しています。", ""]
    for title, setting, unit, labels, values in groups:
        if not all(x > 0 for x in values):
            raise ValueError(f"Non-positive value in {title}")
        out += [f"### {title} · {setting}", "", f"| Condition / 条件 | {unit} | Relative / 比率 |",
                "|---|---:|---|"]
        for name, value in zip(labels, values):
            count = round(18 * value / max(values))
            out.append(f"| {name} | {value:.3f} | `{'█' * count}{'░' * (18 - count)}` |")
        out.append("")
    out += transient_tables(text)
    out += circle_table(text)
    out += grip_table(text)
    out += ["**Four wheels / 四輪の接地力** · 15 m/s · 0.240 s", "",
            f"- Forward force / 直進・制動の縦力　{wheel[0]:+.2f} N / {wheel[3]:+.2f} N",
            f"- Lateral force / 左旋回・右旋回の横力　{wheel[4]:+.2f} N / {wheel[5]:+.2f} N",
            "- Airborne / 非接地時の縦横力　0 N × 4 wheels × 50 steps",
            "- Read vs control / 読み出し有無で一致　1,000 steps", "",
            f"- Drift / 左右の濡れによる横ずれ　{wet[4]:+.3f} m / {wet[5]:+.3f} m",
            f"- Wake shift / 横風による後流のずれ　{wind[3]:+.3f} m / {wind[4]:+.3f} m",
            "", "These results cover the standalone core. UE integration and the downloaded ZIP are checked separately.",
            "UE実行と公開ZIPの照合は各版の検証Issueに記録します。", ""]
    return "\n".join(out)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("log", type=Path)
    cli.add_argument("commit")
    cli.add_argument("summary", type=Path)
    args = cli.parse_args()
    markdown = report(args.log.read_text(encoding="utf8", errors="replace"), args.commit)
    with args.summary.open("a", encoding="utf8", newline="\n") as dest:
        dest.write(markdown)
    print(markdown)

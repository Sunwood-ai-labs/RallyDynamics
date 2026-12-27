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

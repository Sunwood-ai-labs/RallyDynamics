"""Build bilingual per-ID tracking pages, or check them against GitHub (read-only)."""
import argparse
import csv
import hashlib
import io
import json
import re
import subprocess
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REPO = "Sunwood-ai-labs/RallyDynamics"
WEB = f"https://github.com/{REPO}"
SITE = "https://sunwood-ai-labs.github.io/RallyDynamics"
GUIDE = {"ja": "ja/guide", "en": "guide"}
STATE = {
    "ja": dict(candidate="候補", scheduled="試験予定", partial="一部確認",
               related="関連記録のみ", verified="条件確認済み"),
    "en": dict(candidate="Proposed", scheduled="Test planned", partial="Partial",
               related="Related test only", verified="Criterion met"),
}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def catalog(lang, root=ROOT):
    groups, records = {}, {}
    for kind in ("physics", "feature"):
        source = root / "docs" / GUIDE[lang] / (kind + "-checks.md")
        group = None
        for line in source.read_text(encoding="utf-8").splitlines():
            header = re.fullmatch(r"## (.+) \{#group-(\d+)\}", line)
            if header:
                group = header[2]
                require(groups.setdefault(group, header[1]) == header[1], "Area mismatch " + group)
            if not re.match(r"^\|\s*[PF]\d", line):
                continue
            cols = [v.strip() for v in line.strip("|").split("|")]
            code = cols[0]
            require(group and code not in records, "Duplicate or orphan " + code)
            require(len(cols) == (3 if kind == "physics" else 4) and all(cols)
                    and code.startswith(kind[0].upper()), "Invalid row " + code)
            owner = "physics" if kind == "physics" else {"Core": "core", "本体": "core", "API": "api"}[cols[2]]
            records[code] = dict(group=group, title=cols[1], owner=owner, test=cols[-1], kind=kind)
    return dict(sorted(groups.items())), records


def config():
    def unique(pairs):
        obj = dict(pairs)
        require(len(obj) == len(pairs), "Duplicate key in tracking/checks.json")
        return obj
    return json.loads((ROOT / "tracking/checks.json").read_text(encoding="utf-8"),
                      object_pairs_hook=unique)


def criterion_digest(key, ja, en):
    values = [key] + [entry[1][key][field] for entry in (ja, en)
                      for field in ("owner", "group", "title", "test")]
    return hashlib.sha256("\n".join(values).encode()).hexdigest()


def compile_records(cfg, ja, en, drafts=False):
    expected = {f"P{i:02}" for i in range(1, 65)} | set(cfg["feature_ids"])
    require(len(expected) == 106 and len(cfg["feature_ids"]) == 42, "ID baseline")
    groups = {str(i) for i in range(1, 9)}
    if not drafts:
        mapping = cfg["group_issues"]
        require(set(mapping) == groups and len(set(mapping.values())) == 8
                and all(type(v) is int and v > 15 for v in mapping.values()), "Planning Issues")
    for names, rows in (ja, en):
        require(set(names) == groups and set(rows) == expected,
                f"Catalog mismatch {sorted(expected ^ set(rows))}")
        require(Counter(r["owner"] for r in rows.values()) == dict(physics=64, core=26, api=16),
                "Owner mismatch")
    status = {k: dict(state="candidate") for k in sorted(expected)}
    for key in status:
        require(all(ja[1][key][f] == en[1][key][f] for f in ("owner", "group")),
                "Translation mismatch " + key)
    for tag, plan in cfg["planned"].items():
        ids = [plan[x] for x in ("milestone", "implementation", "validation")]
        require(re.fullmatch(r"v\d+\.\d+\.\d+", tag) and all(type(x) is int and x > 0 for x in ids)
                and ids[1] != ids[2], "Invalid release " + tag)
        for key in plan["ids"]:
            require(key in expected and status[key]["state"] == "candidate", "Duplicate plan " + key)
            status[key] = dict(state="scheduled", tag=tag, **plan)
    for key, fact in cfg["evidence"].items():
        require(key in expected and status[key]["state"] == "candidate", "Evidence conflict " + key)
        require(fact.get("state") in ("verified", "partial", "related")
                and all(fact.get(x) for x in ("tests", "ja", "en", "source", "since", "span",
                                               "simulation_tag", "simulation_run"))
                and type(fact["tests"]) is int and fact["tests"] > 0
                and type(fact["simulation_run"]) is int and fact["simulation_run"] > 0
                and re.fullmatch(r"v\d+\.\d+\.\d+", fact["simulation_tag"])
                and re.fullmatch(r"v\d+\.\d+\.\d+", fact["since"])
                and re.fullmatch(r"tests/[\w-]+\.cpp", fact["source"])
                and (ROOT / fact["source"]).is_file(), "Incomplete evidence " + key)
        if fact["state"] == "verified":
            require(fact.get("result_ci") == fact["simulation_run"]
                    and fact.get("result_tag") == fact["simulation_tag"]
                    and re.fullmatch(r"[0-9a-f]{64}", fact.get("zip_sha256", "")),
                    "Missing verification record " + key)
        require(fact.get("criterion_sha256") == criterion_digest(key, ja, en),
                "Criterion changed " + key)
        status[key] = fact
    return status


def issue_body(group, ja, status, cfg):
    names, rows = ja
    entries = [(k, v) for k, v in rows.items() if v["group"] == group]
    menu = [f"[全体の進捗 #15]({WEB}/issues/15)",
            f"[検証計画]({WEB}/milestone/{cfg['planning_milestone']})"]
    lines = []
    for kind, title in (("physics", "物理"), ("feature", "機能・API")):
        items = [(k, r) for k, r in entries if r["kind"] == kind]
        if not items:
            continue
        menu.append(f"[{title}の条件]({SITE}/ja/guide/{kind}-checks#group-{group})")
        lines.extend([f"## {title}", ""])
        for key, item in items:
            s = status[key]
            owner = dict(core="本体", api="API", physics="物理")[item["owner"]]
            state = STATE["ja"][s["state"]]
            mark = "x" if s["state"] == "verified" else " "
            if "tag" in s:
                state += f" {s['tag']} · 実装 #{s['implementation']} · 検証 #{s['validation']}"
            else:
                if mark == " ":
                    state += "・版未定"
                if "tests" in s:
                    state += f" · {s['since']} の記録 #{s['tests']}"
            lines += [f"- [{mark}] **{key}　{item['title']}**（{owner}）　{state}",
                      f"  - 条件　{item['test']}"]
            if "tests" in s:
                lines += [f"  - 記録　{s['ja']} [試験コード]({WEB}/blob/{s['simulation_tag']}/{s['source']})"
                          f" · 再計測の動画 {s['simulation_tag']} {s['span']}"]
            lines.append("")
    intro = [" · ".join(menu), "", f"この分野の{len(entries)}項目をIDごとに追跡します。"
             "条件をすべて満たす記録がある場合に限ってチェックします。"
             "未チェックの中には部分的に試験した項目もあります。", ""]
    if group == "1":
        intro += ["四輪の計測は v1.5.0 の #7 と #8 で追跡します。外部計器への配信は別に判定します。", ""]
    lines += ["## 更新手順", "",
              "対象版が決まったらIDと実装・検証のIssueを相互にリンクします。"
              "検証Issueには前版との比較、単位付きの数値、グラフ、動画の版と該当秒、未確認点を残します。"
              "失敗時は記録を残して再試験を追加し、配布後にタグと再取得したZIPを照合します。"]
    return dict(title=f"検証計画 {group}/8 · {names[group]}（{len(entries)}項目）",
                body="\n".join(intro + lines))


def drafts_for(cfg):
    ja, en = catalog("ja"), catalog("en")
    states = compile_records(cfg, ja, en, drafts=True)
    return {g: issue_body(g, ja, states, cfg) for g in ja[0]}


def issue(n):
    return f"[#{n}]({WEB}/issues/{n})"


def table_rows(lang, chart, cfg, states):
    names, rows = chart
    jp = lang == "ja"
    for key, item in rows.items():
        group = item["group"]
        number = cfg["group_issues"][group]
        fact = states[key]
        target = fact.get("tag", "")
        check = fact.get("tests", "")
        result = fact.get("result_tag", "")
        yield {
            "id": key, "owner": item["owner"], "group": group, "area": names[group],
            "title": item["title"], "state": fact["state"], "status": STATE[lang][fact["state"]],
            "criterion": item["test"], "group_issue": f"{WEB}/issues/{number}",
            "plan": f"{WEB}/milestone/{cfg['planning_milestone']}", "target": target,
            "target_milestone": f"{WEB}/milestone/{fact['milestone']}" if target else "",
            "implementation": f"{WEB}/issues/{fact['implementation']}" if target else "",
            "validation": f"{WEB}/issues/{fact['validation']}" if target else "",
            "reference_release": fact.get("since", ""),
            "reference_issue": f"{WEB}/issues/{check}" if check else "",
            "record": fact.get(lang, "未検証" if jp else "No qualifying record"),
            "simulation_source": f"{WEB}/blob/{fact['simulation_tag']}/{fact['source']}" if check else "",
            "simulation_ci": f"{WEB}/actions/runs/{fact['simulation_run']}" if check else "",
            "video_reference": f"{fact['simulation_tag']} {fact['span']}" if check else "",
            "verified_tag": result, "zip_sha256": fact.get("zip_sha256", ""),
            "details": f"{SITE}/{GUIDE[lang]}/tracking#{key.lower()}",
        }


def make_page(lang, chart, cfg, states):
    jp = lang == "ja"
    def tr(ja, en):
        return ja if jp else en
    names, rows = chart
    items = list(table_rows(lang, chart, cfg, states))
    counts = Counter(r["state"] for r in items)
    labels = STATE[lang]
    n = len(items)
    guide = "/" + GUIDE[lang]
    ms = cfg["planning_milestone"]
    lines = [
        "<!-- Generated by scripts/tracking.py from the check tables and tracking/checks.json. -->",
        "# " + tr(f"{n}項目の試験状況", f"Tracking {n} checks"),
        "",
        f"[{tr('全体の進捗', 'Progress')} #15]({WEB}/issues/15) · "
        f"[{tr('分野別のIssue', 'Planning issues')}]({WEB}/milestone/{ms}) · "
        f"[{tr('版ごとの計画', 'Release roadmap')}]({guide}/roadmap) · "
        f"[CSV]({SITE}/tracking-{lang}.csv)",
        "",
        tr("IDで検索すると、合格条件、試験予定の版、記録と未確認点を確認できます。"
           "対象版が決まっていない項目も分野別のIssueで追跡します。"
           "チェックはこの条件に限った判定です。未確認の項目にもすでに実装された機能があります。",
           "Search for an ID to find its criterion, target, results and gaps. "
           "The area issues also track checks without a target version. "
           "A check mark applies only to the stated criterion. Unchecked entries may have working code."),
        "",
        " · ".join(f"**{labels[s]}** {counts[s]}" for s in ("verified", "partial", "related", "scheduled", "candidate")),
        "",
        tr("動画時刻は各記録に記した版の映像に対応します。v1.4.0は29秒、v1.6.0は36秒、v1.7.0は51秒、v1.8.0は28秒、v1.9.0は40秒です。"
           "Lは左図、Rは右図です。動画は内部保管で、数値とグラフは公開しています。"
           "「関連記録のみ」は条件そのものを試していません。",
           "Time ranges are relative to each internal recording (29 s for v1.4.0, 36 s for v1.6.0, 51 s for v1.7.0, 28 s for v1.8.0, 40 s for v1.9.0). "
           "L and R identify the left and right plots. Values and charts are public. "
           "Related records test a different behaviour and do not count as passes."),
        "",
        tr("四輪の力と滑りの計測はv1.5.0の", "Follow wheel telemetry for v1.5.0 in ")
        + f"{issue(7)} / {issue(8)}" + tr("で追跡します。", "."),
        "",
        tr("| 分野 | 項目数 | 条件確認済み | Issue |", "| Area | Checks | Criterion met | Issue |"),
        "|---|---:|---:|---|",
    ]
    for g, name in names.items():
        sub = [r for r in items if r["group"] == g]
        met = sum(r["state"] == "verified" for r in sub)
        lines.append(f"| [{name}](#group-{g}) | {len(sub)} | {met} | {issue(cfg['group_issues'][g])} |")
    for g, name in names.items():
        number = cfg["group_issues"][g]
        lines.extend(["", f"## {name} {{#group-{g}}}"])
        for row in items:
            if row["group"] != g:
                continue
            key = row["id"]
            s = states[key]
            title = row["title"]
            section = f"{guide}/{rows[key]['kind']}-checks#group-{g}"
            lines.extend(["", f"### {key} {title} {{#{key.lower()}}}", ""])
            info = [f"**{row['status']}**", issue(number),
                    f"[{tr('元の試験表', 'Test table')}]({section})"]
            if row["target"]:
                info.extend([f"[{row['target']}]({row['target_milestone']})",
                             tr("実装 ", "Implementation ") + issue(s["implementation"]),
                             tr("検証 ", "Validation ") + issue(s["validation"])])
            elif row["state"] != "verified":
                info.append(tr("対象版未定", "Target unassigned"))
            lines.extend([" · ".join(info), "", tr("**合格条件**　", "**Criterion** ") + row["criterion"]])
            if "tests" in s:
                lines.extend(["", tr("**記録**　", "**Record** ") + row["record"], "",
                              f"{s['since']} {issue(s['tests'])} · "
                              f"[{tr('試験コード', 'Source')}]({row['simulation_source']}) · "
                              f"[{tr('数値とグラフ', 'CI charts')}]({row['simulation_ci']}) · "
                              f"{tr('動画', 'Video')} {row['video_reference']}"])
            if row["verified_tag"]:
                tag = row["verified_tag"]
                lines.extend(["", f"[{tag}]({WEB}/releases/tag/{tag}) · ZIP SHA-256 "
                              + chr(96) + row["zip_sha256"] + chr(96)])
    return "\n".join(lines) + "\n"


def exports(cfg, ja, en):
    states = compile_records(cfg, ja, en)
    for lang, data in (("ja", ja), ("en", en)):
        page = make_page(lang, data, cfg, states)
        yield ROOT / "docs" / GUIDE[lang] / "tracking.md", page.encode()
        rows = list(table_rows(lang, data, cfg, states))
        output = io.StringIO(newline="")
        writer = csv.DictWriter(output, fieldnames=rows[0].keys(), lineterminator="\n")
        writer.writeheader()
        for row in rows:
            require(not any(str(v).lstrip().startswith(("=", "+", "-", "@")) for v in row.values()),
                    "Unescaped spreadsheet input " + row["id"])
            writer.writerow(row)
        yield ROOT / f"docs/public/tracking-{lang}.csv", output.getvalue().encode("utf-8-sig")


def verify_github(cfg, issues, milestones):
    groups = cfg["group_issues"]
    plans = drafts_for(cfg)
    ms = cfg["planning_milestone"]
    require(milestones[ms]["state"] == "open", "Planning milestone closed")
    for group, n in groups.items():
        target = issues[n]
        require(target["milestone"]["number"] == ms and target["state"] == "open"
                and "roadmap" in [v["name"] for v in target["labels"]], f"Planning issue #{n}")
        for field in ("title", "body"):
            require(target[field].replace("\r\n", "\n").strip() == plans[group][field].strip(),
                    f"Issue #{n} {field} diverged")
        require(f"#{n}]" in issues[15]["body"], f"Missing index link #{n}")
    for tag, plan in cfg["planned"].items():
        for n in (plan["implementation"], plan["validation"]):
            require(issues[n]["milestone"]["number"] == plan["milestone"]
                    and issues[n]["title"].startswith(tag) and "動画" in issues[n]["body"],
                    f"Release issue #{n}")
    for key, fact in cfg["evidence"].items():
        ref = issues[fact["tests"]]
        require(ref["state"] == "closed" and ref["title"].startswith(fact["since"])
                and fact["source"] in ref["body"] and "動画" in ref["body"], f"Reference {key}")
        if fact["state"] == "verified":
            require(str(fact["result_ci"]) in ref["body"] and fact["result_tag"] in ref["body"],
                    "Missing verification link " + key)


def live(cfg):
    def api(path):
        return json.loads(subprocess.check_output(
            ["gh", "api", f"repos/{REPO}/{path}", "--method", "GET"], timeout=15))
    issues = {r["number"]: r for r in api("issues?state=all&per_page=100") if "pull_request" not in r}
    milestones = {r["number"]: r for r in api("milestones?state=all&per_page=100")}
    expected = {15, *cfg["group_issues"].values(), *(i["tests"] for i in cfg["evidence"].values())}
    for plan in cfg["planned"].values():
        expected.update((plan["implementation"], plan["validation"]))
    for n in sorted(expected - issues.keys()):
        issues[n] = api(f"issues/{n}")
    if cfg["planning_milestone"] not in milestones:
        ms = cfg["planning_milestone"]
        milestones[ms] = api(f"milestones/{ms}")
    verify_github(cfg, issues, milestones)
    digests = {}
    for record in cfg["evidence"].values():
        if record["state"] != "verified":
            continue
        tag = record["result_tag"]
        if tag not in digests:
            release = api(f"releases/tags/{tag}")
            digests[tag] = [a["digest"] for a in release["assets"] if a["name"] == f"RallyDynamics-{tag}.zip"]
        require(digests[tag] == ["sha256:" + record["zip_sha256"]], f"Digest for {tag}")
    print("GitHub check passed for the planning issues, release references and ZIP digests.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="Reject stale files without writing")
    parser.add_argument("--live", action="store_true", help="Read GitHub through gh and compare the issue records")
    args = parser.parse_args()
    cfg = config()
    ja, en = catalog("ja"), catalog("en")
    for path, data in exports(cfg, ja, en):
        if args.check or args.live:
            require(path.read_bytes().replace(b"\r\n", b"\n") == data, "Stale file " + str(path))
        else:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
    print("IDs", len(ja[1]), "groups", len(ja[0]), "JA/EN",
          dict(Counter(r["state"] for r in compile_records(cfg, ja, en).values())))
    if args.live:
        live(cfg)


if __name__ == "__main__":
    main()

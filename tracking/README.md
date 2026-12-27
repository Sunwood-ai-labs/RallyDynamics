# Tracking an acceptance check

Start at [#15](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/15) for release progress or [the ID index](../docs/guide/tracking.md) for one criterion. The eight area issues belong to the [planning milestone](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/9). Keeping them separate from version milestones lets a release close while broader research stays open.

1. Keep each ID in the English and Japanese check tables. The ID stays with its original question, even when the target version changes. Change the two translations together. Preserve the old test and failure record in the validation issue.
2. Assign the ID in [checks.json](checks.json) only when a release has separate implementation and validation issues. Link both issues to the ID and the area issue. Instrumentation work can precede a scheduled check.
3. Record the baseline, tagged input, units, tolerances, graphs, CI run and internal video time range in the validation issue. For a partial check, state exactly what remains and leave the box unchecked. A related result covers a different criterion.
4. After testing, record the measured result in both languages. Include the criterion fingerprint for the conditions actually tested. A change to either language invalidates the previous match. Review the new evidence before changing the fingerprint. For a verified check, record the run ID, tag and SHA-256 of the downloaded source ZIP. Update the area issue and #15.
5. Run the commands below. The generator writes both guide pages and CSVs. CI checks them offline. The live command reads GitHub through the signed-in GitHub CLI. It makes no changes.

```sh
python -B scripts/tracking.py
python -B scripts/test_tracking.py
python -B scripts/tracking.py --check
python -B scripts/tracking.py --live
```

To preview the expected area issue text locally, run the following command. Reconcile edits on GitHub before updating the text. Save earlier measurements and failed comparisons in the corresponding validation issue.

```sh
python -B -c "from scripts.tracking import config,drafts_for; print(drafts_for(config())['1']['body'])"
```

A planning checkbox refers only to the exact criterion on its own line. Release status belongs to the version milestone. The CSV leaves the target empty for unassigned work and the verified tag empty when evidence is incomplete. All video times in the initial records refer to a C++17 rerun of the v1.4.0 ZIP.

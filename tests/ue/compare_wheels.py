"""Check two WheelProbe CSV exports, then emit a synchronized comparison."""
import csv
import hashlib
import json
import math
from pathlib import Path
import struct
import sys


def compare(previous, current, dest):
    fields = dict(fx_n='core_fx', fy_n='core_fy', fz_n='core_fz',
                  kappa='core_k', lateral='core_a', slip='core_s')
    new = {'fx_n', 'fy_n', 'kappa', 'lateral'}
    common = ['fz_n', 'slip', 'speed_kmh']
    keys = ['case', 'step', 'time_s', 'wheel', 'grounded', *fields, 'speed_kmh']
    errors = dict.fromkeys(fields, 0.)
    samples = []
    labels = ['straight', 'brake', 'left', 'right', 'lift']
    forces = {}
    off = []
    with previous.open(encoding='utf8') as prev, current.open(encoding='utf8') as cur:
        a, b = csv.DictReader(prev), csv.DictReader(cur)
        assert a.fieldnames == b.fieldnames
        for case in labels:
            for k in range(1, 1001):
                total = [0., 0., 0.]
                for wheel in ['FL', 'FR', 'RL', 'RR']:
                    old, row = next(a), next(b)
                    assert (row['case'], int(row['step']), row['wheel']) == (case, k, wheel)
                    assert float(row['time_s']) == k / 500
                    assert all(old[x] == '' for x in new)
                    assert all(old[x] == row[x] for x in row.keys() - new), (case, k, wheel)
                    assert all(math.isfinite(float(row[x])) for x in row.keys() - {'case', 'wheel'})
                    for api, ref in fields.items():
                        value = float(row[api])
                        expected = float(row[ref])
                        assert value == struct.unpack('f', struct.pack('f', expected))[0]
                        errors[api] = max(errors[api], abs(value - expected))
                    assert int(row['grounded']) == int(float(row['fz_n']) > 0)
                    if row['grounded'] == '0':
                        assert case == 'lift' and all(float(row[x]) == 0 for x in ('fx_n','fy_n','fz_n'))
                        off.append(k)
                    for i, col in enumerate(('fx_n','fy_n','fz_n')):
                        total[i] += float(row[col])
                    samples.append([row[x] for x in keys] + [old[x] for x in common])
                if k in (120, 250, 251, 500, 1000):
                    forces[f'{case}/{k}'] = total
        assert next(a, None) is None and next(b, None) is None
    assert min(off) == 251 and off.count(251) == 4
    assert forces['straight/120'][0] > 0 > forces['brake/120'][0]
    assert forces['left/120'][1] > 0 > forces['right/120'][1]
    with dest.open('x', encoding='utf8', newline='') as handle:
        writer = csv.writer(handle)
        writer.writerow(keys + ['base_' + x for x in common])
        writer.writerows(samples)
    print(json.dumps(dict(rows=len(samples), peak_abs_error=errors, airborne_samples=len(off),
                          first_air_step=min(off), forces_n=forces,
                          sha256=[hashlib.sha256(p.read_bytes()).hexdigest()
                                  for p in (previous,current,dest)]), indent=2))


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Assertions must be enabled')
    compare(*map(Path, sys.argv[1:]))

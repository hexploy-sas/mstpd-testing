#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Coverage gate for mstp.c without MSTP-only code.

Reads a gcovr JSON report (gcovr --json) of mstp.c, drops the lines and
branches of the functions that only serve MSTP (MSTIs, VID/FID tables,
master port role), and fails if line or branch coverage of the rest is below
the given thresholds. gcovr --exclude-function needs GCC >= 14, hence this
script.

usage: coverage_gate.py <report.json> <min line %> <min branch %>
"""

import json
import re
import sys

# functions that only serve MSTP; mixed functions stay in the count
MSTP_ONLY = re.compile(r'^(MSTP_IN_(create|delete)_msti'
                       r'|MSTP_IN_get_msti_(bridge|port)_status'
                       r'|MSTP_IN_get_mstilist'
                       r'|MSTP_IN_set_mst_config_id'
                       r'|MSTP_IN_set_(vid2fid|fid2mstid|all_vids2fids|all_fids2mstids)'
                       r'|PRTSM_to_MASTER_[A-Z]+'
                       r'|syncMaster|recordMastered|reselectMSTIs)$')


def main():
    report, min_line, min_branch = sys.argv[1], float(sys.argv[2]), float(sys.argv[3])
    data = json.load(open(report))
    f = next(f for f in data['files'] if f['file'].endswith('mstp.c'))

    # a function spans from its first line to the line before the next one
    starts = sorted((fn['lineno'], fn['name']) for fn in f['functions'])
    excluded = set()
    for i, (start, name) in enumerate(starts):
        if MSTP_ONLY.match(name):
            end = starts[i + 1][0] if i + 1 < len(starts) else 1 << 30
            excluded.update(range(start, end))
    names = sorted({n for _, n in starts if MSTP_ONLY.match(n)})

    lines = covered = branches = taken = 0
    for line in f['lines']:
        if line['line_number'] in excluded or line.get('gcovr/noncode'):
            continue
        lines += 1
        covered += line['count'] > 0
        for b in line.get('branches', []):
            branches += 1
            taken += b['count'] > 0

    line_pct = 100.0 * covered / lines
    branch_pct = 100.0 * taken / branches
    print('mstp.c without %d MSTP-only functions (%d lines excluded):'
          % (len(names), len(excluded & {l['line_number'] for l in f['lines']})))
    print('lines: %.1f%% (%d out of %d)' % (line_pct, covered, lines))
    print('branches: %.1f%% (%d out of %d)' % (branch_pct, taken, branches))
    ok = line_pct >= min_line and branch_pct >= min_branch
    if not ok:
        print('below %.0f%% lines / %.0f%% branches' % (min_line, min_branch))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())

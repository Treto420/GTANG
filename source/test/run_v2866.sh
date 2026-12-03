#!/bin/sh
# v2.86.5: ground swaps with a corner neighbour towards the car; v2.86.6: deck joints on tile edges (JoinGaps). Builds the real WTile / EdgeDiff / VoidCount / MeetsFromEdge / JoinGaps
# from ../GtaBeamD1.cpp into a small native test (no Wine, no game): sh run_v2865.sh   (needs g++ and python3)
set -e
cd "$(dirname "$0")"
python3 - ../GtaBeamD1.cpp <<'PY'
import sys
s = open(sys.argv[1]).read()
def block(start):
    i = s.index(start); j = s.index('{', i); d = 0
    for k in range(j, len(s)):
        d += s[k] == '{'; d -= s[k] == '}'
        if d == 0: return s[i:k + 1]
open('/tmp/meets_struct.inc', 'w').write(block('struct WTile\n') + ';\n')
open('/tmp/meets_fns.inc', 'w').write('\n'.join(block(b) for b in ('double EdgeDiff(', 'int VoidCount(', 'bool MeetsFromEdge(', 'int JoinGaps(')))
PY
sed 's#"extracted_struct.inc"#"/tmp/meets_struct.inc"#; s#"extracted_fns.inc"#"/tmp/meets_fns.inc"#' test_meets.cpp > /tmp/test_meets.cpp
g++ -std=c++17 -O1 -o /tmp/test_meets /tmp/test_meets.cpp
/tmp/test_meets && echo "ALL PASS"

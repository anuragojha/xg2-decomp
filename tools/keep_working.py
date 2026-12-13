"""Claude Code Stop hook: while .claude/keep_working exists, refuse to let the
agent end its turn so unattended (overnight) sessions keep making progress.
Turn it off by deleting .claude/keep_working (or telling Claude "stop")."""
import json, os, sys

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
flag = os.path.join(root, '.claude', 'keep_working')
try:
    sys.stdin.read()
except Exception:
    pass
if os.path.exists(flag):
    print(json.dumps({
        "decision": "block",
        "reason": ("Keep-working mode is ON (.claude/keep_working exists). Do not end the turn. "
                   + (open(flag, encoding="utf-8").read().strip() or
                      "Continue the decomp: harvest permuter results (perm/RESULTS*.txt, score-0 outputs), "
                      "work aligned-diff near-misses (tools/adiff.py), draft unmatched functions, commit "
                      "matches with try.py and update docs/NOTES.md.")
                   + " Only stop when the user says stop; then delete .claude/keep_working."),
    }))
sys.exit(0)

#!/bin/sh
# One-time helper. Run it yourself after you create the repository and sign in with: gh auth login
# It turns on Discussions and creates the labels. It changes nothing else.
set -e
REPO=ShaneOPX/flyover-wall
gh api -X PATCH repos/$REPO -f has_discussions=true -f has_issues=true >/dev/null
echo "Issues and Discussions turned on."
python3 - <<'PY'
import subprocess,re
for line in open('.github/labels.yml'):
    m=re.match(r"- \{name: (.*?), color: (\w+), description: (.*)\}",line.strip())
    if m:
        n,c,d=m.groups()
        r=subprocess.run(["gh","label","create",n,"--color",c,"--description",d,"--force","-R","ShaneOPX/flyover-wall"])
PY
echo "Labels created. Now follow docs/REPO_SETUP_GUIDE.md for the steps that must be done in the web page."

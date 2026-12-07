#!/usr/bin/env python3
"""Check every problem page's LeetCode link: slug exists, number matches `lc`, difficulty matches.
Non-LeetCode links get an HTTP status check. Usage: python3 tests/check-links.py"""
import json, pathlib, re, sys, time, urllib.request

ROOT = pathlib.Path(__file__).resolve().parent.parent / "src/content/docs"
UA = "Mozilla/5.0 (link-check)"

def lc_lookup(slug):
    body = json.dumps({"query": "query q($s:String!){question(titleSlug:$s){questionFrontendId difficulty}}", "variables": {"s": slug}}).encode()
    req = urllib.request.Request("https://leetcode.com/graphql", data=body, headers={"Content-Type": "application/json", "Referer": "https://leetcode.com", "User-Agent": UA})
    return json.load(urllib.request.urlopen(req, timeout=20))["data"]["question"]

def status(url):
    try:
        req = urllib.request.Request(url, headers={"User-Agent": UA})
        return urllib.request.urlopen(req, timeout=20).status
    except urllib.error.HTTPError as e:
        return e.code
    except Exception as e:
        return str(e)

bad = 0
for f in sorted(ROOT.rglob("*.mdx")):
    fm = f.read_text().split("---")[1] if f.read_text().startswith("---") else ""
    get = lambda k: (re.search(rf"^{k}:\s*(.+)$", fm, re.M) or [None, None])[1]
    link, lc, diff = get("link"), get("lc"), get("difficulty")
    links = [u for u in [link, get("gfg")] if u]
    for u in links:
        u = u.strip().strip('"')
        m = re.match(r"https://leetcode\.com/problems/([a-z0-9-]+)/?$", u)
        if m:
            q = lc_lookup(m.group(1)); time.sleep(0.3)
            if not q:
                print(f"BAD slug   {f.relative_to(ROOT)}  {u}"); bad += 1; continue
            if u == link.strip().strip('"') and lc and q["questionFrontendId"] != lc.strip():
                print(f"BAD lc     {f.relative_to(ROOT)}  page lc={lc} leetcode={q['questionFrontendId']}"); bad += 1
            if u == link.strip().strip('"') and diff and q["difficulty"].lower() != diff.strip():
                print(f"WARN diff  {f.relative_to(ROOT)}  page={diff} leetcode={q['difficulty']}")
        else:
            s = status(u)
            if s != 200:
                print(f"CHECK {s}  {f.relative_to(ROOT)}  {u}")
                if isinstance(s, int) and s == 404: bad += 1
print("done,", bad, "bad")
sys.exit(1 if bad else 0)

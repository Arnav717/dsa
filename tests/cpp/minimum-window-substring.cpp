#include <bits/stdc++.h>
#include <cassert>
using namespace std;
string brute(string s, string t) {
    vector<int> need(128, 0);
    for (char c : t) need[c]++;
    int n = s.size(), best = INT_MAX, start = 0;
    for (int i = 0; i < n; i++) {
        vector<int> have(128, 0);
        int missing = t.size();                    // chars of t still not covered
        for (int j = i; j < n; j++) {
            if (have[s[j]]++ < need[s[j]]) missing--;
            if (missing == 0) {                    // shortest valid window from i
                if (j - i + 1 < best) { best = j - i + 1; start = i; }
                break;
            }
        }
    }
    return best == INT_MAX ? "" : s.substr(start, best);
}
string minWindow(string s, string t) {
    vector<int> need(128, 0), have(128, 0);
    for (char c : t) need[c]++;
    int required = 0;                              // distinct chars in t
    for (int c = 0; c < 128; c++) if (need[c] > 0) required++;
    int formed = 0, l = 0, best = INT_MAX, start = 0;
    for (int r = 0; r < s.size(); r++) {
        char c = s[r];
        have[c]++;
        if (need[c] > 0 && have[c] == need[c]) formed++;     // c just satisfied
        while (formed == required) {                         // valid: shrink
            if (r - l + 1 < best) { best = r - l + 1; start = l; }
            char d = s[l];
            have[d]--;
            if (need[d] > 0 && have[d] < need[d]) formed--;  // d not satisfied now
            l++;
        }
    }
    return best == INT_MAX ? "" : s.substr(start, best);
}
int main() {
    vector<tuple<string,string,string>> ts = {{"ADOBECODEBANC","ABC","BANC"},{"a","a","a"},{"a","aa",""},{"aa","aa","aa"},{"ab","b","b"},{"cabwefgewcwaefgcf","cae","cwae"}};
    for (auto& [s,t,e] : ts) { assert(brute(s,t)==e); assert(minWindow(s,t)==e); }
    mt19937 rng(17);
    for (int it = 0; it < 4000; it++) { int n = rng()%12+1, m = rng()%4+1; string s, t; for (int i=0;i<n;i++) s += 'a'+rng()%3; for (int i=0;i<m;i++) t += 'a'+rng()%3; string b = brute(s,t), o = minWindow(s,t); assert(b.size()==o.size()); }
    puts("minimum-window-substring ok");
}

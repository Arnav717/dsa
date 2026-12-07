#include <bits/stdc++.h>
#include <cassert>
using namespace std;
bool brute(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    sort(s1.begin(), s1.end());
    for (int i = 0; i + n <= m; i++) {
        string w = s2.substr(i, n);
        sort(w.begin(), w.end());              // same letters  <=>  same sorted string
        if (w == s1) return true;
    }
    return false;
}
bool better(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    if (n > m) return false;
    vector<int> freq1(26, 0), freq2(26, 0);
    for (int i = 0; i < n; i++) {
        freq1[s1[i] - 'a']++;
        freq2[s2[i] - 'a']++;                  // first window of s2
    }
    if (freq1 == freq2) return true;
    for (int i = n; i < m; i++) {
        freq2[s2[i] - 'a']++;                  // incoming char
        freq2[s2[i - n] - 'a']--;              // outgoing char
        if (freq1 == freq2) return true;       // 26 comparisons
    }
    return false;
}
bool checkInclusion(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    if (n > m) return false;
    vector<int> f1(26, 0), f2(26, 0);
    for (int i = 0; i < n; i++) { f1[s1[i] - 'a']++; f2[s2[i] - 'a']++; }
    int matches = 0;                           // letters whose counts agree
    for (int c = 0; c < 26; c++) matches += (f1[c] == f2[c]);
    for (int i = n; i < m; i++) {
        if (matches == 26) return true;
        int in = s2[i] - 'a', out = s2[i - n] - 'a';
        // add the incoming letter
        if (f2[in] == f1[in]) matches--;       // was equal, about to differ
        f2[in]++;
        if (f2[in] == f1[in]) matches++;       // became equal
        // remove the outgoing letter
        if (f2[out] == f1[out]) matches--;
        f2[out]--;
        if (f2[out] == f1[out]) matches++;
    }
    return matches == 26;
}
int main() {
    vector<tuple<string,string,bool>> ts = {{"ab","eidbaooo",true},{"ab","eidboaoo",false},{"abc","ab",false},{"a","a",true},{"adc","dcda",true},{"hello","ooolleoooleh",false},{"aab","baa",true}};
    for (auto& [a,b,e] : ts) { assert(brute(a,b)==e); assert(better(a,b)==e); assert(checkInclusion(a,b)==e); }
    mt19937 rng(5);
    for (int it = 0; it < 5000; it++) { int n = rng()%4+1, m = rng()%10+1; string a, b; for (int i=0;i<n;i++) a += 'a'+rng()%3; for (int i=0;i<m;i++) b += 'a'+rng()%3; bool x = brute(a,b); assert(better(a,b)==x && checkInclusion(a,b)==x); }
    puts("permutation-in-string ok");
}

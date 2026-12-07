#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(string s) {
    int n = s.size(), cnt = 0;
    for (int i = 0; i < n; i++) {
        int seen[3] = {0, 0, 0};
        for (int j = i; j < n; j++) {
            seen[s[j] - 'a'] = 1;                  // 'a', not 'A'
            if (seen[0] + seen[1] + seen[2] == 3) {
                cnt += n - j;                      // s[i..j], s[i..j+1], ..., s[i..n-1]
                break;
            }
        }
    }
    return cnt;
}
int better(string s) {
    int freq[3] = {0, 0, 0};
    int l = 0, cnt = 0;
    for (int r = 0; r < s.size(); r++) {
        freq[s[r] - 'a']++;
        while (freq[0] > 0 && freq[1] > 0 && freq[2] > 0) {   // s[l..r] valid
            freq[s[l] - 'a']--;
            l++;
        }
        cnt += l;    // starts 0 .. l-1 all give a valid substring ending at r
    }
    return cnt;
}
int numberOfSubstrings(string s) {
    int last[3] = {-1, -1, -1};          // latest index of 'a', 'b', 'c'
    int cnt = 0;
    for (int i = 0; i < s.size(); i++) {
        last[s[i] - 'a'] = i;
        int m = min(last[0], min(last[1], last[2]));
        cnt += m + 1;                    // m == -1 adds 0 (some letter missing)
    }
    return cnt;
}
int main() {
    vector<pair<string,int>> ts = {{"abcabc",10},{"aaacb",3},{"abc",1},{"bbacba",9},{"aaa",0}};
    for (auto& [s,e] : ts) { assert(brute(s)==e); assert(better(s)==e); assert(numberOfSubstrings(s)==e); }
    mt19937 rng(13);
    for (int it = 0; it < 4000; it++) { int n = rng()%14+1; string s; for (int i=0;i<n;i++) s += 'a'+rng()%3; int b = brute(s); assert(better(s)==b && numberOfSubstrings(s)==b); }
    puts("number-of-substrings-containing-all-three-characters ok");
}

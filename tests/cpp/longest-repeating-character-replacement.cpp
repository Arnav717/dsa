#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(string s, int k) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++) {
        int freq[26] = {0}, maxf = 0;
        for (int j = i; j < n; j++) {
            maxf = max(maxf, ++freq[s[j] - 'A']);
            int changes = (j - i + 1) - maxf;      // letters that must be replaced
            if (changes > k) break;
            best = max(best, j - i + 1);
        }
    }
    return best;
}
int better(string s, int k) {
    int freq[26] = {0};
    int l = 0, maxf = 0, best = 0;
    for (int r = 0; r < s.size(); r++) {
        maxf = max(maxf, ++freq[s[r] - 'A']);
        while ((r - l + 1) - maxf > k) {           // invalid: shrink
            freq[s[l] - 'A']--;
            l++;
            maxf = 0;
            for (int c = 0; c < 26; c++) maxf = max(maxf, freq[c]);   // rescan
        }
        best = max(best, r - l + 1);
    }
    return best;
}
int characterReplacement(string s, int k) {
    int freq[26] = {0};
    int l = 0, maxf = 0, best = 0;
    for (int r = 0; r < s.size(); r++) {
        maxf = max(maxf, ++freq[s[r] - 'A']);   // maxf never goes down
        if ((r - l + 1) - maxf > k) {           // slide by one, keep the size
            freq[s[l] - 'A']--;
            l++;
        }
        best = max(best, r - l + 1);
    }
    return best;
}
int main() {
    vector<tuple<string,int,int>> ts = {{"ABAB",2,4},{"AABABBA",1,4},{"AABABBA",2,5},{"AAABBCCD",2,5},{"A",0,1},{"ABCDE",0,1},{"AAAA",2,4}};
    for (auto& [s,k,e] : ts) { assert(brute(s,k)==e); assert(better(s,k)==e); assert(characterReplacement(s,k)==e); }
    mt19937 rng(6);
    for (int it = 0; it < 5000; it++) { int n = rng()%14+1; string s; for (int i=0;i<n;i++) s += 'A'+rng()%3; int k = rng()%4; int b = brute(s,k); assert(better(s,k)==b && characterReplacement(s,k)==b); }
    puts("longest-repeating-character-replacement ok");
}

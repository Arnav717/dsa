#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(string s, int k) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++) {
        vector<int> freq(256, 0);
        int distinct = 0;
        for (int j = i; j < n; j++) {
            if (freq[(unsigned char)s[j]]++ == 0) distinct++;
            if (distinct > k) break;
            best = max(best, j - i + 1);
        }
    }
    return best;
}
int lengthOfLongestSubstringKDistinct(string s, int k) {
    vector<int> freq(256, 0);
    int l = 0, distinct = 0, best = 0;
    for (int r = 0; r < s.size(); r++) {
        if (freq[(unsigned char)s[r]]++ == 0) distinct++;    // new char in window
        while (distinct > k) {                               // too many: shrink
            if (--freq[(unsigned char)s[l]] == 0) distinct--;
            l++;
        }
        best = max(best, r - l + 1);
    }
    return best;
}
int longestKSubstr(string &s, int k) {
    vector<int> freq(26, 0);
    int l = 0, distinct = 0, best = -1;
    for (int r = 0; r < s.size(); r++) {
        if (freq[s[r] - 'a']++ == 0) distinct++;
        while (distinct > k) {
            if (--freq[s[l] - 'a'] == 0) distinct--;
            l++;
        }
        if (distinct == k) best = max(best, r - l + 1);      // only exactly k counts
    }
    return best;
}
int bruteExact(string s, int k) {
    int n = s.size(), best = -1;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) { set<char> st(s.begin()+i, s.begin()+j+1); if ((int)st.size()==k) best = max(best, j-i+1); }
    return best;
}
int main() {
    vector<tuple<string,int,int>> ts = {{"eceba",2,3},{"aa",1,2},{"a",0,0},{"",3,0},{"aabacbebebe",3,7},{"abc",5,3}};
    for (auto& [s,k,e] : ts) { assert(brute(s,k)==e); assert(lengthOfLongestSubstringKDistinct(s,k)==e); }
    vector<tuple<string,int,int>> te = {{"aabacbebebe",3,7},{"aaaa",2,-1},{"aabaaab",2,7}};
    for (auto& [s,k,e] : te) { assert(bruteExact(s,k)==e); assert(longestKSubstr(s,k)==e); }
    mt19937 rng(8);
    for (int it = 0; it < 4000; it++) { int n = rng()%12; string s; for (int i=0;i<n;i++) s += 'a'+rng()%4; int k = rng()%5; assert(lengthOfLongestSubstringKDistinct(s,k)==brute(s,k)); if (k>0) assert(longestKSubstr(s,k)==bruteExact(s,k)); }
    puts("longest-substring-with-at-most-k-distinct-characters ok");
}

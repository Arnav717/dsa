#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// Every approach from the page, verbatim, one namespace each (a1 = first on the page).
namespace a1 {
bool isPal(const string& s, int l, int r) {
    while (l < r) {
        if (s[l] != s[r]) return false;
        l++;
        r--;
    }
    return true;
}

bool validPalindrome(string s) {
    if (isPal(s, 0, s.size() - 1)) return true;
    for (int k = 0; k < s.size(); k++) {
        string t = s.substr(0, k) + s.substr(k + 1);   // s without s[k]
        if (isPal(t, 0, t.size() - 1)) return true;
    }
    return false;
}
}  // namespace a1
namespace a2 {
bool isPal(const string& s, int l, int r) {
    while (l < r) {
        if (s[l] != s[r]) return false;
        l++;
        r--;
    }
    return true;
}

bool validPalindrome(string s) {
    int l = 0, r = s.size() - 1;
    while (l < r) {
        if (s[l] != s[r])                       // one of these two must go
            return isPal(s, l + 1, r) || isPal(s, l, r - 1);
        l++;
        r--;
    }
    return true;
}
}  // namespace a2
// the "pick one side" greedy that the page warns about
bool greedyOneSide(string s) {
    int l = 0, r = s.size() - 1;
    bool used = false;
    while (l < r) {
        if (s[l] == s[r]) { l++; r--; continue; }
        if (used) return false;
        used = true;
        if (s[l + 1] == s[r]) l++; else r--;
    }
    return true;
}
int main() {
    mt19937 rng(680);
    vector<pair<string,bool>> T = {{"aba", true}, {"abca", true}, {"abc", false}, {"cbbcc", true}, {"a", true},
                                   {"abbab", true}};
    for (auto& [s, e] : T) { assert(a1::validPalindrome(s) == e); assert(a2::validPalindrome(s) == e); }
    assert(!greedyOneSide("abbab"));
    assert(!a2::isPal("bc", 0, 1) && a2::isPal("bb", 0, 1));
    for (int t = 0; t < 5000; t++) {
        int n = rng() % 10 + 1;
        string s;
        for (int i = 0; i < n; i++) s += 'a' + rng() % 3;
        assert(a1::validPalindrome(s) == a2::validPalindrome(s));
    }
    puts("valid-palindrome-ii ok");
}

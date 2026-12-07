#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// Every approach from the page, verbatim, one namespace each (a1 = first on the page).
namespace a1 {
bool isPalindrome(string s) {
    string t;
    for (char c : s)
        if (isalnum((unsigned char)c)) t += tolower((unsigned char)c);
    string rev(t.rbegin(), t.rend());
    return t == rev;
}
}  // namespace a1
namespace a2 {
bool isPalindrome(string s) {
    int l = 0, r = s.size() - 1;
    while (l < r) {
        while (l < r && !isalnum((unsigned char)s[l])) l++;   // skip junk on the left
        while (l < r && !isalnum((unsigned char)s[r])) r--;   // skip junk on the right
        if (tolower((unsigned char)s[l]) != tolower((unsigned char)s[r]))
            return false;
        l++;
        r--;
    }
    return true;
}
}  // namespace a2
int main() {
    mt19937 rng(125);
    vector<pair<string,bool>> T = {{"A man, a plan, a canal: Panama", true}, {"race a car", false}, {" ", true},
                                   {"0P", false}, {".,", true}, {"ab_a", true}, {"a", true}};
    for (auto& [s, e] : T) { assert(a1::isPalindrome(s) == e); assert(a2::isPalindrome(s) == e); }
    const string alpha = "aAbB1 ,:";
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 10 + 1;
        string s;
        for (int i = 0; i < n; i++) s += alpha[rng() % alpha.size()];
        assert(a1::isPalindrome(s) == a2::isPalindrome(s));
    }
    puts("valid-palindrome ok");
}

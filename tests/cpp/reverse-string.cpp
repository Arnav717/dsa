#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// Every approach from the page, verbatim, one namespace each (a1 = first on the page).
namespace a1 {
void reverseString(vector<char>& s) {
    int n = s.size();
    vector<char> tmp(n);
    for (int i = 0; i < n; i++) tmp[i] = s[n - 1 - i];   // read s from the back
    for (int i = 0; i < n; i++) s[i] = tmp[i];
}
}  // namespace a1
namespace a2 {
void reverseString(vector<char>& s) {
    int l = 0, r = s.size() - 1;
    while (l < r) {
        swap(s[l], s[r]);
        l++;
        r--;
    }
}
}  // namespace a2
int main() {
    mt19937 rng(344);
    auto check = [](vector<char> in, vector<char> want) {
        auto a = in; a1::reverseString(a); assert(a == want);
        auto b = in; a2::reverseString(b); assert(b == want);
    };
    check({'h','e','l','l','o'}, {'o','l','l','e','h'});
    check({'H','a','n','n','a','h'}, {'h','a','n','n','a','H'});
    check({'x'}, {'x'});
    for (int t = 0; t < 1000; t++) {
        int n = rng() % 12 + 1;
        vector<char> s(n);
        for (auto& c : s) c = 'a' + rng() % 26;
        vector<char> want(s.rbegin(), s.rend());
        check(s, want);
    }
    puts("reverse-string ok");
}

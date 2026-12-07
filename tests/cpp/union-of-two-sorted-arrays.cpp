#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
vector<int> findUnion(vector<int>& a, vector<int>& b) {
    set<int> st;                       // unique + sorted for free
    for (int x : a) st.insert(x);
    for (int x : b) st.insert(x);
    return vector<int>(st.begin(), st.end());
}
}
namespace optimal {
vector<int> findUnion(vector<int>& a, vector<int>& b) {
    vector<int> res;
    int i = 0, j = 0, n1 = a.size(), n2 = b.size();
    while (i < n1 || j < n2) {
        int x;
        if (j == n2 || (i < n1 && a[i] <= b[j])) x = a[i++];   // take the smaller front
        else x = b[j++];
        if (res.empty() || res.back() != x)                     // skip repeats
            res.push_back(x);
    }
    return res;
}
}
int main() {
    struct C { vector<int> a, b, e; };
    vector<C> T = {{{1, 2, 3, 4, 6}, {3, 6, 7, 8}, {1, 2, 3, 4, 6, 7, 8}}, {{1, 1, 2, 3}, {2, 2, 4}, {1, 2, 3, 4}}, {{1, 2, 3, 4, 5}, {1, 2, 3, 6, 7}, {1, 2, 3, 4, 5, 6, 7}}, {{2, 2, 3, 4, 5}, {1, 1, 2, 3, 4}, {1, 2, 3, 4, 5}}, {{}, {1, 1}, {1}}};
    for (auto& c : T) { assert(brute::findUnion(c.a, c.b) == c.e); assert(optimal::findUnion(c.a, c.b) == c.e); }
    mt19937 rng(10);
    for (int t = 0; t < 5000; t++) {
        int n1 = rng() % 7, n2 = rng() % 7; vector<int> a(n1), b(n2);
        for (auto& v : a) v = rng() % 6;
        for (auto& v : b) v = rng() % 6;
        sort(a.begin(), a.end()); sort(b.begin(), b.end());
        assert(brute::findUnion(a, b) == optimal::findUnion(a, b));
    }
    puts("union-of-two-sorted-arrays ok");
}

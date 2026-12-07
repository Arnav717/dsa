#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& fruits) {
    int n = fruits.size(), best = 0;
    for (int i = 0; i < n; i++) {
        set<int> types;
        for (int j = i; j < n; j++) {
            types.insert(fruits[j]);           // fruits[j], not fruits[i]
            if (types.size() > 2) break;       // third type: stop
            best = max(best, j - i + 1);
        }
    }
    return best;
}
int totalFruit(vector<int>& fruits) {
    unordered_map<int, int> cnt;               // type -> how many in the window
    int l = 0, best = 0;
    for (int r = 0; r < fruits.size(); r++) {
        cnt[fruits[r]]++;                      // expand
        while (cnt.size() > 2) {               // 3 types: shrink
            if (--cnt[fruits[l]] == 0) cnt.erase(fruits[l]);
            l++;
        }
        best = max(best, r - l + 1);
    }
    return best;
}
int neverShrink(vector<int>& fruits) {
    unordered_map<int, int> cnt;
    int l = 0;
    for (int r = 0; r < fruits.size(); r++) {
        cnt[fruits[r]]++;
        if (cnt.size() > 2) {                  // slide by one instead of shrinking
            if (--cnt[fruits[l]] == 0) cnt.erase(fruits[l]);
            l++;
        }
    }
    return fruits.size() - l;
}
int main() {
    vector<pair<vector<int>,int>> ts = {{{1,2,1},3},{{0,1,2,2},3},{{1,2,3,2,2},4},{{3,3,3,1,2,1,1,2,3,3,4},5},{{1,2,1,2,3,2,2},4},{{7},1}};
    for (auto& [a,e] : ts) { assert(brute(a)==e); assert(totalFruit(a)==e); assert(neverShrink(a)==e); }
    mt19937 rng(4);
    for (int it = 0; it < 4000; it++) { int n = rng()%14+1; vector<int> a(n); for (auto& x : a) x = rng()%4; int b = brute(a); assert(totalFruit(a)==b && neverShrink(a)==b); }
    puts("fruit-into-baskets ok");
}

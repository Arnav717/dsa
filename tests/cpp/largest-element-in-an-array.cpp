#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int largest(vector<int>& arr) {
    sort(arr.begin(), arr.end());   // smallest ... largest
    return arr.back();              // last one is the biggest
}
}
namespace optimal {
int largest(vector<int>& arr) {
    int best = arr[0];              // first element is the best so far
    for (int i = 1; i < arr.size(); i++)
        if (arr[i] > best) best = arr[i];
    return best;
}
}
int main() {
    vector<pair<vector<int>, int>> T = {{{1, 8, 7, 56, 90}, 90}, {{5, 5, 5, 5}, 5}, {{10}, 10}, {{-3, -7, -1, -9}, -1}, {{3, 9, 2, 9, 1}, 9}};
    for (auto& [a, e] : T) { auto x = a; assert(brute::largest(x) == e); x = a; assert(optimal::largest(x) == e); }
    mt19937 rng(1);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& v : a) v = (int)(rng() % 41) - 20;
        auto x = a, y = a; assert(brute::largest(x) == optimal::largest(y));
    }
    puts("largest-element-in-an-array ok");
}

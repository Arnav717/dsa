#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int maxProfit(vector<int>& prices) {
    int n = prices.size(), best = 0;
    for (int i = 0; i < n; i++)              // buy day
        for (int j = i + 1; j < n; j++)      // sell day, always later
            best = max(best, prices[j] - prices[i]);
    return best;
}
}
namespace optimal {
int maxProfit(vector<int>& prices) {
    int minPrice = INT_MAX, best = 0;
    for (int i = 0; i < prices.size(); i++) {
        minPrice = min(minPrice, prices[i]);           // cheapest day so far
        best = max(best, prices[i] - minPrice);        // sell today?
    }
    return best;
}
}
int main() {
    vector<pair<vector<int>, int>> T = {{{7, 1, 5, 3, 6, 4}, 5}, {{7, 6, 4, 3, 1}, 0}, {{5}, 0}, {{2, 4, 1}, 2}, {{3, 3, 3}, 0}, {{2, 1, 2, 0, 1}, 1}};
    for (auto& [a, e] : T) { auto x = a; assert(brute::maxProfit(x) == e); assert(optimal::maxProfit(x) == e); }
    mt19937 rng(17);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 20;
        assert(brute::maxProfit(a) == optimal::maxProfit(a));
    }
    puts("best-time-to-buy-and-sell-stock ok");
}

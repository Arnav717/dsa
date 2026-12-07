#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int go(vector<int>& prices, int day, bool holding) {
    if (day == prices.size()) return 0;
    int skip = go(prices, day + 1, holding);                       // do nothing today
    int act = holding ? prices[day] + go(prices, day + 1, false)   // sell today
                      : -prices[day] + go(prices, day + 1, true);  // buy today
    return max(skip, act);
}
int maxProfit(vector<int>& prices) {
    return go(prices, 0, false);
}
}
namespace better {
int maxProfit(vector<int>& prices) {
    int free = 0;               // best profit so far, holding no share
    int hold = INT_MIN / 2;     // best profit so far, holding one share
    for (int p : prices) {
        int newFree = max(free, hold + p);   // keep resting, or sell today
        int newHold = max(hold, free - p);   // keep holding, or buy today
        free = newFree;
        hold = newHold;
    }
    return free;
}
}
namespace optimal {
int maxProfit(vector<int>& prices) {
    int profit = 0;
    for (int i = 1; i < prices.size(); i++)
        if (prices[i] > prices[i - 1])       // every rise is money on the table
            profit += prices[i] - prices[i - 1];
    return profit;
}
}
namespace note {
int maxProfit(vector<int>& prices) {
    vector<int> diff(prices.size());
    for (int i = 1; i < prices.size(); i++) {
        diff[i] = prices[i] - prices[i - 1];
    }
    int high = 0;
    for (int i = 0; i < diff.size(); i++) {
        high = max(high + diff[i], high);
    }
    return high;
}
}
int main() {
    vector<pair<vector<int>, int>> T = {{{7, 1, 5, 3, 6, 4}, 7}, {{1, 2, 3, 4, 5}, 4}, {{7, 6, 4, 3, 1}, 0}, {{5}, 0}, {{2, 1, 2, 0, 1}, 2}};
    for (auto& [a, e] : T) { auto x = a; assert(brute::maxProfit(x) == e); assert(better::maxProfit(x) == e); assert(optimal::maxProfit(x) == e); assert(note::maxProfit(x) == e); }
    mt19937 rng(18);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 20;
        int b = brute::maxProfit(a); assert(b == better::maxProfit(a) && b == optimal::maxProfit(a) && b == note::maxProfit(a));
    }
    puts("best-time-to-buy-and-sell-stock-ii ok");
}

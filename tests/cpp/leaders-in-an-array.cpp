#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
vector<int> leaders(vector<int>& arr) {
    int n = arr.size();
    vector<int> ans;
    for (int i = 0; i < n; i++) {
        bool leader = true;
        for (int j = i + 1; j < n; j++)
            if (arr[j] > arr[i]) { leader = false; break; }   // someone bigger on the right
        if (leader) ans.push_back(arr[i]);
    }
    return ans;
}
}
namespace optimal {
vector<int> leaders(vector<int>& arr) {
    vector<int> ans;
    int maxi = INT_MIN;                      // biggest value seen to the right
    for (int i = (int)arr.size() - 1; i >= 0; i--) {
        if (arr[i] >= maxi) {                // nothing on its right beats it
            ans.push_back(arr[i]);
            maxi = arr[i];
        }
    }
    reverse(ans.begin(), ans.end());         // we collected right to left
    return ans;
}
}
int main() {
    vector<pair<vector<int>, vector<int>>> T = {{{16, 17, 4, 3, 5, 2}, {17, 5, 2}}, {{10, 22, 12, 3, 0, 6}, {22, 12, 6}}, {{10, 4, 2, 4, 1}, {10, 4, 4, 1}}, {{5, 10, 20, 40}, {40}}, {{30, 10, 10, 5}, {30, 10, 10, 5}}, {{7}, {7}}};
    for (auto& [a, e] : T) { auto x = a; assert(brute::leaders(x) == e); assert(optimal::leaders(x) == e); }
    mt19937 rng(14);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& v : a) v = (int)(rng() % 9) - 4;
        assert(brute::leaders(a) == optimal::leaders(a));
    }
    puts("leaders-in-an-array ok");
}

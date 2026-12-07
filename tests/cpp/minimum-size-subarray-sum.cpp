#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(int target, vector<int>& nums) {
    int n = nums.size(), best = INT_MAX;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            if (sum >= target) {               // shortest window starting at i
                best = min(best, j - i + 1);
                break;
            }
        }
    }
    return best == INT_MAX ? 0 : best;
}
int better(int target, vector<int>& nums) {
    int n = nums.size(), best = INT_MAX;
    vector<long long> pre(n + 1, 0);           // increasing, because nums are positive
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
    for (int i = 0; i < n; i++) {
        // first end e with pre[e] - pre[i] >= target
        auto it = lower_bound(pre.begin(), pre.end(), pre[i] + target);
        if (it != pre.end()) best = min(best, int(it - pre.begin()) - i);
    }
    return best == INT_MAX ? 0 : best;
}
int minSubArrayLen(int target, vector<int>& nums) {
    int l = 0, sum = 0, best = INT_MAX;
    for (int r = 0; r < nums.size(); r++) {
        sum += nums[r];                        // expand
        while (sum >= target) {                // valid: record, then shrink
            best = min(best, r - l + 1);
            sum -= nums[l];
            l++;
        }
    }
    return best == INT_MAX ? 0 : best;
}
int main() {
    struct T { int t; vector<int> a; int e; };
    vector<T> ts = {{7,{2,3,1,2,4,3},2},{4,{1,4,4},1},{11,{1,1,1,1,1,1,1,1},0},{15,{1,2,3,4,5},5},{3,{5},1}};
    for (auto& t : ts) { assert(brute(t.t,t.a)==t.e); assert(better(t.t,t.a)==t.e); assert(minSubArrayLen(t.t,t.a)==t.e); }
    mt19937 rng(9);
    for (int it = 0; it < 4000; it++) { int n = rng()%12+1; vector<int> a(n); for (auto& x : a) x = rng()%6+1; int tg = rng()%30+1; int b = brute(tg,a); assert(better(tg,a)==b && minSubArrayLen(tg,a)==b); }
    puts("minimum-size-subarray-sum ok");
}

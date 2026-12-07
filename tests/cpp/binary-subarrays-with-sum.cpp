#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& nums, int goal) {
    int n = nums.size(), cnt = 0;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            if (sum == goal) cnt++;
            if (sum > goal) break;             // only 0/1 values: sum never drops
        }
    }
    return cnt;
}
int better(vector<int>& nums, int goal) {
    unordered_map<int, int> seen;              // prefix sum -> how many times
    seen[0] = 1;                               // empty prefix
    int pre = 0, cnt = 0;
    for (int x : nums) {
        pre += x;
        if (seen.count(pre - goal)) cnt += seen[pre - goal];
        seen[pre]++;
    }
    return cnt;
}
int countAtMost(vector<int>& nums, int goal) {
    if (goal < 0) return 0;                    // no subarray has a negative sum
    int l = 0, sum = 0, cnt = 0;
    for (int r = 0; r < nums.size(); r++) {
        sum += nums[r];
        while (sum > goal) {                   // shrink until valid
            sum -= nums[l];
            l++;
        }
        cnt += r - l + 1;                      // subarrays ending at r: starts l..r
    }
    return cnt;
}
int numSubarraysWithSum(vector<int>& nums, int goal) {
    return countAtMost(nums, goal) - countAtMost(nums, goal - 1);
}
int main() {
    struct T { vector<int> a; int g, e; };
    vector<T> ts = {{{1,0,1,0,1},2,4},{{0,0,0,0,0},0,15},{{1,0,1},2,1},{{1,1,1},4,0},{{0,1,0},1,4}};
    for (auto& t : ts) { assert(brute(t.a,t.g)==t.e); assert(better(t.a,t.g)==t.e); assert(numSubarraysWithSum(t.a,t.g)==t.e); }
    { vector<int> a = {1,0,1,0,1}; assert(countAtMost(a,2)==14); assert(countAtMost(a,1)==10); }
    mt19937 rng(2);
    for (int it = 0; it < 4000; it++) { int n = rng()%14+1; vector<int> a(n); for (auto& x : a) x = rng()%2; int g = rng()%(n+1); int b = brute(a,g); assert(better(a,g)==b && numSubarraysWithSum(a,g)==b); }
    puts("binary-subarrays-with-sum ok");
}

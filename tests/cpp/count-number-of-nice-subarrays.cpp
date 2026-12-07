#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& nums, int k) {
    int n = nums.size(), cnt = 0;
    for (int i = 0; i < n; i++) {
        int odd = 0;
        for (int j = i; j < n; j++) {
            odd += nums[j] % 2;
            if (odd == k) cnt++;
            if (odd > k) break;
        }
    }
    return cnt;
}
int better(vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> seen(n + 1, 0);                // seen[p] = prefixes with p odd numbers
    seen[0] = 1;
    int odd = 0, cnt = 0;
    for (int x : nums) {
        odd += x % 2;
        if (odd >= k) cnt += seen[odd - k];
        seen[odd]++;
    }
    return cnt;
}
int countAtMost(vector<int>& nums, int k) {
    if (k < 0) return 0;
    int l = 0, odd = 0, cnt = 0;
    for (int r = 0; r < nums.size(); r++) {
        odd += nums[r] % 2;                    // 1 if odd, 0 if even
        while (odd > k) {
            odd -= nums[l] % 2;
            l++;
        }
        cnt += r - l + 1;
    }
    return cnt;
}
int numberOfSubarrays(vector<int>& nums, int k) {
    return countAtMost(nums, k) - countAtMost(nums, k - 1);
}
int main() {
    struct T { vector<int> a; int k, e; };
    vector<T> ts = {{{1,1,2,1,1},3,2},{{2,4,6},1,0},{{2,2,2,1,2,2,1,2,2,2},2,16},{{1},1,1}};
    for (auto& t : ts) { assert(brute(t.a,t.k)==t.e); assert(better(t.a,t.k)==t.e); assert(numberOfSubarrays(t.a,t.k)==t.e); }
    mt19937 rng(12);
    for (int it = 0; it < 4000; it++) { int n = rng()%14+1; vector<int> a(n); for (auto& x : a) x = rng()%9+1; int k = rng()%n+1; int b = brute(a,k); assert(better(a,k)==b && numberOfSubarrays(a,k)==b); }
    puts("count-number-of-nice-subarrays ok");
}

#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& nums, int k) {
    int n = nums.size(), best = 0;
    for (int i = 0; i < n; i++) {
        int zeros = 0;
        for (int j = i; j < n; j++) {
            if (nums[j] == 0) zeros++;
            if (zeros > k) break;              // too many flips needed
            best = max(best, j - i + 1);
        }
    }
    return best;
}
int longestOnes(vector<int>& nums, int k) {
    int l = 0, zeros = 0, best = 0;
    for (int r = 0; r < nums.size(); r++) {
        if (nums[r] == 0) zeros++;             // expand
        while (zeros > k) {                    // shrink until valid
            if (nums[l] == 0) zeros--;
            l++;
        }
        best = max(best, r - l + 1);
    }
    return best;
}
int neverShrink(vector<int>& nums, int k) {
    int l = 0, zeros = 0;
    for (int r = 0; r < nums.size(); r++) {
        if (nums[r] == 0) zeros++;
        if (zeros > k) {                       // slide: drop exactly one from the left
            if (nums[l] == 0) zeros--;
            l++;
        }
    }
    return nums.size() - l;                    // window size never went down
}
int main() {
    struct T { vector<int> a; int k, e; };
    vector<T> ts = {{{1,1,1,0,0,0,1,1,1,1,0},2,6},{{0,0,1,1,0,0,1,1,1,0,1,1,0,0,0,1,1,1,1},3,10},{{0,0,0},0,0},{{1,1,1},0,3},{{0,0,0},5,3},{{1,0,1,1,0},1,4}};
    for (auto& t : ts) { assert(brute(t.a,t.k)==t.e); assert(longestOnes(t.a,t.k)==t.e); assert(neverShrink(t.a,t.k)==t.e); }
    mt19937 rng(21);
    for (int it = 0; it < 4000; it++) { int n = rng()%14+1; vector<int> a(n); for (auto& x : a) x = rng()%2; int k = rng()%(n+1); int b = brute(a,k); assert(longestOnes(a,k)==b && neverShrink(a,k)==b); }
    puts("max-consecutive-ones-iii ok");
}

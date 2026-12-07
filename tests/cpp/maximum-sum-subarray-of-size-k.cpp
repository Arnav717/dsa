#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& arr, int k) {
    int n = arr.size(), best = INT_MIN;
    for (int i = 0; i + k <= n; i++) {       // every window start
        int sum = 0;
        for (int j = i; j < i + k; j++) sum += arr[j];
        best = max(best, sum);
    }
    return best;
}
int better(vector<int>& arr, int k) {
    int n = arr.size();
    vector<long long> pre(n + 1, 0);           // pre[i] = sum of first i elements
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + arr[i];
    long long best = LLONG_MIN;
    for (int i = 0; i + k <= n; i++)
        best = max(best, pre[i + k] - pre[i]); // sum of arr[i .. i+k-1]
    return best;
}
int maxSubarraySum(vector<int>& arr, int k) {
    int sum = 0;
    for (int i = 0; i < k; i++) sum += arr[i];   // first window
    int best = sum;
    for (int r = k; r < arr.size(); r++) {
        sum += arr[r];        // new element enters on the right
        sum -= arr[r - k];    // oldest element leaves on the left
        best = max(best, sum);
    }
    return best;
}
int main() {
    struct T { vector<int> a; int k, e; };
    vector<T> ts = {{{100,200,300,400},2,700},{{1,4,2,10,23,3,1,0,20},4,39},{{100,200,300,400},1,400},{{2,1,5,1,3,2},3,9},{{5},1,5},{{-3,-1,-2},2,-3}};
    for (auto& t : ts) { assert(brute(t.a,t.k)==t.e); assert(better(t.a,t.k)==t.e); assert(maxSubarraySum(t.a,t.k)==t.e); }
    mt19937 rng(11);
    for (int it = 0; it < 3000; it++) { int n = rng()%12+1; vector<int> a(n); for (auto& x : a) x = (int)(rng()%21)-10; int k = rng()%n+1; int b = brute(a,k); assert(better(a,k)==b && maxSubarraySum(a,k)==b); }
    puts("maximum-sum-subarray-of-size-k ok");
}

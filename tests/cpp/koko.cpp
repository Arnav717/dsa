#include <bits/stdc++.h>
#include <cassert>
using namespace std;
long long hoursAt(vector<int>& piles, int k) {
    long long h = 0;
    for (int p : piles) h += p / k + (p % k != 0);   // ceil(p / k) without overflow
    return h;
}
int brute(vector<int>& piles, int h) {
    int mx = *max_element(piles.begin(), piles.end());
    for (int k = 1; k <= mx; k++)
        if (hoursAt(piles, k) <= h) return k;
    return mx;
}
int minEatingSpeed(vector<int>& piles, int h) {
    int lo = 1, hi = *max_element(piles.begin(), piles.end());
    int ans = hi;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (hoursAt(piles, mid) <= h) {
            ans = mid;      // mid works, try slower
            hi = mid - 1;
        } else {
            lo = mid + 1;   // too slow, eat faster
        }
    }
    return ans;
}
int main(){
    vector<tuple<vector<int>,int,int>> T={{{3,6,7,11},8,4},{{30,11,23,4,20},5,30},{{30,11,23,4,20},6,23},{{1000000000},2,500000000}};
    for(auto&[a,h,e]:T){auto x=a; assert(minEatingSpeed(x,h)==e); if(e<1000) assert(brute(x,h)==e);}
    vector<int> big(10000, 1000000000); assert(minEatingSpeed(big, 1000000000)==10000); assert(minEatingSpeed(*new vector<int>{1000000000,999999999}, 2)==1000000000); // hours stays in long long
    puts("koko ok");
}

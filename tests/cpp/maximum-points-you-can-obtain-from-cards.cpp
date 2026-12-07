#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& cardPoints, int k) {
    int n = cardPoints.size(), best = 0;
    for (int x = 0; x <= k; x++) {             // x cards from the left, k - x from the right
        int sum = 0;
        for (int i = 0; i < x; i++) sum += cardPoints[i];
        for (int i = 0; i < k - x; i++) sum += cardPoints[n - 1 - i];
        best = max(best, sum);
    }
    return best;
}
int maxScore(vector<int>& cardPoints, int k) {
    int n = cardPoints.size();
    int lsum = 0, rsum = 0;
    for (int i = 0; i < k; i++) lsum += cardPoints[i];   // take all k from the left
    int best = lsum;
    int rindex = n - 1;
    for (int i = k - 1; i >= 0; i--) {   // give back one left card, take one right card
        lsum -= cardPoints[i];
        rsum += cardPoints[rindex];
        rindex--;
        best = max(best, lsum + rsum);
    }
    return best;
}
int middleWindow(vector<int>& cardPoints, int k) {
    int n = cardPoints.size(), w = n - k;      // cards we leave behind
    int total = 0;
    for (int x : cardPoints) total += x;
    if (w == 0) return total;
    int sum = 0;
    for (int i = 0; i < w; i++) sum += cardPoints[i];
    int minMid = sum;
    for (int r = w; r < n; r++) {
        sum += cardPoints[r] - cardPoints[r - w];
        minMid = min(minMid, sum);
    }
    return total - minMid;
}
int main() {
    struct T { vector<int> a; int k, e; };
    vector<T> ts = {{{1,2,3,4,5,6,1},3,12},{{2,2,2},2,4},{{9,7,7,9,7,7,9},7,55},{{6,2,3,4,7,2,1,7,1},4,16},{{1,1000,1},1,1},{{1,79,80,1,1,1,200,1},3,202},{{2,100,1,1,1,3},2,102}};
    for (auto& t : ts) { assert(brute(t.a,t.k)==t.e); assert(maxScore(t.a,t.k)==t.e); assert(middleWindow(t.a,t.k)==t.e); }
    mt19937 rng(14);
    for (int it = 0; it < 3000; it++) { int n = rng()%10+1; vector<int> a(n); for (auto& x : a) x = rng()%20+1; int k = rng()%n+1; int b = brute(a,k); assert(maxScore(a,k)==b && middleWindow(a,k)==b); }
    puts("maximum-points-you-can-obtain-from-cards ok");
}

#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(vector<int>& height) {
    int n = height.size(), total = 0;
    for (int i = 0; i < n; i++) {
        int leftMax = 0, rightMax = 0;
        for (int j = 0; j <= i; j++) leftMax = max(leftMax, height[j]);
        for (int j = i; j < n; j++) rightMax = max(rightMax, height[j]);
        total += min(leftMax, rightMax) - height[i];
    }
    return total;
}
int prefixSuffix(vector<int>& height) {
    int n = height.size();
    if (n == 0) return 0;
    vector<int> pre(n), suf(n);
    pre[0] = height[0];
    for (int i = 1; i < n; i++) pre[i] = max(pre[i - 1], height[i]);
    suf[n - 1] = height[n - 1];
    for (int i = n - 2; i >= 0; i--) suf[i] = max(suf[i + 1], height[i]);
    int total = 0;
    for (int i = 0; i < n; i++) total += min(pre[i], suf[i]) - height[i];
    return total;
}
int trap(vector<int>& height) {
    int l = 0, r = height.size() - 1;
    int lMax = 0, rMax = 0, total = 0;
    while (l < r) {
        if (height[l] <= height[r]) {      // left side is the limit
            if (height[l] >= lMax) lMax = height[l];
            else total += lMax - height[l];
            l++;
        } else {                           // right side is the limit
            if (height[r] >= rMax) rMax = height[r];
            else total += rMax - height[r];
            r--;
        }
    }
    return total;
}
int stackWay(vector<int>& height) {
    stack<int> st;                         // indices, heights decreasing
    int total = 0;
    for (int i = 0; i < height.size(); i++) {
        while (!st.empty() && height[i] > height[st.top()]) {
            int bottom = st.top(); st.pop();
            if (st.empty()) break;         // no left wall
            int left = st.top();
            int width = i - left - 1;
            int h = min(height[left], height[i]) - height[bottom];
            total += width * h;
        }
        st.push(i);
    }
    return total;
}
int main(){
    vector<pair<vector<int>,int>> T={{{0,1,0,2,1,0,1,3,2,1,2,1},6},{{4,2,0,3,2,5},9},{{2,1,2,4,1,2,5},6},{{},0},{{5},0}};
    for(auto&[a,e]:T){auto x=a; assert(brute(x)==e); assert(prefixSuffix(x)==e); assert(trap(x)==e); assert(stackWay(x)==e);}
    mt19937 rng(1); for(int it=0;it<2000;it++){int n=rng()%12; vector<int>a(n); for(auto&v:a)v=rng()%8; int b=brute(a); assert(prefixSuffix(a)==b&&trap(a)==b&&stackWay(a)==b);}
    puts("trap ok");
}

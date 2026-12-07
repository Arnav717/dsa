#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
void leftRotateByOne(vector<int>& arr) {
    int n = arr.size();
    if (n == 0) return;
    vector<int> temp(n);
    for (int i = 1; i < n; i++) temp[i - 1] = arr[i];   // everyone one seat left
    temp[n - 1] = arr[0];                               // first goes to the back
    arr = temp;
}
}
namespace optimal {
void leftRotateByOne(vector<int>& arr) {
    int n = arr.size();
    if (n == 0) return;
    int first = arr[0];              // save it before it gets overwritten
    for (int i = 1; i < n; i++)
        arr[i - 1] = arr[i];         // shift left
    arr[n - 1] = first;
}
}
namespace right {
void rightRotateByOne(vector<int>& arr) {
    int n = arr.size();
    if (n == 0) return;
    int last = arr[n - 1];           // save the last one
    for (int i = n - 1; i > 0; i--)  // go backwards so nothing is overwritten early
        arr[i] = arr[i - 1];
    arr[0] = last;
}
}
int main() {
    vector<pair<vector<int>, vector<int>>> T = {{{1, 2, 3, 4, 5}, {2, 3, 4, 5, 1}}, {{3}, {3}}, {{7, 8}, {8, 7}}, {{}, {}}};
    for (auto& [a, e] : T) { auto x = a; brute::leftRotateByOne(x); assert(x == e); x = a; optimal::leftRotateByOne(x); assert(x == e); }
    vector<int> r = {1, 2, 3, 4, 5}; right::rightRotateByOne(r); assert((r == vector<int>{5, 1, 2, 3, 4}));
    mt19937 rng(5);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 9; vector<int> a(n); for (auto& v : a) v = rng() % 10;
        auto x = a, y = a, z = a; brute::leftRotateByOne(x); optimal::leftRotateByOne(y); assert(x == y);
        if (n) rotate(z.begin(), z.begin() + 1, z.end());
        assert(y == z);
        right::rightRotateByOne(y); assert(y == a);
    }
    puts("left-rotate-array-by-one ok");
}

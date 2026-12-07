#include <bits/stdc++.h>
#include <cassert>
using namespace std;
namespace brute {
int getSecondLargest(vector<int>& arr) {
    sort(arr.begin(), arr.end());
    int n = arr.size();
    for (int i = n - 2; i >= 0; i--)      // walk left from the largest
        if (arr[i] != arr[n - 1])          // first value that is smaller
            return arr[i];
    return -1;                             // every value equals the largest
}
}
namespace better {
int getSecondLargest(vector<int>& arr) {
    int largest = arr[0];
    for (int i = 1; i < arr.size(); i++)   // pass 1: the largest
        if (arr[i] > largest) largest = arr[i];

    int second = -1;
    for (int i = 0; i < arr.size(); i++)   // pass 2: biggest value != largest
        if (arr[i] != largest && arr[i] > second) second = arr[i];
    return second;
}
}
namespace optimal {
int getSecondLargest(vector<int>& arr) {
    int largest = -1, second = -1;         // values are >= 1, so -1 means "none yet"
    for (int x : arr) {
        if (x > largest) {                 // new champion: old one drops to second
            second = largest;
            largest = x;
        } else if (x < largest && x > second) {
            second = x;                    // between second and largest
        }
    }
    return second;
}
}
int main() {
    vector<pair<vector<int>, int>> T = {{{12, 35, 1, 10, 34, 1}, 34}, {{10, 5, 10}, 5}, {{10, 10, 10}, -1}, {{7}, -1}, {{1, 5, 3, 4}, 4}, {{2, 1}, 1}};
    for (auto& [a, e] : T) { auto x = a; assert(brute::getSecondLargest(x) == e); x = a; assert(better::getSecondLargest(x) == e); x = a; assert(optimal::getSecondLargest(x) == e); }
    mt19937 rng(2);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 8 + 1; vector<int> a(n); for (auto& v : a) v = rng() % 6 + 1;
        auto x = a, y = a, z = a; int b = brute::getSecondLargest(x);
        assert(b == better::getSecondLargest(y)); assert(b == optimal::getSecondLargest(z));
    }
    puts("second-largest-element-in-an-array ok");
}

#include <bits/stdc++.h>
#include <cassert>
using namespace std;
// Every approach from the page, verbatim, one namespace each (a1 = first on the page).
namespace a1 {
int numRescueBoats(vector<int>& people, int limit) {
    sort(people.begin(), people.end());
    int n = people.size(), boats = 0;
    vector<bool> used(n, false);
    for (int r = n - 1; r >= 0; r--) {
        if (used[r]) continue;
        used[r] = true;                       // heaviest waiting person takes a boat
        for (int l = 0; l < r; l++) {
            if (!used[l]) {                   // lightest waiting person
                if (people[l] + people[r] <= limit) used[l] = true;
                break;
            }
        }
        boats++;
    }
    return boats;
}
}  // namespace a1
namespace a2 {
int numRescueBoats(vector<int>& people, int limit) {
    sort(people.begin(), people.end());
    int l = 0, r = people.size() - 1, boats = 0;
    while (l <= r) {
        if (people[l] + people[r] <= limit) l++;   // lightest rides along
        r--;                                       // heaviest always leaves
        boats++;
    }
    return boats;
}
}  // namespace a2
// exact minimum by trying every pairing (small n only)
int exact(vector<int> p, int limit) {
    if (p.empty()) return 0;
    int first = p.back(); p.pop_back();
    int best = 1 + exact(p, limit);                       // alone
    for (int i = 0; i < p.size(); i++)
        if (first + p[i] <= limit) {
            auto q = p; q.erase(q.begin() + i);
            best = min(best, 1 + exact(q, limit));
        }
    return best;
}
int main() {
    mt19937 rng(881);
    vector<tuple<vector<int>,int,int>> T = {{{1,2},3,1}, {{3,2,2,1},3,3}, {{3,5,3,4},5,4}, {{1,1,2,2},3,2}, {{1,1,1},3,2}, {{5},5,1}};
    for (auto& [a, lim, e] : T) {
        auto x = a; assert(a1::numRescueBoats(x, lim) == e);
        x = a; assert(a2::numRescueBoats(x, lim) == e);
        assert(exact(a, lim) == e);
    }
    for (int it = 0; it < 2000; it++) {
        int n = rng() % 7 + 1, lim = rng() % 10 + 1;
        vector<int> a(n);
        for (auto& v : a) v = rng() % lim + 1;
        int e = exact(a, lim);
        auto x = a; assert(a1::numRescueBoats(x, lim) == e);
        x = a; assert(a2::numRescueBoats(x, lim) == e);
    }
    puts("boats-to-save-people ok");
}

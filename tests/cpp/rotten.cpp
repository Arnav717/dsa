#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int orangesRotting(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    queue<pair<int,int>> q;
    int fresh = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 2) q.push({i, j});
            else if (grid[i][j] == 1) fresh++;
        }
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    int minutes = 0;
    while (!q.empty() && fresh > 0) {
        minutes++;
        int size = q.size();          // one BFS level = one minute
        while (size--) {
            auto [r, c] = q.front(); q.pop();
            for (int k = 0; k < 4; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
                if (grid[nr][nc] != 1) continue;
                grid[nr][nc] = 2;     // rot it now so nobody adds it twice
                fresh--;
                q.push({nr, nc});
            }
        }
    }
    return fresh == 0 ? minutes : -1;
}
// brute: simulate minute by minute on copies
int brute(vector<vector<int>> grid) {
    int n = grid.size(), m = grid[0].size(), minutes = 0;
    while (true) {
        vector<vector<int>> next = grid;
        bool changed = false;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                if (grid[i][j] != 2) continue;
                int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
                for (int k = 0; k < 4; k++) {
                    int r = i + dr[k], c = j + dc[k];
                    if (r >= 0 && r < n && c >= 0 && c < m && grid[r][c] == 1) {
                        next[r][c] = 2;
                        changed = true;
                    }
                }
            }
        if (!changed) break;
        grid = next;
        minutes++;
    }
    for (auto& row : grid)
        for (int v : row)
            if (v == 1) return -1;
    return minutes;
}
int main(){
    vector<pair<vector<vector<int>>,int>> T={{{{2,1,1},{1,1,0},{0,1,1}},4},{{{2,1,1},{0,1,1},{1,0,1}},-1},{{{0,2}},0},{{{0}},0},{{{1}},-1}};
    for(auto&[g,e]:T){auto x=g; assert(orangesRotting(x)==e); assert(brute(g)==e);}
    mt19937 rng(2); for(int it=0;it<3000;it++){int n=1+rng()%5,m=1+rng()%5; vector<vector<int>>g(n,vector<int>(m)); for(auto&r:g)for(auto&v:r)v=rng()%3; auto x=g; assert(orangesRotting(x)==brute(g));}
    puts("rotten ok");
}

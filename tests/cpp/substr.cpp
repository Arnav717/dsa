#include <bits/stdc++.h>
#include <cassert>
using namespace std;
int brute(string s) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++) {
        vector<bool> seen(256, false);
        for (int j = i; j < n; j++) {
            if (seen[(unsigned char)s[j]]) break;   // repeat: stop extending
            seen[(unsigned char)s[j]] = true;
            best = max(best, j - i + 1);
        }
    }
    return best;
}
int setWindow(string s) {
    unordered_set<char> inWin;
    int l = 0, best = 0;
    for (int r = 0; r < s.size(); r++) {
        while (inWin.count(s[r])) {   // shrink until s[r] is gone
            inWin.erase(s[l]);
            l++;
        }
        inWin.insert(s[r]);
        best = max(best, r - l + 1);
    }
    return best;
}
int lengthOfLongestSubstring(string s) {
    vector<int> last(256, -1);   // last index of each char
    int l = 0, best = 0;
    for (int r = 0; r < s.size(); r++) {
        if (last[s[r]] >= l)        // repeat inside the window
            l = last[s[r]] + 1;     // jump past it
        last[s[r]] = r;
        best = max(best, r - l + 1);
    }
    return best;
}
// the version from my notes, to show the bug
int buggy(string s){ int l=0,r=0,maxlen=0; int hash[256]={-1}; int n=s.size(); while(r<n){ if(hash[s[r]]!=-1){ if(hash[s[r]]>=l){ l=hash[s[r]]+1;} } int len=r-l+1; maxlen=max(len,maxlen); hash[s[r]]=r; r++;} return maxlen; }
int main(){
    vector<pair<string,int>> T={{"abcabcbb",3},{"bbbbb",1},{"pwwkew",3},{"",0},{" ",1},{"cadbzabcd",5},{"abba",2},{"ab",2}};
    for(auto&[s,e]:T){assert(brute(s)==e); assert(setWindow(s)==e); assert(lengthOfLongestSubstring(s)==e);}
    mt19937 rng(3); for(int it=0;it<3000;it++){int n=rng()%12; string s; for(int i=0;i<n;i++) s+='a'+rng()%4; int b=brute(s); assert(setWindow(s)==b&&lengthOfLongestSubstring(s)==b);}
    printf("substr ok; buggy(\"ab\") = %d (expected 2)\n", buggy("ab"));
}

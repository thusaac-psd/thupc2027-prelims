#include <bits/stdc++.h>
using namespace std;

int n;
bool ca[30], cb[30];
vector <int> ans;

int main() {
    cin >> n;
    bool flag = 1;
    for(int i = 1; i <= n; i++) {
        memset(ca, 0, sizeof ca);
        memset(cb, 0, sizeof cb);
        flag = 1;
        string a, b;
        cin >> a >> b;
        for(auto x : a) ca[(int)(x - 'a' + 1)] ^= 1;
        for(auto x : b) cb[(int)(x - 'a' + 1)] ^= 1;
        for(int i = 1; i <= 26 ;i++){
            if(ca[i] != cb[i]) flag = 0;
        }
        ans.push_back((int)flag);
    }
    for(auto x : ans) cout << x;
}
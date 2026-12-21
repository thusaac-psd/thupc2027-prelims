#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
int n, edp[N], stg[N];
vector<int> G[N];
int main() {
    cin >> n;
    vector<pair<int, int> > seg; 
    if (n % 2 == 0) {
        for (int i = 1; i <= n / 2; i++) 
            seg.push_back({i, n / 2 + i - 1});
    } else {
        for (int i = 1; i <= n / 2 + 1; i++) {
            seg.push_back({i, n / 2 + i});

        }
    }
    cout << seg.size() << endl;
    for (auto [l, r] : seg) {
        cout << l << " " << r << endl;
        stg[l] = l;
        edp[r] = l;
    }
    string S; cin >> S;
    int ERR = 0;
    for (int i = 0; i < S.size(); i++) {
        ERR += S[i] - '0';
    }
    vector<int> cur(S.size(), 0);
    for (int i = 1; i <= n; i++) {
        if (stg[i]) {
            cur[stg[i] - 1] ^= 1;
            if (cur[stg[i] - 1] == S[stg[i] - 1] - '0') ERR--;
            else ERR++;
        } 
        if (ERR == 0) {
            cout << i << endl;
            return 0;
        }
        if (edp[i]) {
            cur[edp[i] - 1] ^= 1;
            if (cur[edp[i] - 1] == S[edp[i] - 1] - '0') ERR--;
            else ERR++;
        }
    }  
    return 0;
}
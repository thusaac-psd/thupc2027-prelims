#include <bits/stdc++.h>
using namespace std;

int n;
bool ca[30], cb[30];

int main() {
    cin >> n;
    bool flag = 1;
    for(int i = 1; i <= n; i++) {
        memset(ca, 0, sizeof ca);
        memset(cb, 0, sizeof cb);
        string a, b;
        cin >> a >> b;
        for(auto x : a) ca[(int)(x - 'a' + 1)] ^= 1;
        for(auto x : b) cb[(int)(x - 'a' + 1)] ^= 1;
        for(int i = 0; i < 26 ;i++){
            if(ca[i] != cb[i]) flag = 0;
        }
        cout << flag;
    }
}
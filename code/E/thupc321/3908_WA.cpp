#include<bits/stdc++.h>
using namespace std;
using ll=long long;
int n;

signed main(){
    cin.tie(0)->sync_with_stdio(0);
    cin >> n;
    cout << n << '\n';
    for(int i = 1;i<=n;i++){
        cout << i << ' ' << i << '\n';
    }
    cout << flush;
    string s;
    cin >> s;
    for(int i = 0;i<n;i++){
        if(s[i]=='1'){
            cout << i+1 << endl;
            break;
        }
    }
    return 0;
}
#include <bits/stdc++.h>
using namespace std;

const int N=1e5+5;
int n;

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n;
    cout<<(n+1)/2<<endl;
    cout<<1<<' '<<n/2<<endl;
    for(int i=2;i<=(n+1)/2;++i) {
        cout<<i<<' '<<n-i+1<<endl;
    }
    string s;
    cin>>s;
    int x=0;
    for(int i=1;i<(n+1)/2;++i) {
        if(s[i]=='0') {
            x=i;
            break;
        }
    }
    if(x==0) x=(n+1)/2;
    if(s[0]=='1') cout<<x<<endl;
    else cout<<n-x+1<<endl;
} 
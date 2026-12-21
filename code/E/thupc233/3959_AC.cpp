#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int MAXN=1e5+5;
int n,a[MAXN],b[MAXN];
string S;
signed main() {
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>n;
    cout<<(n+1)/2<<endl;
    for(int i=1;i<=(n+1)/2;++i) {
        cout<<i<<' '<<i+(n-1)/2<<endl;
    }
    cin>>S;S=" "+S;
    int cnt=0;
    for(int i=1;i<=(n+1)/2;++i) {
        if(S[i]=='0') {
            ++a[i],--a[i+(n+1)/2];
        }
        else {
            ++cnt;
            ++b[i],--b[i+(n+1)/2];
        }
    }
    for(int i=1;i<=n;++i) {
        a[i]+=a[i-1],b[i]+=b[i-1];
        if(a[i]==0&&b[i]==cnt) {
            cout<<i<<endl;
            return 0;
        }
    }
    return 0;
}
/*
g++ 2.cpp -O2 -std=c++14 -o 2&&2 < in.txt > out.txt
*/

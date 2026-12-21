#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000000
string a,b;int la,lb,f[N],ff[N];
void solve(){
    cin>>a;la=a.length();
    cin>>b;lb=b.length();
    a='!'+a;
    b='!'+b;
    for(int i=0;i<=26;++i)f[i]=ff[i]=0;
    for(int i=1;i<=la;++i)
        if(i&1)f[a[i]-'a']++;
        else f[a[i]-'a']++;
    for(int i=1;i<=lb;++i)
        if(i&1)f[b[i]-'a']--;
        else f[b[i]-'a']--;
    for(int i=0;i<=26;++i) 
        if(abs(f[i])&1){
            cout<<0;
            return;
        }
        else if(abs(ff[i])&1){
            cout<<0;
            return;
        }
    cout<<1;
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    int T=1;
    cin>>T;
    while(T--)solve();
    return 0;
}
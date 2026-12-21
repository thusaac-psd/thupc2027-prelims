#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int ll
signed main(){
    ll n; cin>>n;
    ll len=n/2;
    cout<<(n+1)/2<<endl;
    for(int i=1;i<=(n+1)/2;i++) cout<<i<<" "<<i+len-1<<endl;
    string s; cin>>s;
    vector<ll> a(n+1,0);
    for(int i=0;i<(n+1)/2;i++) if(s[i]=='1'){
        a[i+1]++,a[i+1+len]--;
    } else a[i+1]-=1145141,a[i+1+len]+=1145141;
    for(int i=1;i<=n;i++) a[i]+=a[i-1];
    ll maxn=0,maxp=n;
    for(int i=1;i<=n;i++) if(a[i]>maxn){
        maxn=a[i],maxp=i;
    }
    cout<<maxp<<endl;
}
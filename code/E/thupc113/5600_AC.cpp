#include<bits/stdc++.h>
#define int long long
using namespace std;
int n;
char p[1000005];
void solve(){
    cin>>n;
    vector<pair<int,int> > v;
    int m=(n+1)/2;
    cout<<m<<"\n";
    int l=2,r=n-m+1;
    while (r<=n){
        cout<<l<<" "<<r<<"\n";
        l++,r++;
    }
    cout.flush();
    int cnt=0;
    for (int i=1;i<=m;i++){
        cin>>p[i];
        if (p[i]=='1')++cnt;
    }
    if (cnt==0){
        cout<<"1\n";
    }
    else{
        int p1=1+cnt,p2=n+1-cnt;
        if (p[1]=='1')cout<<p1<<"\n";
        else cout<<p2<<"\n";
    }
    cout.flush();
}
signed main(){
    long long t=1;
    //cin>>t;
    while (t--)solve();
    return 0;
}
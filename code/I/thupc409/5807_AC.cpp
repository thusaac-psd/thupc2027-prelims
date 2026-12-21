#include <bits/stdc++.h>
using namespace std;
#define int long long
int T,x[4],y[4],u[4],v[4];
pair<int,int> a[4],b[4];
__int128 mul(pair<int,int> a,pair<int,int> b){
    return (__int128)a.first*b.second-(__int128)a.second*b.first;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--){
        for(int i=1;i<=3;i++){
            cin>>x[i]>>y[i];
        }
        for(int i=1;i<=3;i++){
            cin>>u[i]>>v[i];
        }
        for(int i=1;i<=3;i++){
            a[i]={x[i%3+1]-x[i],y[i%3+1]-y[i]};
            b[i]={u[i%3+1]-u[i],v[i%3+1]-v[i]};
        }
        sort(a+1,a+4);
        sort(b+1,b+4);
        if(a[1]!=b[1]||a[2]!=b[2]||a[3]!=b[3]){
            cout<<"No\n";continue;
        }
        pair<int,int> op1={2*x[2]-x[1]-x[3],2*y[2]-y[1]-y[3]};
        pair<int,int> op2={2*x[3]-x[1]-x[2],2*y[3]-y[1]-y[2]};
        pair<int,int> op3={u[1]-x[1],v[1]-y[1]};
        __int128 d=mul(op1,op2);
        __int128 ans1=mul(op3,op2);
        __int128 ans2=mul(op1,op3);
        if(ans1%d==0&&ans2%d==0)cout<<"Yes\n";
        else cout<<"No\n";
    }
    
    return 0;
}
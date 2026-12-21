#include <bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int INF=1e18;
const int MOD=1e9+7;
const int MAXN=5e5+10;
int c(pair<int,int> a,pair<int,int> b){
    return a.first*b.second-a.second*b.first;
}
void init(){}
void solve(){
    array<pair<int,int>,3> p,q;
    for(int i=0;i<3;i++) cin>>p[i].first>>p[i].second;
    for(int i=0;i<3;i++) cin>>q[i].first>>q[i].second;
    pair<int,int> aaa={p[1].first-p[0].first,p[1].second-p[0].second};
    pair<int,int> bbb={p[2].first-p[0].first,p[2].second-p[0].second};
    int x[3],y[3];
    for(int i=0;i<3;i++){
        pair<int,int> ccc={q[i].first-p[0].first,q[i].second-p[0].second};
        int ddd=c(aaa,bbb);
        int nx=c(ccc,bbb);
        int ny=c(aaa,ccc);
        if(nx%ddd!=0||ny%ddd!=0){
            cout<<"No\n";
            return;
        }
        x[i]=nx/ddd;
        y[i]=ny/ddd;
        if(((x[i]-y[i])%3+3)%3!=i){
            cout<<"No\n";
            return;
        }
    }
    int mnx=min({x[0],x[1],x[2]});
    int mny=min({y[0],y[1],y[2]});
    bool f1=0,f2=0;
    for(int i=0;i<3;i++){
        int dx=x[i]-mnx;
        int dy=y[i]-mny;
        if(dx>1||dy>1){
            cout<<"No\n";
            return;
        }
        if(dx==0&&dy==0)f1=1;
        if(dx==1&&dy==1)f2=1;
    }
    if(f1||f2){
        cout<<"Yes\n";
    }else{
        cout<<"No\n";
    }
}
signed main(){
	ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
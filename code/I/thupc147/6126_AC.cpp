// clang-format off
#include<bits/stdc++.h>
#define int __int128
#define all(x) x.begin(),x.end()
#define pb push_back
#define mkp make_pair
#define dbg cerr<<"LINE "<<__LINE__<<":"
using namespace std;
//typedef long long ll; const ll linf=1e18;
constexpr int N=1000009,inf=1e9,mod=998244353;
void solve(){
    int xa,ya,xb,yb,xc,yc;
    signed xxa,yya,xxb,yyb,xxc,yyc;
    cin>>xxa>>yya>>xxb>>yyb>>xxc>>yyc;
    xa=xxa; ya=yya; xb=xxb; yb=yyb; xc=xxc; yc=yyc;
    // cin>>xa>>ya>>xb>>yb>>xc>>yc;
    int xu=xb-xa,xv=xc-xb;
    int yu=yb-ya,yv=yc-yb;
    vector<int> x(3),y(3);
    for(int i=0;i<3;i++){
        signed _x,_y;
        cin>>_x>>_y;
        x[i]=_x;y[i]=_y;
    }
        // cin>>x[i]>>y[i];
    vector<pair<int,int> > se;
    se.pb({x[1]-x[0],y[1]-y[0]});
    se.pb({x[2]-x[1],y[2]-y[1]});
    se.pb({x[0]-x[2],y[0]-y[2]});
    pair<int,int> now={x[0]-xa,y[0]-ya};
    if((now.first*yu-now.second*xu)%(xv*yu-yv*xu)!=0){
        cout<<"No\n";
        return;
    }
    int b=(now.first*yu-now.second*xu)/(xv*yu-yv*xu);
    now.first-=b*xv; now.second-=b*yv;
    int c;
    if(xu) c=now.first/xu;
    else c=now.second/yu;
    if((xu&&now.first%xu!=0)||(yu&&now.second%yu!=0)){
        cout<<"No\n";
        return;
    }
    if((b+c)%3!=0){
        cout<<"No\n";
        return;
    }
    vector<pair<int,int> > fi; fi.pb({xu,yu}); fi.pb({xv,yv}); fi.pb({-xu-xv,-yu-yv});
    sort(all(fi)); sort(all(se));
    for(int i=0;i<3;i++){
        if(fi[i]!=se[i]){
            cout<<"No\n";
            return;
        }
    }
    cout<<"Yes\n";
}
signed main(){
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    signed _; cin>>_; while(_--)
    solve();
    return 0;
}
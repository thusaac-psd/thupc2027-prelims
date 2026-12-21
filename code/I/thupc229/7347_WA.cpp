#include<bits/stdc++.h>
#define int long long
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x);
pii p[3],q[3];
pii operator +(pii x1,pii x2){
    return {x1.fi+x2.fi,x1.sc+x2.sc};
}
pii operator -(pii x1,pii x2){
    return {x1.fi-x2.fi,x1.sc-x2.sc};
}
int exgcd(int &x,int &y,int a,int b){//ax+by=gcd(a,b)
    if(!b) return x=1,y=0,a;
    int d=exgcd(x,y,b,a%b),t=x;
    x=y,y=t-(a/b)*y;
    return d;
}
void solve(){
    for(int i=0;i<3;i++) cin>>p[i].fi>>p[i].sc;
    for(int i=0;i<3;i++) cin>>q[i].fi>>q[i].sc;
    pii d1=p[1]-p[0],d2=p[2]-p[0],dx1=q[1]-q[0],dx2=q[2]-q[0],d=q[0]-p[0];
    bool flg=0;
    flg|=(d1==dx1&&d2==dx2);
    flg|=((pii){0,0}-d2==dx1&&(pii){0,0}-d1==dx2);
    flg|=(d2-d1==dx1&&d2==dx2);
    flg|=(d1==dx1&&d1-d2==dx2);
    flg|=((pii){0,0}-d2==dx1&&d1-d2==dx2);
    flg|=(d2-d1==dx1&&(pii){0,0}-d1==dx2);
    if(!flg) return cout<<"No"<<endl,void();
    pii val=d1+d2,tmp=d1+d1-d2;
    int x,y;
    int g=exgcd(x,y,val.fi,tmp.fi),k=d.fi/g;
    // cerr<<x*val.fi<<" "<<y*val.sc<<" "<<d.fi<<" "<<g<<endl;
    if(d.fi%g) return cout<<"No"<<endl,void();
    x*=k,y*=k;
    // cerr<<(d.sc-val.sc*x-tmp.sc*y)<<"%"<<(val.sc*tmp.fi-val.fi*tmp.sc)/g<<" "<<g<<" "<<(d.sc-val.sc*x-tmp.sc*y)%((val.sc*tmp.fi-val.fi*tmp.sc)/g)<<endl;
    if((d.sc-val.sc*x-tmp.sc*y)%((val.sc*tmp.fi-val.fi*tmp.sc)/g)) return cout<<"No"<<endl,void();
    cout<<"Yes"<<endl;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=1;
    cin>>t;
    while(t--) solve();
    return 0;
}
/*
Samples
input:

output:

THINGS TODO:
检查freopen，尤其是后缀名
检查空间
检查调试语句是否全部注释
*/
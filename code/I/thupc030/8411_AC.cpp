#include<bits/stdc++.h>
#include <cassert>
#define int long long
#define ld long double
#define ULL unsigned long long
#define rep(i,n) for(int i=1;i<=(n);++i)
#define re0d(i,n,d) for(int i=0;i<=(n);i+=d)
#define reb(i,n) for(int i=0;i<(n);++i)
#define re0(i,n) for(int i=0;i<=(n);++i)
#define re2(i,n) for(int i=2;i<=(n);++i)
#define lop(i,n) for(int i=(n);i;--i)
#define lob(i,n) for(int i=(n);~i;--i)
#define hh(i,a,b) for(int i=(a);i<=(b);++i)
#define hp(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define eb emplace_back
#define mem(a,b) memset(a,b,sizeof a)
#define cpy(a,b) memcpy(a,b,sizeof a)
#define ppct __builtin_popcount
#define pii pair<int,int>
#define X first
#define Y second
#define FILEIN(s) freopen(s".in","r",stdin)
#define FILEOUT(s) freopen(s".out","w",stdout)
#define FILE(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
#define ls rt<<1
#define rs rt<<1|1
#define lson l,m,ls
#define rson m+1,r,rs
#define prq priority_queue
#define mkp make_pair
#define pair32 pair<int32_t,int32_t>
#define lb lower_bound
#define ALL_(vc) vc.begin(),vc.end()
#define cmin(a, b) ((a) > (b) ? (a) = (b) : 0)
#define cmax(a, b) ((a) < (b) ? (a) = (b) : 0)
#define Add(x,y) (((x)+=(y))>=mod&&((x)-=mod))
#define Del(x,y) (((x)-=(y))<0&&((x)+=mod))
using namespace std;
int INDEX__;
const int mod=998244353;
#ifndef int
using LL = long long;
const LL INF_LL=1e18;
const int INF=1e9;
#else
const int INF_LL=1e18;
const int INF=1e9;
#endif
double Time(){return 1.*clock()/CLOCKS_PER_SEC;}
int p2w(int a){return a*a;}
int qp(ULL a,int b=mod-2){ULL s=1;a%=mod;for(;b;b>>=1,(a*=a)%=mod)if(b&1)(s*=a)%=mod;return s;}
const int N=3e6+7;

int exgcd(int a,int b,int&x,int&y){
	if(b==0){
		x=1;y=0;
		return a;
	}
	int d=exgcd(b,a%b,x,y);
	int t=x;x=y;y=t-a/b*y;
	return d;
}
struct lol{
	int a,b,c,d;
	// a+kc,b+kd
	lol(){}
	lol(int a,int b,int c,int d):a(a),b(b),c(c),d(d){}
};
bool flag;
lol jie(int x,int y,int c){
	int a,b;
	int d=exgcd(x,y,a,b);
	if(c%abs(d))return flag=0,lol();
	a*=(c/d);b*=(c/d);
	// cerr<<a<<" "<<x<<" "<<b<<" "<<y<<" "<<c<<"\n";
	// assert(a*x+b*y==c);
	return lol(a,b,y/d,-(x/d));
}
using i128=__int128;
pii fr(i128 a0,i128 b0,i128 c0,i128 a1,i128 b1,i128 c1){
    // a0*x+b0*y=c0
    // a1*x+b1*y=c1
    i128 d=a0*b1-a1*b0;
    i128 x=c0*b1-c1*b0;
    i128 y=a0*c1-a1*c0;
    if(x%d||y%d){
        flag=0;
        return mkp(0,0);
    }
    return mkp((x/d),(y/d));
}
// pii fr(i128 a0,i128 b0,i128 c0,i128 a1,i128 b1,i128 c1){
// 	int x=a0,y=a1;
// 	c0*=a1;a0*=a1;b0*=a1;
// 	c1*=x;a1*=x;b1*=x;
// 	// c0-c1=(b0-b1)*?
// 	int ra=c0-c1,rb=b0-b1;
// 	if(ra%abs(rb)){
// 		flag=0;
// 		return mkp(0,0);
// 	}
// 	pii tmp;tmp.Y=ra/rb;
// 	c0/=y;a0/=y;b0/=y;
// 	int wx=(c0-tmp.Y*b0);
// 	if(wx%abs(a0)){
// 		flag=0;
// 		return mkp(0,0);
// 	}
// 	tmp.X=wx/a0;
// 	return tmp;
// }
int solve(){
    int _,__;
    cin>>_>>__;
    int xB,yB,xC,yC;
    cin>>xB>>yB>>xC>>yC;
    xB-=_;xC-=_;yB-=__;yC-=__;
    int Cx,Cy,xxB,yyB,xxC,yyC;
    cin>>Cx>>Cy>>xxB>>yyB>>xxC>>yyC;
    xxB-=Cx;xxC-=Cx;yyB-=Cy;yyC-=Cy;
    Cx-=_;Cy-=__;
    flag=1;
    auto [a,b]=fr(xB,xC,Cx,yB,yC,Cy);
    if(!flag||(a-b)%3){
        cout<<"No\n";
        return 0;
    }
    pii p[4],q[4];
    p[1]=mkp(xB,yB);
    p[2]=mkp(xC-xB,yC-yB);
    p[3]=mkp(-xC,-yC);
    q[1]=mkp(xxB,yyB);
    q[2]=mkp(xxC-xxB,yyC-yyB);
    q[3]=mkp(-xxC,-yyC);
    sort(p+1,p+4);
    sort(q+1,q+4);
    rep(i,3)if(p[i]!=q[i]){
        cout<<"No\n";
        return 0;
    }
    cout<<"Yes\n";
    return 0;
}
main(){
	// FILE("txt");
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	int T = 1;
	cin >> T;
	while(T--)++INDEX__,solve();
	// cerr << Time() << '\n';
	return 0;
}
/*
Things to check
Have you #define int long long
Is your MB enough
Is it multiple/single testcase?
Think Twice,Code Once
int64_t!=long long
*/
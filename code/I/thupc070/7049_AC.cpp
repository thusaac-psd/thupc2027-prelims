#include<bits/stdc++.h>
using namespace std;
namespace IO{
	template<typename T> inline void write(T x){
		if(x<0) putchar('-'),x=-x;
		if(x==0){
			putchar('0'); return ;
		}
		if(x>9) write(x/10);
		putchar(x%10+'0');
		return ;
	}
	template<typename T> inline void read(T &x){
		x=0; int w=1; char ch=getchar();
		while(!isdigit(ch)){
			if(ch=='-') w=-1; ch=getchar();
		}
		while(isdigit(ch))
			x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
		x*=w; return ;
	}
}
using namespace IO;
#define writesp(x) write(x),putchar(' ')
#define writeln(x) write(x),putchar('\n')
#define N 100010
#define inf 0x3f3f3f3f
#define pb emplace_back
#define int long long
#define pii pair<int,int>
#define fi first
#define sc second
#define mp make_pair
#define il inline
int T; pii p1,p2,p3,q1,q2,q3,u,v;

il pii f(pii x,pii y){return mp(x.fi-y.fi,x.sc-y.sc);}

il bool chk(){
    if(f(p1,q1)!=f(p2,q2)||f(p2,q2)!=f(p3,q3)) return 0;
    int n=abs(u.fi*v.sc-u.sc*v.fi); pii ff=f(p1,q1); 
    int m1=abs(ff.fi*u.sc-ff.sc*u.fi),m2=abs(ff.fi*v.sc-ff.sc*v.fi);
    return (n&&m1%n==0&&m2%n==0);
}

il bool dfs(int st){
    if(chk()) return 1; if(st==5) return 0;

    p1.fi=p2.fi+p3.fi-p1.fi,p1.sc=p2.sc+p3.sc-p1.sc;
    if(dfs(st+1)) return 1;
    p1.fi=p2.fi+p3.fi-p1.fi,p1.sc=p2.sc+p3.sc-p1.sc;

    p2.fi=p1.fi+p3.fi-p2.fi,p2.sc=p1.sc+p3.sc-p2.sc;
    if(dfs(st+1)) return 1;
    p2.fi=p1.fi+p3.fi-p2.fi,p2.sc=p1.sc+p3.sc-p2.sc;

    p3.fi=p1.fi+p2.fi-p3.fi,p3.sc=p1.sc+p2.sc-p3.sc;
    if(dfs(st+1)) return 1;
    p3.fi=p1.fi+p2.fi-p3.fi,p3.sc=p1.sc+p2.sc-p3.sc;

    return 0;
}

il void solve(){
    read(p1.fi),read(p1.sc),read(p2.fi),read(p2.sc),read(p3.fi),read(p3.sc);
    read(q1.fi),read(q1.sc),read(q2.fi),read(q2.sc),read(q3.fi),read(q3.sc);
    u.fi=p1.fi-p2.fi,u.sc=p1.sc-p2.sc;
    v.fi=p3.fi-p2.fi,v.sc=p3.sc-p2.sc;
    u.fi*=3,u.sc*=3,v.fi*=3,v.sc*=3;
    if(dfs(0)) puts("Yes"); else puts("No");
    return ;
}

signed main(){
    // freopen("a.in","r",stdin);
    // freopen("a.out","w",stdout);
    read(T); while(T--) solve();
    return 0;
}
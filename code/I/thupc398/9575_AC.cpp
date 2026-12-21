#include<bits/stdc++.h>
using namespace std;
namespace MySpace{
    #define lowbit(x) (x&(-x))
    #define sqrt sqrtl
    #define whileu(p) while (p--)
    #define forl(a,b,c) for (auto a=b;a<=c;a=a+1)
    inline void read() {}
    template <typename T, typename... R>
    inline void read(T &x,R &... oth){
        x=0;T f=1;
        char c=getchar();
        while(c<'0' || c>'9') {
            if(c=='-') f=-1;
            c=getchar();
        }
        while(c>='0' && c<='9') x=(x<<1)+(x<<3)+(c&15),c=getchar();
        x*=f;
        read(oth...);
        return;
    }
    template<typename T>
    T qpow(T a,T n,T p){
        T res=1;a%=p;
        while (n){
            if (n&1) res=1ll*res*a%p;
            a=1ll*a*a%p;
            n>>=1;
        }
        return res;
    }
    template<typename T>
    T gcd(T a,T b){return (b>0?gcd(b,a%b):a);}
    template<typename T>
    T exgcd(T a,T b,T& x,T& y){
        if (b<=0ll){
            x=1ll,y=0ll;
            return a;
        }
        T d=exgcd(b,a%b,y,x);
        y-=(a/b)*x;
        return d;
    }
}
using namespace MySpace;
#define int __int128
using pii=pair<int,int>;
using state=array<pii,3>;
set<state> vis;
void init(){
	state st={{{0,0},{1,0},{0,1}}};
	queue<state> q;
	vis.insert(st);
	q.push(st);
	while (!q.empty()){
		state u=q.front();q.pop();
		for (int i=0;i<3;i++){
			int j=(i+1)%3,k=(i+2)%3;
			pii np={u[j].first+u[k].first-u[i].first,u[j].second+u[k].second-u[i].second};
			if (np.first>=-6 && np.first<=6 && np.second>=-6 && np.second<=6){
				state v=u;
				v[i]=np;
				if (!vis.count(v)){
					vis.insert(v);
					q.push(v);
				}
			}
		}
	}
	return;
}
int x[4],y[4],u[4],v[4];
int T;
signed main(){
	init();
	read(T);
	while(T--){
        for (int i=1;i<=3;i++) read(x[i],y[i]);
        for (int i=1;i<=3;i++) read(u[i],v[i]);
        int ax=x[2]-x[1],ay=y[2]-y[1];
        int bx=x[3]-x[1],by=y[3]-y[1];
        int det=ax*by-ay*bx;
        int tx[3],ty[3];
        bool ok=1;
        for (int i=1;i<=3;i++){
            int dx=u[i]-x[1],dy=v[i]-y[1];
            int nx=dx*by-dy*bx;
            int ny=ax*dy-ay*dx;
            if (nx%det!=0 || ny%det!=0){
                ok=0;
                break;
            }
            tx[i-1]=nx/det;
            ty[i-1]=ny/det;
        }
        if (!ok){
            printf("No\n");
            continue;
        }
        int px=(tx[0]%3+3)%3,py=(ty[0]%3+3)%3;
        int sx=tx[0]-px,sy=ty[0]-py;
        state tar;
        for (int i=0;i<3;i++){
            int rx=tx[i]-sx,ry=ty[i]-sy;
            if (rx<-6 || rx>6 || ry<-6 || ry>6){
                ok=0;
                break;
            }
            tar[i]={rx,ry};
        }
        if (!ok){
            printf("No\n");
            continue;
        }
        if (vis.count(tar)) printf("Yes\n");
        else printf("No\n");
    }
	return 0;
}
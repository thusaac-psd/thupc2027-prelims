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
#define int long long
const int mod=998244353;
const int maxn=3e5+5;
int n,m,s,l;
int ex[maxn],ey[maxn],ew[maxn];
vector<pair<int,int>> g[maxn],rg[maxn];
bool vis1[maxn],vis2[maxn],isq[maxn];
int pre_u[maxn],pre_e[maxn],nxt_v[maxn],nxt_e[maxn];
signed main(){
	read(n,m);
	for (int i=1;i<=m;i++){
		read(ex[i],ey[i],ew[i]);
		g[ex[i]].push_back({ey[i],i});
		rg[ey[i]].push_back({ex[i],i});
	}
	read(s,l);
	queue<int> q;
	for (int i=1;i<=l;i++){
		int x;
		read(x);
		isq[x]=1;
		vis2[x]=1;
		q.push(x);
	}
	while (!q.empty()){
		int u=q.front();q.pop();
		for (auto i:rg[u]){
			int v=i.first,id=i.second;
			if (!vis2[v]){
				vis2[v]=1;
				nxt_v[v]=u;
				nxt_e[v]=id;
				q.push(v);
			}
		}
	}
	vis1[s]=1;
	q.push(s);
	while (!q.empty()){
		int u=q.front();q.pop();
		for (auto i:g[u]){
			int v=i.first,id=i.second;
			if (!vis1[v]){
				vis1[v]=1;
				pre_u[v]=u;
				pre_e[v]=id;
				q.push(v);
			}
		}
	}
	vector<int> act;
	for (int i=1;i<=m;i++)
		if (vis1[ex[i]] && vis2[ey[i]]) act.push_back(i);
	int K=act.size();
	if (K==0){
		printf("0\n");
		return 0;
	}
	mt19937_64 rng(20261213);
	int R=min(K,200ll);
	vector<vector<int>> vec(m+1,vector<int>(R,0));
	auto add_path=[&](int u,int e_id,int v,int col,int coef){
		int x=u;
		while (x!=s){
			int pe=pre_e[x];
			vec[pe][col]=(vec[pe][col]+coef)%mod;
			x=pre_u[x];
		}
		vec[e_id][col]=(vec[e_id][col]+coef)%mod;
		x=v;
		while (!isq[x]){
			int ne=nxt_e[x];
			vec[ne][col]=(vec[ne][col]+coef)%mod;
			x=nxt_v[x];
		}
	};
	int base_id=act[0];
	for (int col=0;col<R;col++){
		for (int id:act){
			int c=rng()%(mod-1)+1;
			add_path(ex[id],id,ey[id],col,c);
			add_path(ex[base_id],base_id,ey[base_id],col,mod-c);
		}
	}
	sort(act.begin(),act.end(),[&](int a,int b){return ew[a]<ew[b];});
	vector<vector<int>> bas(R);
	vector<int> has(R,0);
	int ans=0;
	for (int id:act){
		vector<int> v=vec[id];
		bool ins=0;
		for (int i=0;i<R;i++){
			if (!v[i]) continue;
			if (!has[i]){
				int inv=qpow(v[i],mod-2,mod);
				for (int j=i;j<R;j++) v[j]=v[j]*inv%mod;
				bas[i]=v;
				has[i]=1;
				ins=1;
				break;
			}
			int mul=v[i];
			for (int j=i;j<R;j++) v[j]=(v[j]-mul*bas[i][j]%mod+mod)%mod;
		}
		if (ins) ans+=ew[id];
	}
	printf("%lld\n",ans);
	return 0;
}
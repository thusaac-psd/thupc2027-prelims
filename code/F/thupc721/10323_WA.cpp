#include <cstdio>
#include <cassert>
#include <algorithm>
#include <utility>
#include <queue>
typedef long long ll;
namespace Force_F {
	const int N=100010,C=65;
	int n;
	struct info {
		ll x;
		int id;
	}a[N];
	int c[C][C];
	bool operator > (const info &u,const info &v){return u.x!=v.x?u.x<v.x:u.id<v.id;}
	bool operator < (const info &u,const info &v){return v>u;}
	std::pair<int,int> getid(ll val) {
		int c2=0,c3=0;
		while (val%2==0) val/=2,c2++;
		while (val%3==0) val/=3,c3++;
		assert(val==1);
		return std::make_pair(c2,c3);
	}
	struct Op {
		int type;
		int x,y,z;
	}ans[N];
	ll lenb,b[N];
	void solve() {
		scanf("%d",&n);
		for (int i=1;i<=n;i++) scanf("%lld",&a[i].x),a[i].id=i;
		ll sum=0;
		for (int i=1;i<=n;i++) sum+=a[i].x;
		int C2=0,C3=0;
		ll tsum=sum;
		while (tsum%2==0) tsum/=2,C2++;
		while (tsum%3==0) tsum/=3,C3++;
		{
			lenb=0;
			ll x2=1;
			for (int i=0;i<=C2;i++) {
				x2<<=1;
				ll x3=1;
				for (int j=0;j<=C3;j++) {
					x3*=3;
					b[++lenb]=x2*x3;
				}
			}
			std::sort(b+1,b+1+lenb);
		}
		sum/=tsum;
		for (int i=0;i<=C2;i++) for (int j=0;j<=C3;j++) c[i][j]=0;
		for (int i=1;i<=n;i++) {
			if (a[i].x%tsum){puts("No");return;}
			a[i].x/=tsum;
			ll t=a[i].x;
			int c2=0,c3=0;
			while (t%2==0) t/=2,c2++;
			while (t%3==0) t/=3,c3++;
			c[c2][c3]++;
			if (t!=1){puts("No");return;}
		}
		std::priority_queue<info>q;
		for (int i=1;i<=n;i++) q.push(a[i]);
		int cnt=0;
		while (!q.empty()) {
			info x=q.top();
			if (x.x==sum) {
				puts("Yes");
				break;
			}
//			printf("    %d\n",x.id);
			ll c2=getid(x.x).first,c3=getid(x.x).second;
			auto merge2=[&]() {
				c[c2][c3]-=2;
				info x=q.top();q.pop();
				info y=q.top();q.pop();
//				printf("    %d\n",y.id);
				assert(x.x==y.x);
				c[c2+1][c3]++;
				ans[++cnt]=(Op){2,x.id,y.id,0};
				q.push((info){x.x*2,x.id});
			};
			auto merge3=[&]() {
				c[c2][c3]-=3;
				info x=q.top();q.pop();
				info y=q.top();q.pop();
				info z=q.top();q.pop();
//				printf("    %d %d\n",y.id,z.id);
				assert(x.x==y.x && x.x==z.x);
				c[c2][c3+1]++;
				ans[++cnt]=(Op){3,x.id,y.id,z.id};
				q.push((info){x.x*3,x.id});
			};
//			printf("c2=%d c3=%d val=%d count(val)=%d count(2*val)=%d count(3*val)=%d\n",c2,c3,x.x,c[c2][c3],c[c2+1][c3],c[c2][c3+1]);
			if (c[c2][c3]==1) {
				puts("No");
				return;
			} else if (c[c2][c3]==2) {
				merge2();
			} else if (c[c2][c3]%3==0) {
				while (c[c2][c3]) merge3();
			} else if (c[c2][c3]%3==1) {
				merge2();merge2();
				while (c[c2][c3]) merge3();
			} else if (c[c2][c3]%3==2) {
				merge2();
				while (c[c2][c3]) merge3();
			}
//			printf("c2=%d c3=%d val=%d count(val)=%d count(2*val)=%d count(3*val)=%d\n",c2,c3,x.x,c[c2][c3],c[c2+1][c3],c[c2][c3+1]);
//			if (c[c2][c3]>=3 && 3*c[c2+1][c3]>2*c[c2][c3+1]) {
//				c[c2][c3]-=3;
//				info y=q.top();q.pop();
//				info z=q.top();q.pop();
//				printf("    %d %d\n",y.id,z.id);
//				assert(x.x==y.x && x.x==z.x);
//				c[c2][c3+1]++;
//				ans[++cnt]=(Op){3,x.id,y.id,z.id};
//				q.push((info){x.x*3,x.id});
//			} else if (c[c2][c3]>=2) {
//				c[c2][c3]-=2;
//				info y=q.top();q.pop();
//				printf("    %d\n",y.id);
//				assert(x.x==y.x);
//				c[c2+1][c3]++;
//				ans[++cnt]=(Op){2,x.id,y.id,0};
//				q.push((info){x.x*2,x.id});
//			} else {
//				puts("No");
//				return;
//			}
//			printf("c2=%d c3=%d val=%d count(val)=%d count(2*val)=%d count(3*val)=%d\n",c2,c3,x.x,c[c2][c3],c[c2+1][c3],c[c2][c3+1]);
//			puts("");
		}
		for (int i=1;i<=cnt;i++) {
			printf("%d %d %d",ans[i].type,ans[i].x,ans[i].y);
			if (ans[i].type==3) printf(" %d",ans[i].z);
			puts("");
		}
		return;
	}
}
//namespace Force_H {
//	const int N=100010,E=N<<1;
//	int n,a[N];
//	int e=1,to[E],next[E],head[N];
//	void add_edge(int u,int v){to[++e]=v,next[e]=head[u],head[u]=e;}
//	int fa[N],dep[N],size[N],d[N];
//	namespace DFS {
//		void dfs(int x) {
//			size[x]=1;
//			for (int i=head[x];i;i=next[i]) if (to[i]!=fa[x]) {
//				fa[to[i]]=x;
//				dep[to[i]]=dep[x]+1;
//				d[to[i]]=a[to[i]]-a[x];
//				dfs(to[i]);
//				size[x]+=size[to[i]];
//			}
//		}
//		void dfs() {
//			int root=1;
//			fa[root]=dep[root]=0;
//			dfs(root);
//		}
//	}
//	void solve() {
//		DFS::dfs();
//		scanf("%d",&n);
//		e=1;
//		for (int i=1;i<=n;i++) head[i]=0;
//		for (int i=1;i<=n;i++) scanf("%d",&a[i]);
//		for (int i=2;i<=n;i++) {
//			int u,v;
//			scanf("%d%d",&u,&v);
//			add_edge(u,v);
//			add_edge(v,u);
//		}
//		DFS::dfs();
//		
//	}
//}
int main() {
//	freopen("f.in","r",stdin);
	int T;
	scanf("%d",&T);
	while (T--) {
		Force_F::solve();
	}
	return 0;
}
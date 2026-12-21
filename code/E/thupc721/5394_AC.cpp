#include <cstdio>
#include <cstdlib>
#include <cassert>
const int N=100010;
int query(int l,int r){printf("%d %d\n",l,r);fflush(stdout);int ans;scanf("%d",&ans);return ans;}
int m;
int l[N],r[N];
namespace Force {
	const int N=20,C=(1<<20)+5;
	int n;
	int m,l[N],r[N];
	int c[C];
	bool f=false;
	void dfs(int now) {
		if (now==m+1) {
//			for (int j=1;j<=m;j++) printf("%d %d\n",l[j],r[j]);
			bool localf=true;
			for (int i=1;i<=n;i++) {
				int res=0;
				for (int j=1;j<=m;j++) res=res<<1|(l[j]<=i && i<=r[j]);
				if (c[res]++) localf=false;
			}
			for (int i=1;i<=n;i++) {
				int res=0;
				for (int j=1;j<=m;j++) res=res<<1|(l[j]<=i && i<=r[j]);
				c[res]--;
			}
//			printf("         %d\n",localf);
//			if (localf){printf("%d\n",m);system("pause");}
			f=f||localf;
			return;
		}
		for (int i=1;i<=n;i++) {
			for (int j=i;j<=n;j++) {
				l[now]=i,r[now]=j;
				dfs(now+1);
				l[now]=0,r[now]=0;
			}
		}
	}
	void solve(int _n) {
		n=_n;
		int l=1,r=(n+1)/2,ans=n+1;
		while (l<=r) {
			int mid=(l+r)>>1;
			m=mid,f=false;
			dfs(1);
			if (f) r=mid-1,ans=mid;
			else l=mid+1;
		}
		printf("%d\n",ans);
	}
}
char s[N];
int main() {
	int n;
	scanf("%d",&n);
	l[++m]=1,r[m]=n/2;
	for (int i=n/2,j=n/2+1;i>1 || j<n;i--,j++) {
		l[++m]=i;
		r[m]=j;
	}
	printf("%d\n",m);
	for (int j=1;j<=m;j++) printf("%d %d\n",l[j],r[j]);
	fflush(stdout);
	scanf("%s",s+1);
	if (m==1) {
		assert(n==2);
		printf("%d\n",s[1]=='1'?1:2);
	} else {
		int ans=m+1;
		for (int j=2;j<=m;j++) if (s[j]=='1'){ans=j;break;}
		if (s[1]=='1') {
			printf("%d\n",n/2-(ans-2));
		} else {
			printf("%d\n",n/2+1+(ans-2));
		}
	}
	return 0;
}
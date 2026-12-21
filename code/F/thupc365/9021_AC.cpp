#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+10,mod=998244353;
int t;
int n,m,p,q;
int a[N],b[N][2];//(p,q)
int fact[N+10],ni[N+10];
char s[N];
int c[N];
vector<int> e[N];
int cnt[110][110];//个数
int c1[110][110],c2[110][110];//往上合并的个数
vector<int> id[110][110];
int lo;
int op[N][4];

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--) {
		cin>>n;
		int sum=0,g=0;
		for(int i=1; i<=n; i++) {
			cin>>a[i];
			if(i==1) g=a[i];
			else g=__gcd(a[i],g);
			sum+=a[i];
		}
		a[n+1]=sum;
		g=__gcd(g,a[n+1]);
		bool pd=1;
		for(int i=1; i<=n+1; i++) {
			int tmp=a[i];
			a[i]/=g;
			b[i][0]=b[i][1]=0;
			while(a[i]%2==0) b[i][0]++,a[i]/=2;
			while(a[i]%3==0) b[i][1]++,a[i]/=3;
			if(a[i]>1) pd=0;
			a[i]=tmp;
		}
		if(!pd) {
			cout<<"No\n";
			continue;
		}
		m=n;
		for(int i=0; i<=b[n+1][0]; i++) {
			for(int j=0; j<=b[n+1][1]; j++) {
				cnt[i][j]=0;
				c1[i][j]=0;
				id[i][j].clear();
			}
		}
		for(int i=1; i<=n; i++) {
			cnt[b[i][0]][b[i][1]]++;
			id[b[i][0]][b[i][1]].push_back(i);
		}
		//step1 划分p,q

		lo=0;
		for(int i=0; i<b[n+1][0]; i++) {
			int bu=0;
			for(int j=b[n+1][1]; j>=0; j--) {
				c1[i][j]=min(cnt[i][j],bu);
				c2[i][j]=bu;
				bu-=c1[i][j];
				if((cnt[i][j]-c1[i][j])&1) {
					bu++;
				}
				bu=bu*3;
			}
			if(bu>0) {
				pd=0;
				break;
			}
			for(int j=0; j<=b[n+1][1]; j++) {
				int cnt=c2[i][j]/3;
				for(int k=1; k<=cnt; k++) {
					int len=id[i][j].size();
					int x=id[i][j][len-1],y=id[i][j][len-2],z=id[i][j][len-3];
					if(x>y) swap(x,y);
					if(y>z) swap(y,z);
					if(x>y) swap(x,y);
					id[i][j].resize(len-3);
					lo++;
					op[lo][0]=3,op[lo][1]=x,op[lo][2]=y,op[lo][3]=z;
					m++;
					id[i][j+1].push_back(x);
					a[x]=a[x]*3;
				}
			}
			//1 bu
			for(int j=0; j<=b[n+1][1]; j++) {
				int pr=0;
				for(int k:id[i][j]) {
					if(pr) {
						lo++;
						int x=k,y=pr;
						if(x>y) swap(x,y);
						op[lo][0]=2,op[lo][1]=x,op[lo][2]=y;
						pr=0;
						m++,id[i+1][j].push_back(x);
						a[x]=a[x]*2;
					}
					else pr=k;
				}
			}
			//2 make
			for(int j=0; j<=b[n+1][1]; j++) {
				cnt[i+1][j]+=(cnt[i][j]-c1[i][j]+1)/2;
			}
		}
		if(!pd) {
			cout<<"No\n";
			continue;
		}
		int i=b[n+1][0];
		for(int j=0; j<b[n+1][1]; j++) {
			int cnt=id[i][j].size()/3;
			if((id[i][j].size())%3) pd=0;
			for(int k=1; k<=cnt; k++) {
				lo++;
				int len=id[i][j].size();
				int x=id[i][j][len-1],y=id[i][j][len-2],z=id[i][j][len-3];
					if(x>y) swap(x,y);
					if(y>z) swap(y,z);
					if(x>y) swap(x,y);
				id[i][j].resize(len-3);
				op[lo][0]=3,op[lo][1]=x,op[lo][2]=y,op[lo][3]=z;
				m++;
				id[i][j+1].push_back(x);
				a[x]=a[x]*3;
			}
		}
		if(!pd) {
			cout<<"No\n";
			continue;
		}
		//1 bu
		cout<<"Yes\n";
		cout<<lo<<"\n";
		for(int i=1;i<=lo;i++)
		{
			cout<<op[i][0]<<" ";
			for(int j=1;j<=op[i][0];j++) cout<<op[i][j]<<" ";
			cout<<"\n";
		}
		//step2 贪心
	}
}
/*
(x,y) -> 2^x3^y
*/
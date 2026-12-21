#include<map>
#include<set>
#include<ctime>
#include<cmath>
#include<queue>
#include<bitset>
#include<cstdio>
#include<vector>
#include<random>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#define ll long long
using namespace std;
#define I ll
#define her1 20081214
#define IV void
#define cht 11
#define ld long double
#define Aestas16 392699
#define ull unsigned long long
#define cp(x,y)memcpy(x,y,sizeof y)
#define mem(x,val)memset(x,val,sizeof x)
#define D(i,j,n)for(register int i=j;i>=n;i--)
#define E(i,now)for(register int i=first[now];i;i=e[i].nxt)
#define F(i,j,n)for(register int i=j;i<=n;i++)
#define DL(i,j,n)for(register i64 i=j;i>=n;i--)
#define EL(i,now)for(register i64 i=first[now];i;i=e[i].nxt)
#define FL(i,j,n)for(register i64 i=j;i<=n;i++)
//#define D(i,j,n)for(int i=j;i>=n;i--)
//#define E(i,now)for(int i=first[now];i;i=e[i].nxt)
//#define F(i,j,n)for(int i=j;i<=n;i++)
//#define DL(i,j,n)for(register ll i=j;i>=n;i--)
//#define EL(i,now)for(register ll i=first[now];i;i=e[i].nxt)
//#define FL(i,j,n)for(register ll i=j;i<=n;i++)
ll read(){
	ll ans=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')ans=ans*10+c-'0',c=getchar();
	return ans*f;
}
#undef ll
#include "assert.h"
mt19937_64 rnd(her1);
#include "functional"
using i64 = long long;
const int maxn = 2e5+5;
i64 n,a[maxn];
vector<i64>vi[105][105];
vector<array<i64,3> >Ans;
IV mv2(i64 x,i64 y){
	i64 u=vi[x][y].back();vi[x][y].pop_back();
	i64 v=vi[x][y].back();vi[x][y].pop_back();
	Ans.push_back({u,v});
	vi[x+1][y].push_back(min(u,v));
}
IV mv3(i64 x,i64 y){
	i64 u=vi[x][y].back();vi[x][y].pop_back();
	i64 v=vi[x][y].back();vi[x][y].pop_back();
	i64 w=vi[x][y].back();vi[x][y].pop_back();
	Ans.push_back({u,v,w});
	vi[x][y+1].push_back(min({u,v,w}));
}
IV merge1(i64 x,i64 y,i64 z){
	Ans.push_back({x,y,z});
}
bool fg=0;
IV add(i64 p,i64 q){
	if(!q){
		fg=1;
		return;
	}
	while(vi[p][q-1].size()<6){
		add(p,q-1);
		if(fg)return;
	}
	mv3(p,q-1);
	mv3(p,q-1);
}
IV solve(){
	fg=0;
	n=read();i64 sum=0;Ans.clear();
	F(i,1,n)a[i]=read(),sum+=a[i];

	i64 A=0,B=0;
	while(sum%2==0)A++,sum/=2;
	while(sum%3==0)B++,sum/=3;
	F(i,0,A)F(j,0,B)vi[i][j].clear(),vi[i][j].shrink_to_fit();
	F(i,1,n){
		if(a[i]%sum){
			puts("No");
			return;
		}
		i64 t=a[i]/sum,p=0,q=0;
		while(t%2==0)p++,t/=2;
		while(t%3==0)q++,t/=3;
		vi[p][q].push_back(i);
		if(t!=1){
			puts("No");
			return;
		}
	}
	auto print=[&](){
		F(i,0,A){
			F(j,0,B)cout<<vi[i][j].size()<<' ';
			puts("");
		}
		puts("?");
	};
	// print();
	// exit(0);
	F(i,0,A){
		i64 L=B;
		if(i==A)L--;
		F(j,0,L)if(vi[i][j].size()&1){
			// if(i==A&&j==B)break;
			// print();
			if(vi[i][j].size()==1)add(i,j);//,cout<<"?"<<i<<' '<<j<<endl;
			if(fg)break;
			// cout<<vi[i][j].size()<<endl;
			mv3(i,j);
			// cout<<i<<' '<<j<<' '<<vi[i][j+1].size()<<"?\n";
		}
		// print();
		if(fg)break;
		F(j,0,L){
			while(vi[i][j].size()>1)mv2(i,j);
			if(vi[i][j].size()){
				fg=1;
				break;
			}
		}
		if(fg)break;
		// print();
	}
	if(fg){
		puts("No");
		return;
	}
	for(auto[x,y,z]:Ans){
		if(!z){
			i64 t=min(x,y);
			// printf("2 %lld %lld\n",x,y);
			if(a[x]!=a[y]){
				puts("No");
				return;
			}
			a[t]=a[x]+a[y];
			// puts("?");
			a[x^y^t]=0;
		}
		else{
			// printf("3 %lld %lld %lld\n",x,y,z);
			if(a[x]!=a[y]||a[y]!=a[z]){
				puts("No");
				return;
			}
			i64 t=min({x,y,z});
			a[t]=a[x]+a[y]+a[z];
			if(x!=t)a[x]=0;
			if(y!=t)a[y]=0;
			if(z!=t)a[z]=0;
		}
	}
	i64 cnt=0;
	F(i,1,n)cnt+=!!a[i];
	if(cnt!=1){
		puts("No");
		return;
	}
	puts("Yes");
	printf("%lld\n",(i64)Ans.size());
	for(auto[x,y,z]:Ans){
		if(!z){
			printf("2 %lld %lld\n",x,y);
		}
		else{
			printf("3 %lld %lld %lld\n",x,y,z);
		}
	}
}
int main(){
	// freopen("1.in","r",stdin);
	// freopen("1.out","w",stdout);
	
	i64 T=read();while(T--)solve();return 0;
}
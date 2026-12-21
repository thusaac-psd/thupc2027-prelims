#if 0
g++ -std=c++14 -pipe -Wall -Wextra $0 $* -o ${0%.*} && time ./${0%.*}
exit
#endif
#include<bits/stdc++.h>
#define i64 int64_t
using namespace std;
#define deb(a...) [](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)
const int maxn=2010,mod=1e9+7;

int dis[maxn];
int a[maxn];

int n,k;
basic_string<int>G[maxn];

void mkdis(int u,int fa){
	for(int v:G[u])if(v!=fa)dis[v]=dis[u]+1,mkdis(v,u);
}

int D;

basic_string<int> seq_a[maxn];
int s[maxn],tp;

int p2[maxn],iv[maxn];
i64 qpow(i64 a,int n){
	i64 r=1;while(n){if(n&1)(r*=a)%=mod;(a*=a)%=mod;n>>=1;}return r;
}

int kfa[maxn];
pair<int,int>sa[maxn];

void dfs0(int u,int fa){
	// assert(D);

	s[++tp]=u;
	if(tp>D)kfa[u]=s[tp-D+1];//]+=a[u];
	else kfa[u]=0;
	for(int v:G[u])if(v!=fa)dfs0(v,u);
	--tp;
}

// constexpr int N = 360007;  // N 是最大可以存储的元素数量

// class Hash {
//  private:
//   int keys[N];
//   int values[N];

//  public:
//   Hash() { for(int i=0;i<N;++i)values[i]=1; }

//   int& operator[](int n) {
//     // 返回一个指向对应 Hash[Key] 的引用
//     // 修改成不为 0 的值，0 时视为空
//     int idx = (n % N + N) % N, cnt = 1;
//     while (keys[idx] != n && values[idx] != 1) {
//       idx = (idx + cnt * cnt) % N;
//       cnt += 1;
//     }
//     keys[idx] = n;
//     return values[idx];
//   }
// }coe1,coe2;

// unordered_map<int,int>coe0(maxn*maxn*2),coe1(maxn*maxn*2);//0,cnt1;
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
cc_hash_table<int,int> coe0,coe1;//0,cnt1;
// int z=0;
int& at0(int v){
	// return z;
	return coe0.insert({v,1}).first->second;
}
int& at1(int v){
	// return z;
	return coe1.insert({v,1}).first->second;
}
int ans;

void dfs1(int u,int fa,int d){
	for(int v:G[u])if(v!=fa){
		for(int i=0;i<(int)seq_a[v].size();){
			int j=i;while(j<(int)seq_a[v].size()
				&&seq_a[v][i]==seq_a[v][j])++j;
			
			int&c0=at0(seq_a[v][i]-d);
			int&c1=at1(seq_a[v][i]-d);

			ans=(ans+(i64)(c0-1)*c1%mod*(j-i))%mod;
			if(fa)c1=(i64)c1*(j-i+1)%mod;
			else c0=(i64)c0*(j-i+1)%mod;
			
			i=j;
		}
	}

	for(int v:G[u])if(v!=fa){
		for(int i=0;i<(int)seq_a[v].size();){
			int j=i;while(j<(int)seq_a[v].size()
				&&seq_a[v][i]==seq_a[v][j])++j;
			
			int&c0=at0(seq_a[v][i]-d);
			int&c1=at1(seq_a[v][i]-d);

			if(fa)c1=(i64)c1*iv[j-i+1]%mod;
			else c0=(i64)c0*iv[j-i+1]%mod;
			
			i=j;
		}
		dfs1(v,u,d+1);
		for(int i=0;i<(int)seq_a[v].size();){
			int j=i;while(j<(int)seq_a[v].size()
				&&seq_a[v][i]==seq_a[v][j])++j;
			
			int&c0=at0(seq_a[v][i]-d);
			int&c1=at1(seq_a[v][i]-d);

			if(fa)c1=(i64)c1*(j-i+1)%mod;
			else c0=(i64)c0*(j-i+1)%mod;
			
			i=j;
		}
	}

	for(int v:G[u])if(v!=fa){
		for(int i=0;i<(int)seq_a[v].size();){
			int j=i;while(j<(int)seq_a[v].size()
				&&seq_a[v][i]==seq_a[v][j])++j;
			
			int&c0=at0(seq_a[v][i]-d);
			int&c1=at1(seq_a[v][i]-d);

			if(fa)c1=(i64)c1*iv[j-i+1]%mod;
			else c0=(i64)c0*iv[j-i+1]%mod;
			
			i=j;
		}
	}

	// for(int v:G[u]){
	// 	for(int a:seq_a[v]){
	// 		ans=(ans+(i64)(p2[cnt0[a-d]]-1)*p2[cnt1[a-d]])%mod;
	// 		++cnt1[a-d];
	// 	}
	// }
	// for(int v:G[u]){
	// 	for(int a:seq_a[v])--cnt1[a-d];
	// 	dfs1(v,u,d+1);
	// 	for(int a:seq_a[v])++cnt1[a-d];
	// }
	// for(int v:G[u])for(int a:seq_a[v])--cnt1[a-d];
}

namespace sol0{
	void dfs(int u,int fa,int gl,int coe){
		if(!fa)gl=a[u],(++ans)%=mod,coe=1;
		else if(a[u]==gl)(ans+=coe)%=mod,coe=coe*2%mod;
		for(int v:G[u])if(v!=fa)dfs(v,u,gl+1,coe);
	}
}

void sol(){
	cin>>n>>k;
	for(int i=1;i<=n;++i)G[i]={};
	for(int i=1,u,v;i<n;++i){
		cin>>u>>v;
		G[u]+=v,G[v]+=u;
	}
	for(int i=1;i<=n;++i)cin>>a[i];

	if(k==0){
		ans=0;for(int i=1;i<=n;++i)sol0::dfs(i,0,0,0);
		cout<<ans<<'\n';return;
	}

	if(k%2||k>0){
		int ans=n;
		for(int i=1;i<=n;++i){
			dis[i]=0;mkdis(i,0);
			for(int j=i+1;j<=n;++j)if(dis[j]+k==abs(a[i]-a[j]))++ans;
		}
		cout<<ans<<'\n';return;
	}

	D=-k/2;

	ans=n;
	for(int i=1;i<=n;++i)sa[i]={a[i],i};
	sort(sa+1,sa+n+1);
	// iota(sa+1,sa+n+1,1);sort(sa+1,sa+n+1,[](auto i,auto j){return a[i]<a[j];});
	for(int u=1;u<=n;++u){
		for(int i=1;i<=n;++i)seq_a[i]={};
		// cnt={};
		// coe0=coe1={};
		dfs0(u,0);
		for(int i=1;i<=n;++i){
			auto[au,u]=sa[i];
			if(kfa[u])seq_a[kfa[u]]+=au;
		}
		// for(int i=1;i<=n;++i)
		// 	sort(seq_a[i].begin(),seq_a[i].end());

		dfs1(u,0,0);
	}
	cout<<ans<<'\n';
}

signed main(){
	p2[0]=1;for(int i=1;i<maxn;++i)p2[i]=2*p2[i-1]%mod;
	for(int i=1;i<maxn;++i)iv[i]=qpow(i,mod-2);
	ios::sync_with_stdio(0),cin.tie(0);
	int T;cin>>T;while(T--)sol();
}

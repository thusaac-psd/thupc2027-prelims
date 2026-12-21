#include<stdio.h>
#include<algorithm>
#include<vector>
#include<assert.h>
#include<array>
#define M 200005
using namespace std;
using ll=long long;
int n;
ll a[M],p3[38],w[M];
vector<int> v[60][38];
vector<array<int,3>> ans;
pair<int,int> gt(ll x){
	int p=__builtin_ctzll(x);x>>=p;
	if(!binary_search(p3,p3+38,x)) return {-1,-1};
	int q=lower_bound(p3,p3+38,x)-p3;
	return {p,q};
}
void solve(){
	scanf("%d",&n);
	ll g=0,s=0;
	for(int i=1;i<=n;++i) scanf("%lld",a+i),g=__gcd(g,a[i]),s+=a[i];
	auto [A,B]=gt(s/g);
	if(A==-1) return puts("No"),void();
	for(int i=0;i<=A;++i) for(int j=0;j<=B;++j) v[i][j].clear();
	for(int i=1;i<=n;++i){
		auto [p,q]=gt(a[i]/g);
		if(p==-1||p>A||q>B) return puts("No"),void();
		v[p][q].push_back(i);
	}
	ans.clear();
	for(int i=0;i<=A;++i){
		if(i<A){
			w[B+1]=0;
			for(int j=B;~j;--j){
				ll sz=v[i][j].size();
				ll t=min(w[j+1]*3,sz);
				sz-=t,w[j]=w[j+1]*3-t;
				if(sz&1) ++w[j];
			}
			if(w[0]) return puts("No"),void();
		}
		for(int j=0;j<=B;++j){
			ll t=i<A?w[j+1]*3:v[i][j].size();
			if(i==A&&j==B) continue;
			for(int k=0;k<t;k+=3){
				int a=v[i][j][k],b=v[i][j][k+1],c=v[i][j][k+2];
				ans.push_back({a,b,c});
				v[i][j+1].push_back(min({a,b,c}));
			}
			for(int k=t;k<v[i][j].size();k+=2){
				int a=v[i][j][k],b=v[i][j][k+1];
				ans.push_back({a,b,0});
				v[i+1][j].push_back(min(a,b));
			}
		}
	}
	puts("Yes");
	printf("%d\n",(int)ans.size());
	for(auto [a,b,c]:ans){
		if(c) printf("3 %d %d %d\n",a,b,c);
		else printf("2 %d %d\n",a,b);
	}
}
int main(){
	p3[0]=1;
	for(int i=1;i<38;++i) p3[i]=p3[i-1]*3;
	int T;scanf("%d",&T);
	while(T--) solve();
}
#include<bits/stdc++.h>
#define LL long long 
#define pb push_back
#define ci const int 
using namespace std;
const int N=2e6+15;
LL A[N],B[N],ans;
vector<int>V[N];
int n,T,TOT,PB;
inline void calc(int x){
	LL A1=0,A2=0,B1=0,B2=0;
	for(int v:V[x]){
		if(A[v]>A1){
			A2=A1,A1=A[v];
		}
		else{
			A2=max(A2,A[v]);
		}
		if(B[v]>B1){
			B2=B1,B1=B[v];
		}
		else{
			B2=max(B2,B[v]);
		}
	}
	LL p=max(max(A2-A[x],B2-B[x]),max(0ll,min(A1-A[x],B1-B[x])));
	A[x]+=p,B[x]+=p;
	if(p>0) PB=max(PB,TOT);
}
void dfs1(ci s,ci fa){
	for(int v:V[s]){
		if(v==fa) continue;
		dfs1(v,s);
	}
	calc(s);
}
void dfs2(ci s,ci fa){
	calc(s);
	for(int v:V[s]){
		if(v==fa) continue;
		dfs2(v,s);
	}
}
void Sol(){
	scanf("%d",&n);
	for(int i=1; i<=n; ++i){
		LL x;
		scanf("%lld",&x);
		if(x>0) A[i]=x,B[i]=0;
		else A[i]=0,B[i]=-x;
		V[i].clear(),V[i].shrink_to_fit();
	}
	for(int i=1; i<n; ++i){
		int x,y;
		scanf("%d %d",&x,&y);
		V[x].pb(y),V[y].pb(x);
	}
	for(int ii=1; ; ++ii){
		TOT=ii;
		dfs1(1,0);
		dfs2(1,0);
		if(PB!=TOT) break;
	}
	ans=0;
	for(int i=1; i<=n; ++i){
		ans+=A[i]*2+B[i]*2;
		for(int v:V[i]){
			ans-=min(A[i],A[v]);
			ans-=min(B[i],B[v]);
		}
	}
	printf("%lld\n",ans/2);
}
int main(){
//	freopen("1.out","w",stdout);
	scanf("%d",&T);
	while(T--) Sol();
}
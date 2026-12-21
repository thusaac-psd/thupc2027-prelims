#include<bits/stdc++.h>
#define LL long long 
#define pb push_back
#define ci const int 
using namespace std;
const int N=2e6+15;
LL A[N],B[N],ans[N],p[N];
vector<int>V[N];
int n,T;
LL X,Y;
void add(LL v){
	if(v>X) Y=X,X=v;
	else Y=max(Y,v);
}
void dfs1(ci s,ci fa){
	for(int v:V[s]){
		if(v==fa) continue;
		dfs1(v,s);
	}
	X=Y=0;
	for(int v:V[s]){
		if(v==fa) continue;
		LL t1=A[v]-A[s],t2=B[v]-B[s];
		if(t1>t2) swap(t1,t2);
		add(t1);
		add(t2+p[v]);
	}
	p[s]=X-Y;
	A[s]+=Y,B[s]+=Y;
	ans[s]=A[s]+B[s];
	for(int v:V[s]){
		if(v==fa) continue;
		ans[s]+=ans[v]-min(A[s],A[v])-min(B[s],B[v])-max(0ll,min(min(A[s]-A[v],B[s]-B[v]),p[v]));
	}
}
void Sol(){
	scanf("%d",&n);
	for(int i=1; i<=n; ++i){
		LL x;
		scanf("%lld",&x);
		if(x>0) A[i]=x,B[i]=0;
		else A[i]=0,B[i]=-x;
		ans[i]=p[i]=0;
		V[i].clear(),V[i].shrink_to_fit();
	}
	for(int i=1; i<n; ++i){
		int x,y;
		scanf("%d %d",&x,&y);
		V[x].pb(y),V[y].pb(x);
	}
	dfs1(1,0);
	printf("%lld\n",ans[1]);
}
int main(){
//	freopen("1.out","w",stdout);
	scanf("%d",&T);
	while(T--) Sol();
}
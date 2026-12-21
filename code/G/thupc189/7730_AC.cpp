#include<bits/stdc++.h>
using namespace std;

int n,m,k,S;
int flag[300010],fa[300010];
int fnd(int x) {return (x==fa[x])?x:(fa[x]=fnd(fa[x]));}
struct Line{
	int x,y;
	long long w;
};
bool cmp(Line x,Line y){
	return x.w>y.w;
}
vector<Line> L,L0;
vector<int> T;
vector<int> line[300010],in[300010];

int main()
{
	// freopen("1.in","r",stdin);
	// freopen("1.out","w",stdout);

	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;++i){
		int x,y,w;
		scanf("%d%d%d",&x,&y,&w);
		L0.push_back({x,y,w});
		line[x].push_back(y);
		in[y].push_back(x);
	}
	scanf("%d%d",&S,&k);
	T.resize(k);
	for(int i=0;i<k;++i) scanf("%d",&T[i]);

	queue<int> q;
	q.push(S),flag[S]|=1;
	while(!q.empty()){
		int p=q.front();
		q.pop();
		for(auto v:line[p]){
			if(flag[v]&1) continue;
			q.push(v),flag[v]|=1;
		}
	}

	for(auto v:T) q.push(v),flag[v]|=2;
	while(!q.empty()){
		int p=q.front();
		q.pop();
		for(auto v:in[p]){
			if(flag[v]&2) continue;
			q.push(v),flag[v]|=2;
		}
	}

	for(auto v:L0){
		if(flag[v.x]!=3||flag[v.y]!=3) continue;
		L.push_back(v);
	}
	sort(L.begin(),L.end(),cmp);
	for(int i=1;i<=n+1;++i) fa[i]=i;
	for(auto v:T) fa[fnd(v)]=n+1;

	// for(int i=1;i<=n;++i) cerr<<flag[i]<<" ";
	// cerr<<"\n";

	long long ans=0;
	for(auto v:L){
		if(fnd(v.x)==fnd(v.y)) ans+=v.w;
		else fa[fnd(v.x)]=fnd(v.y);
	}
	printf("%lld\n",ans);

	return 0;
}
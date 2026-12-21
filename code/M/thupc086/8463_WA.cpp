#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int T,n;
int a[2000010];
int fa[2000010];
vector<int> G[1010]; 
int ffl;
int find(int x){
	return fa[x]=(fa[x]==x?x:find(fa[x]));
}
void dfs(int d){
	int fl=0;
	for(int i=1;i<=n;i++)if(a[i])fl=1;
	if(!fl){
		ffl=1;
		return ;
	}
	if(!d||ffl)return;
//	cout<<d<<'\n';
//	for(int i=1;i<=n;i++){
//		cout
//	}
	for(int s=1;s<(1<<n);s++){
		for(int i=1;i<=n;i++)fa[i]=i;
		for(int i=1;i<=n;i++)for(int j:G[i])if(((s>>i-1)&1)&&((s>>j-1)&1))fa[find(i)]=find(j);
		int la=-1,fffl=1;
		for(int i=1;i<=n;i++)if((s>>i-1)&1){
			if((~la)&&find(i)!=la){
				fffl=0;
				break;
			}
			else if(la==-1)la=find(i);
		}
		if(fffl){
			for(int i=1;i<=n;i++)if((s>>i-1)&1)a[i]--;
			dfs(d-1);
			for(int i=1;i<=n;i++)if((s>>i-1)&1)a[i]+=2;
			dfs(d-1);
			for(int i=1;i<=n;i++)if((s>>i-1)&1)a[i]--;
		}
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++)G[i].clear();
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1,x,y;i<n;i++){
			cin>>x>>y;
			G[x].push_back(y);
		}
		ffl=0; 
		for(int i=0;i<=10;i++){
			dfs(i);
			if(ffl){
				cout<<i<<'\n';
				break;
			}
		}
	}	
	return 0;
}
/*
1
5
2 -1 0 2 1
1 2
1 3
3 4
3 5


*/
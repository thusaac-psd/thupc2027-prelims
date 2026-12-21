#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+10;
int t,n,a[N],g0[N],g1[N],f0[N],f1[N];
vector<int>g[N];
void dfs(int x,int fa){
	for(int y:g[x]){
		if(y==fa)continue;
		dfs(y,x);
	}
	int d00=0,d01=0,d10=0,d11=0;
	int q00=0,q01=0,q10=0,q11=0;
	for(int y:g[x]){
		if(y==fa)continue;
		if(f0[y]>=d01)d00=d01,d01=f0[y];
		else if(f0[y]>d00)d00=f0[y];
		
		if(f1[y]>=d11)d10=d11,d11=f1[y];
		else if(f1[y]>d10)d10=f1[y]; 
		
		if(g0[y]>=q01)q00=q01,q01=g0[y];
		else if(g0[y]>q00)q00=g0[y];
		
		if(g1[y]>=q11)q10=q11,q11=g1[y];
		else if(g1[y]>q10)q10=g1[y];
	}
	if(d11>q11){
		d10=max(0ll,d10-q11);
		f0[x]+=q11,f1[x]+=q11;
		d11-=q11; 
	}
	else{
		d10=d11=0;
	}
	if(d01>q01){
		d00=max(0ll,d00-q01);
		f0[x]+=q01,f1[x]+=q01;
		d01-=q01;
	}
	else d01=d00=0; 
	//合并能传递到根的 
	a[x]+=d10-d00;
	f0[x]+=d00,f1[x]+=d10;
	int k0=d01-d00,k1=d11-d10;
	if(a[x]>0){
		int w0=min(k0,a[x]);
		k0-=w0,a[x]-=w0;
		f0[x]+=w0;
	}
	else{
		int w1=min(k1,-a[x]);
		k1-=w1,a[x]+=w1;
		f1[x]+=w1;
	}
//	int kk=min(k0,k1);
//	k0-=kk,k1-=kk;
//	f0[x]+=kk,f1[x]+=kk;
	//cout<<f0[x]<<" "<<f1[x]<<" "<<g0[x]<<" "<<g1[x]<<endl;
	//不能传递到根的
//	if(k0>q01)q00=q01,q01=k0;
//	else if(k0>q00)q00=k0;
//	if(k1>q11)q10=q11,q11=k1;
//	else if(k1>q10)q10=k1;
	f0[x]+=q00+q10,f1[x]+=q00+q10;
//	g0[x]+=q01-q00,k0=0;
//	g1[x]+=q11-q10,k1=0;
	int w0=q01-q00,w1=q11-q10;
	k0=max(0ll,k0-q00),k1=max(0ll,k1-q10);
	if(k0>w0)f0[x]+=w0,f1[x]+=w0,k0-=w0;
	else f0[x]+=k0,f1[x]+=k0,g0[x]+=w0-k0,k0=0;
	if(k1>w1)f1[x]+=w1,f1[x]+=w1,k1-=w1;
	else f0[x]+=k1,f1[x]+=k1,g0[x]+=w1-k1,k1=0;
	int kk=min(k0,k1);
	k0-=kk,k1-=kk;
	f0[x]+=kk,f1[x]+=kk;
	g0[x]+=k0,g1[x]+=k1;
	if(a[x]>0)f0[x]+=a[x];
	else f1[x]-=a[x];
//	cout<<f0[x]<<" "<<f1[x]<<" "<<g0[x]<<" "<<g1[x]<<endl;
//	cout<<q00<<" "<<q01<<" "<<q10<<" "<<q11<<endl;
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)g[i].clear(),f0[i]=f1[i]=g0[i]=g1[i]=0;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	dfs(1,0);
	cout<<f0[1]+f1[1]+g0[1]+g1[1]<<"\n";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>t;
	while(t--)solve();
	return 0;
}
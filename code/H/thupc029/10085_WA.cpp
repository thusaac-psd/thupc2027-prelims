#include <cstdio>
#include <iostream>
#include <algorithm>
#include <string>
#include <cmath>
#include <vector>
#include <queue>
#define MOD 1000000007
#define ll long long
#define fi first
#define se second
using namespace std;
ll n,a[2000010],u,v,ans,fa[2000010],o_[2000010],op[2000010];
vector <int> ve[2000010];
vector <ll> vz,vf;
void dfs(int x){
	if(ve[x].size()==1&&x!=1){
		if(a[x]>0){
			o_[x]=a[x];
		}
		else{
			op[x]=-a[x];
		}
		ans+=abs(a[x]);
		return;
	}
	for(auto i:ve[x]){
		if(i==fa[x]) continue;
		fa[i]=x;
		dfs(i);
	}
	vz.clear();vf.clear();
	for(auto i:ve[x]){
		if(i==fa[x]) continue;
		vz.push_back(op[i]);
		vf.push_back(o_[i]);
	}
	sort(vz.begin(),vz.end());
	sort(vf.begin(),vf.end());
	ans+=abs(a[x]);
	ll mxz=vz.back(),mxf=vf.back(),t,t1=0,t2=0;
	if(a[x]>0){
		o_[x]=abs(a[x]);
		for(int i=0;i<vf.size();i++){
			ans-=vf[i]-max(0ll,vf[i]-a[x]);
			vf[i]=max(0ll,vf[i]-a[x]);
		}
		a[x]=max(0ll,a[x]-mxf);
		if(a[x]==0&&vf.size()>=2){
			o_[x]+=vf[vf.size()-2];
			op[x]+=vf[vf.size()-2];
			t1=vf[vf.size()-2];
			t=0;
			for(auto i:vf){
				t+=min(i,vf[vf.size()-2]);
			}
			ans-=t;
			ans+=vf[vf.size()-2]*2;
		}
		if(vz.size()>=2){
			o_[x]+=vz[vz.size()-2];
			op[x]+=vz[vz.size()-2];
			t2=vz[vz.size()-2];
			t=0;
			for(auto i:vz){
				t+=min(i,vz[vz.size()-2]);
			}
			ans-=t;
			ans+=vz[vz.size()-2]*2;
		}
	}
	else{
		op[x]=abs(a[x]);
		for(int i=0;i<vz.size();i++){
			ans-=vz[i]-max(0ll,vz[i]-abs(a[x]));
			vz[i]=max(0ll,vz[i]-abs(a[x]));
		}
		a[x]=-max(0ll,-a[x]-mxz);
		if(a[x]==0&&vz.size()>=2){
			o_[x]+=vz[vz.size()-2];
			op[x]+=vz[vz.size()-2];
			t2=vz[vz.size()-2];
			t=0;
			for(auto i:vz){
				t+=min(i,vz[vz.size()-2]);
			}
			ans-=t;
			ans+=vz[vz.size()-2]*2;
		}
		if(vf.size()>=2){
			o_[x]+=vf[vf.size()-2];
			op[x]+=vf[vf.size()-2];
			t1=vf[vf.size()-2];
			t=0;
			for(auto i:vf){
				t+=min(i,vf[vf.size()-2]);
			}
			ans-=t;
			ans+=vf[vf.size()-2]*2;
		}
	}
	ans-=2*min(t1,t2);
	op[x]-=min(t1,t2);
	o_[x]-=min(t1,t2);
}
void sol(){
	cin>>n;ans=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<n;i++){
		cin>>u>>v;
		ve[u].push_back(v);
		ve[v].push_back(u);
	}
	if(n==1){
		cout<<abs(a[1])<<'\n';
		ve[1].clear();
		return;
	}
	dfs(1);
	for(int i=1;i<=n;i++){
		ve[i].clear();o_[i]=op[i]=0;
		ve[i].shrink_to_fit();
	}
	cout<<ans<<'\n';
} 
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	//init();
	int T=1;
	cin>>T;
	while(T--){
		sol();
	}
	return 0;
} 
#include<bits/stdc++.h>
#define int long long
#define N 2000005
#define fi first
#define se second
using namespace std;
int tt;
int n;
int a[N],b[N],c[N];
pair<int,int>ma[N],mb[N];
vector<int>v[N];
inline pair<int,int>mxa(pair<int,int>x,int y){
	if(x.first==y)return x;
	if(x.second==y){
		if(a[x.first]<a[x.second])return {x.second,x.first};
		return x;
	}
	if(a[x.first]<a[y]){
		return {y,x.second};
	}
	else if(a[x.second]<a[y]){
		return {x.first,y};
	}
	return x;
}
inline pair<int,int>mxb(pair<int,int>x,int y){
	if(x.first==y)return x;
	if(x.second==y){
		if(b[x.first]<b[x.second])return {x.second,x.first};
		return x;
	}
	if(b[x.first]<b[y]){
		return {y,x.second};
	}
	else if(b[x.second]<b[y]){
		return {y,x.second};
	}
	return x;
}
priority_queue<pair<int,int> >q[2];
mt19937_64 rnd(11);
inline void chk(int x){
	int A=a[x],B=b[x];
	bool flag=0;
	if(b[mb[x].se]>b[x]){
		int del=b[mb[x].se]-b[x];
		flag=1;a[x]+=del,b[x]+=del;
	}
	if(a[ma[x].se]>a[x]){
		int del=a[ma[x].se]-a[x];
		flag=1;a[x]+=del,b[x]+=del;
	}
	if(a[ma[x].fi]>a[x]&&b[mb[x].fi]>b[x]){
		int del=min(a[ma[x].fi]-a[x],b[ma[x].fi]-b[x]);
		flag=1;a[x]+=del,b[x]+=del;
	}
	if(!flag)return;
//	cout<<x<<":"<<a[x]<<' '<<b[x]<<"\n";
	q[0].push({a[x],x});q[1].push({b[x],x});
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>tt;
	a[0]=-1;
	while(tt--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>c[i];
			a[i]=b[i]=0;
			if(c[i]<0)b[i]=-c[i];
			else a[i]=c[i];
		}
		for(int i=1;i<n;i++){
			int x,y;cin>>x>>y;
			v[x].push_back(y);v[y].push_back(x);
		}
		for(int i=1;i<=n;i++){
			ma[i]={0,0},mb[i]={0,0};
			for(auto j:v[i]){
				ma[i]=mxa(ma[i],j);
				mb[i]=mxb(mb[i],j);
			}
//			cout<<ma[i].fi<<' '<<ma[i].se<<")";
		}
		for(int i=1;i<=n;i++){
			chk(i);
		}
		while(q[0].size()||q[1].size()){
			int f=rnd()%2;
			if(!q[0].size())f=1;
			if(!q[1].size())f=0;
			int i=q[f].top().second,s=q[f].top().first;q[f].pop();
			if(s!=a[i])continue;
			for(auto j:v[i]){
				ma[j]=mxa(ma[j],i);
				mb[j]=mxb(mb[j],i);
				chk(j);
			}
		}
		int ans=0;
		for(int i=1;i<=n;i++){
			ans+=a[i]+b[i];
			for(auto j:v[i]){
				if(i<j)ans-=min(a[i],a[j])+min(b[i],b[j]);
			}
		}
		cout<<ans<<'\n';
		for(int i=1;i<=n;i++)v[i].clear();
	}
	return 0;
}
#include<bits/stdc++.h>
#define cc array<int,2>
#define ar array<int,3>
#define Ar array<ar,3>
#define int __int128
using namespace std;
int t,a,b,c,xa,ya,xb,yb,xc,yc,ua,va,ub,vb,uc,vc,a1,a2,a3,b1,b2,b3,c1,c2,c3;
bool jfc(int u,int v,int&a,int&b,int&c){
	int Xa=xa-xc,Xb=xb-xc,C1=u-xc,Ya=ya-yc,Yb=yb-yc,C2=v-yc;
	int nc=(C1*Ya-C2*Xa);if(nc%(Xb*Ya-Yb*Xa))return 0;b=nc/(Xb*Ya-Yb*Xa);
	C1-=b*Xb;if(Xa){if(C1%Xa)return 0;a=C1/Xa;}else{C2-=b*Yb;if(C2%Ya)return 0;a=C2/Ya;}
	c=1-a-b;return 1;
}
ar operator+(const ar&a,const ar&b){return{a[0]+b[0],a[1]+b[1],a[2]+b[2]};}
ar operator-(const ar&a,const ar&b){return{a[0]-b[0],a[1]-b[1],a[2]-b[2]};}
map<Ar,int>mp;
int M(int x){return(x%3+3)%3;}
void dfs(Ar u){
	for(int i:{0,1,2})for(int j:{0,1,2})if(abs((long long)u[i][j])>4)return;
	if(mp.count(u))return;mp[u]=1;
	dfs({u[1]+u[2]-u[0],u[1],u[2]});
	dfs({u[0],u[0]+u[2]-u[1],u[2]});
	dfs({u[0],u[1],u[0]+u[1]-u[2]});
}
int read(){long long x;cin>>x;return x;}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	t=read();
	Ar u={(ar){1,0,0},(ar){0,1,0},(ar){0,0,1}};dfs(u);
	while(t--){
		xa=read(),ya=read(),xb=read(),yb=read(),xc=read(),yc=read(),ua=read(),va=read(),ub=read(),vb=read(),uc=read(),vc=read();
		if(!jfc(ua,va,a1,b1,c1)){cout<<"No\n";continue;}
		if(!jfc(ub,vb,a2,b2,c2)){cout<<"No\n";continue;}
		if(!jfc(uc,vc,a3,b3,c3)){cout<<"No\n";continue;}
		int flag=max({a1,a2,a3})-min({a1,a2,a3})==1&&max({b1,b2,b3})-min({b1,b2,b3})&&max({c1,c2,c3})-min({c1,c2,c3})==1;
		if(!flag){cout<<"No\n";continue;}flag=0;
		for(auto v:mp){
			auto x=v.first;
			flag|=M(a1)==M(x[0][0])&&M(b1)==M(x[0][1])&&M(c1)==M(x[0][2])&&M(a2)==M(x[1][0])&&M(b2)==M(x[1][1])&&M(c2)==M(x[1][2])&&M(a3)==M(x[2][0])&&M(b3)==M(x[2][1])&&M(c3)==M(x[2][2]);
		}
		cout<<(flag?"Yes\n":"No\n");
		//cout<<(vis[1][2]&&vis[1][3]&&vis[2][3]?"Yes\n":"No\n");
	}
}
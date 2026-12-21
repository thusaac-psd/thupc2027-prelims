#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pr pair<int,int>
#define tp pair<pr,int>
#define vi vector<int>
#define vp vector<pr>
#define vt vector<tp>
#define pb push_back
#define fi first
#define se second
#define N 210000
#define M 110
int t,n,r,a[N];
set<pr> s;
vi g[M][M];
vt ans;
inline void rep(){
	cout<<"No"<<'\n';
	return ;
}
inline pr chk(int x){
	pr r={0,0};
	while(x%2==0){
		r.fi++;
		x/=2;
	}
	while(x%3==0){
		r.se++;
		x/=3;
	}
	if(x!=1){
		r={-1,-1};
	}
	return r;
}
inline void op(int x,int y,int z){
	if(z==0){
		if(x>y){
			swap(x,y);
		}
		ans.pb({{x,y},0});
		a[x]*=2;
	}
	else{
		if(x>y){
			swap(x,y);
		}
		if(x>z){
			swap(x,z);
		}
		if(y>z){
			swap(y,z);
		}
		ans.pb({{x,y},z});
		a[x]*=3;
	}
	return ;
}
inline int gb(int i,int j){
	int v=g[i][j].back();
	g[i][j].pop_back();
	return v;
}
inline int getne(int i,int j){
	int ne=1;
	s.clear();
	j++;
	while(j<=100){
		ne*=3;
		if(ne>=n+1){
			return 1;
		}
		while(ne&&g[i][j].size()>=1){
			s.insert({j,gb(i,j)});
			ne--;
		}
		if(ne==0){
			break;
		}
		j++;
	}
	return 0;
}
inline void solve(){
	ans.clear();
	for(int i=0;i<=M-1;i++){
		for(int j=0;j<=M-1;j++){
			g[i][j].clear();
		}
	}
	r=0;
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		r+=a[i];
	}
	for(int i=1;i<=n;i++){
		if(r%a[i]!=0){
			rep();
			return ;
		}
		pr t=chk(r/a[i]);
		if(t.fi==-1){
			rep();
			return ;
		}
		g[t.fi][t.se].pb(i);
	}
	for(int i=100;i>=1;i--){
		for(int j=0;j<=100;j++){
			while(g[i][j].size()>=2){
				int x=gb(i,j),y=gb(i,j);
				op(x,y,0);
				g[i-1][j].pb(min(x,y));
			}
			if(!g[i][j].empty()){
				int fl=getne(i,j);
				if(fl==1){
					rep();
					return ;
				}
				while(s.size()>=2){
					pr t1=(*s.rbegin());
					s.erase(t1);
					pr t2=(*s.rbegin());
					s.erase(t2);
					pr t3=(*s.rbegin());
					s.erase(t3);
					op(t1.se,t2.se,t3.se);
					s.insert({t1.fi-1,min(t1.se,min(t2.se,t3.se))});
				}
				g[i][j].pb((*s.rbegin()).se);
			}
			while(g[i][j].size()>=2){
				int x=gb(i,j),y=gb(i,j);
				op(x,y,0);
				g[i-1][j].pb(min(x,y));
			}
		}
	}
	for(int i=100;i>=1;i--){
		while(g[0][i].size()){
			int x=gb(0,i),y=gb(0,i),z=gb(0,i);
			op(x,y,z);
			g[0][i-1].pb(min(x,min(y,z)));
		}
	}
	cout<<"Yes"<<'\n';
	cout<<ans.size()<<'\n';
	for(auto v:ans){
		if(v.se==0){
			cout<<2<<' '<<v.fi.fi<<' '<<v.fi.se<<'\n';
		}
		else{
			cout<<3<<' '<<v.fi.fi<<' '<<v.fi.se<<' '<<v.se<<'\n';
		}
	}
	return ;
}
signed main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	cin>>t;
	while(t--){
		solve();
	}
	return 0;
}
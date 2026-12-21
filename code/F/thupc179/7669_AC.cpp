#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
using namespace std;
int n,a[200009];
int zu[69],tp;
vector<int> u[500009];
vector<int> ji[69][69],dp[69][69];int fll;
struct n1{
	int x,y,dd;
}st[500009];
inline pair<int,int> check(int x){int ansl=0,ansr=0;
	while(x%2==0) x/=2,ansl++;
	while(x%3==0) x/=3,ansr++;
	if(x!=1) return {-1,-1};
	return {ansl,ansr};
}
struct n2{
	int op,x,y,z;
};
vector<n2> ans;
inline bool cnp(int x,int y){
	return st[x].dd<st[y].dd;
}
inline void bian(int x,int y){
	if(!ji[x][y].empty()) return;
	if(ji[x][y+1].empty()) bian(x,y+1);
	int kv=ji[x][y+1][ji[x][y+1].size()-1];
	ji[x][y+1].pop_back();
	ji[x][y].push_back(tp+1);ji[x][y].push_back(tp+2);ji[x][y].push_back(tp+3);
	u[kv].push_back(tp+1);u[kv].push_back(tp+2);u[kv].push_back(tp+3);
	st[++tp]={x,y,-1};st[++tp]={x,y,-1};st[++tp]={x,y,-1};
}
inline void fu(int x,int y,int zh){int num=0;
	for(int i=y;i<=63;i++) num+=ji[x][i].size();
	if(num==0) {
		fll=0;return;
	}
	if(ji[x][y].empty()) bian(x,y); 
	int kv=ji[x][y][ji[x][y].size()-1];ji[x][y].pop_back();
	st[kv].dd=zh;
}
inline void dfs(int x){
	for(int y:u[x]) dfs(y);
	n2 kkk={0,0,0,0};
	if(u[x].empty()) return;
	sort(u[x].begin(),u[x].end(),cnp);
	if(u[x].size()==2){
		kkk.op=2;kkk.x=st[u[x][0]].dd;kkk.y=st[u[x][1]].dd;
	}
	else{
		kkk.op=3;kkk.x=st[u[x][0]].dd;kkk.y=st[u[x][1]].dd;kkk.z=st[u[x][2]].dd;
	}
	st[x].dd=st[u[x][0]].dd;
	ans.push_back(kkk);
}
inline void solve(){
	for(int i=1;i<=tp;i++) u[i].clear();fll=1;
	cin>>n;int kv=0;tp=0;int sum=0;
	for(int i=0;i<=63;i++) for(int j=0;j<=63;j++) ji[i][j].clear(),dp[i][j].clear();
	for(int i=1;i<=n;i++) cin>>a[i],kv=__gcd(kv,a[i]),sum+=a[i];kv=__gcd(kv,sum);sum/=kv;
	for(int i=1;i<=n;i++) a[i]/=kv;
	for(int i=1;i<=n;i++){
		pair<int,int> ss=check(a[i]);
		if(ss.fi==-1){
			cout<<"No\n";return;
		}
		dp[ss.fi][ss.se].push_back(i);
	}//cout<<111<<'\n';
	pair<int,int> ss=check(sum);
	
	if(ss.fi==-1){
		cout<<"No\n";return;
	}int rt=tp+1;st[++tp]={ss.fi,ss.se,-1};ji[ss.fi][ss.se].push_back(tp);
//	cout<<ss.fi<<' '<<ss.se<<'\n';
	for(int i=ss.fi;i>=0;i--){
		for(int j=0;j<=63;j++) {
			for(int y:dp[i][j]){//cout<<i<<' '<<j<<'\n'<<'\n'; 
				fu(i,j,y);
				if(fll==0){
					cout<<"No\n";return;
				}int num=0;
				for(int k=0;k<=63;k++) num+=ji[i][k].size();
				if(tp>n*3){
					cout<<"No\n";return;
				}
			}
		}
		if(i==0) break;
		for(int j=0;j<=63;j++){
			for(int y:ji[i][j]){
				u[y].push_back(tp+1);u[y].push_back({tp+2});
				st[++tp]={i-1,j,-1};st[++tp]={i-1,j,-1};
				ji[i-1][j].push_back(tp);ji[i-1][j].push_back(tp-1);
			}
		}
		int num=0;
		for(int j=0;j<=63;j++) num+=ji[i-1][j].size();
		if(tp>n*3){
			cout<<"No\n";return;
		}
	}
	dfs(rt);
	cout<<"Yes\n";
	cout<<ans.size()<<'\n';
	for(n2 y:ans){
		cout<<y.op<<' '<<y.x<<' '<<y.y<<' ';
		if(y.op==3) cout<<y.z;cout<<'\n';
	}
	ans.clear();
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int _=1;
	cin>>_;
	while(_--) solve();
	cerr<<fixed<<setprecision(6)<<((double)clock()/((double)CLOCKS_PER_SEC))<<'\n';
	return 0;
}

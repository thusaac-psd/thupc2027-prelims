#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
typedef unsigned int uint;
typedef unsigned long long ull;
const ll mod=998244353;
ll x[3],y[3],xx[3],yy[3];
int flag=0;
pair<ll,ll> check(ll x0,ll y0){
	flag=1;
	ll p=x0*y[2]-y0*x[2],q=x[1]*y[2]-y[1]*x[2];
	if(!q) return flag=0,make_pair(0,0);
	else if(p%q) return flag=0,make_pair(0,0);
	ll pp=x0*y[1]-y0*x[1],qq=x[2]*y[1]-y[2]*x[1];
	if(!qq) return flag=0,make_pair(0,0);
	else if(pp%qq) return flag=0,make_pair(0,0);
	return make_pair(p/q,pp/qq);
}

void solve(){
	for(int i:{0,1,2}) cin>>x[i]>>y[i];
	for(int i:{0,1,2}) cin>>xx[i]>>yy[i],xx[i]-=x[0],yy[i]-=y[0];
	for(int i:{1,2,0}) x[i]-=x[0],y[i]-=y[0];
	for(int i:{0,1,2}){
		pair<ll,ll>tmp=check(xx[i],yy[i]);
		if(!flag) continue;
		if(abs(tmp.first+tmp.second)&1){
			if(abs(tmp.first)&1){
				if(i!=1) continue;
				if(xx[0]-xx[1]==x[2]&&yy[0]-yy[1]==y[2]&&xx[2]-xx[1]==x[1]&&yy[2]-yy[1]==y[1]){
					cout<<"Yes\n";return;
				}
				if(xx[0]-xx[1]==-x[1]&&yy[0]-yy[1]==-y[1]&&xx[2]-xx[1]==-x[2]&&yy[2]-yy[1]==-y[2]){
					cout<<"Yes\n";return;
				}
			}
			else{
				if(i!=2) continue;
				if(xx[1]-xx[2]==x[2]&&yy[1]-yy[2]==y[2]&&xx[0]-xx[2]==x[1]&&yy[0]-yy[2]==y[1]){
					cout<<"Yes\n";return;
				}
				if(xx[1]-xx[2]==-x[1]&&yy[1]-yy[2]==-y[1]&&xx[0]-xx[2]==-x[2]&&yy[0]-yy[2]==-y[2]){
					cout<<"Yes\n";return;
				}
			}
		}
		else{
			if(i!=0) continue;
			if(xx[2]-xx[0]==x[2]&&yy[2]-yy[0]==y[2]&&xx[1]-xx[0]==x[1]&&yy[1]-yy[0]==y[1]){
				cout<<"Yes\n";return;
			}
			if(xx[2]-xx[0]==-x[1]&&yy[2]-yy[0]==-y[1]&&xx[1]-xx[0]==-x[2]&&yy[1]-yy[0]==-y[2]){
				cout<<"Yes\n";return;
			}
		}
	}
	cout<<"No\n";
}
int main(){
	// freopen("test.in","r",stdin);
	// freopen("test.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int Ca=1;
	cin>>Ca;
	while(Ca--)solve();
	return 0;
}
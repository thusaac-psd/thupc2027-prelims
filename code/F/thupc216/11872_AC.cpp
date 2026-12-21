#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=2e5+10;
ll n,a[N];
vector<ll>hs[71][71];
#define T pair<ll,ll>
#define TT pair< T, T >
#define fi first
#define se second
#define mk make_pair
inline T gt(ll x){
	ll t1=0,t2=0;while(x%2==0)x/=2,t1++;
	while(x%3==0)x/=3,t2++;
	if(x!=1)return mk(-1,-1);
	return mk(t1,t2);
}
vector< TT >ans;
inline ll push2(ll x,ll y){
	ans.push_back(mk(mk(2,x),mk(y,0)));
	return min(x,y);
}
inline ll push3(ll x,ll y,ll z){
	ans.push_back(mk(mk(3,x),mk(y,z)));
	return min(x,min(y,z));
}
ll rc[71];
int main(){
//	freopen("test1.in","r",stdin);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	ll ti;cin>>ti;while(ti--){
		for(int i=0;i<60;i++)for(int j=0;j<60;j++)hs[i][j].clear();
		for(int i=0;i<60;i++)rc[i]=0;
		ans.clear();
		cin>>n;for(int i=1;i<=n;i++)cin>>a[i];
		ll gc=a[1];for(int i=1;i<=n;i++)gc=__gcd(gc,a[i]);
		for(int i=1;i<=n;i++)a[i]/=gc; 
		ll sum=0;for(int i=1;i<=n;i++)sum+=a[i];
		T tem=gt(sum);if(tem.fi==-1){
			cout<<"No"<<'\n';continue;
		}ll kz=0;for(int i=1;i<=n;i++){
			T g=gt(a[i]);
			if(g.fi==-1||g.fi>tem.fi||g.se>tem.se){
				kz=-1;break;
			}hs[g.fi][g.se].push_back(i);
		}if(kz==-1){
			cout<<"No"<<'\n';continue;
		}for(int i=0;i<tem.fi;i++){
			ll nd=0;
			for(int j=tem.se;j>=0;j--){
				rc[j]=nd;nd*=3;
				ll u=hs[i][j].size();
				if(nd>u){
					nd=nd-u;
				}else{
					u-=nd;nd=0;
					if(u&1)nd++;
				}
			}if(nd)kz=-1;
			if(kz==-1){
				break;
			}
			for(int j=0;j<=tem.se;j++){
				for(int t=0;t<rc[j]*3;t+=3){
					ll tt=push3(hs[i][j][t],hs[i][j][t+1],hs[i][j][t+2]);
					hs[i][j+1].push_back(tt);
				}
				for(int t=rc[j]*3;t<hs[i][j].size();t+=2){
					ll tt=push2(hs[i][j][t],hs[i][j][t+1]);
					hs[i+1][j].push_back(tt);
				}
			}
		}if(kz==-1){
			cout<<"No"<<'\n';continue;
		}for(int j=0;j<tem.se;j++){
			if(hs[tem.fi][j].size()%3!=0){
				kz=-1;break;
			}for(int t=0;t<hs[tem.fi][j].size();t+=3){
				ll tt=push3(hs[tem.fi][j][t],hs[tem.fi][j][t+1],hs[tem.fi][j][t+2]);
				hs[tem.fi][j+1].push_back(tt);
			}
		}if(kz==-1){
			cout<<"No"<<'\n';continue;
		}if(!hs[tem.fi][tem.se].empty()){
			cout<<"Yes"<<'\n';
			cout<<ans.size()<<'\n'; 
			for(auto o:ans){
				cout<<o.fi.fi<<' '<<o.fi.se<<' '<<o.se.fi;
				if(o.fi.fi==3)cout<<' '<<o.se.se;
				cout<<'\n'; 
			}
		}
	}return 0;
}

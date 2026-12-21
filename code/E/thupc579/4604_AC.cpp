/*
我忘却了所有悲剧，所见皆是奇迹。
*/
#include<bits/stdc++.h>
#include<bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;
/*
cirno /se /se
furina /se /se
yanami /se /se
yamada /se /se
sayaka /se /se
konata /se /se
蓝仙未未 /se /se 
*/
namespace TYX_YNXK{
	#define il inline
	#define vd void
	#define bl bool
	#define ll long long
	#define ull unsigned ll
	#define db double
	#define ldb long db
	#define pii pair<int,int>
	#define fi first
	#define se second
	#define MP make_pair
	#define pb push_back
	#define N 200005
	#define INF 0x3f3f3f3f
	#define DEBUG cerr<<"\tfurina begin:\n"
	#define END cerr<<"\tyanami end.\n"
	int n,m,tag[N];
	vector<pii >ans;string now;
	signed main(){
		ios::sync_with_stdio(false),cin.tie(0);
		cin>>n;
		if(n&1){
			for(int i=1;i<=n/2+1;i++)ans.pb(MP(i,i+n/2-1));
			cout<<(m=ans.size())<<endl;
			for(pii pos:ans)cout<<pos.fi<<' '<<pos.se<<endl;
			cin>>now;
			for(int i=0;i<m;i++){
				if(now[i]-'0'){
					++tag[ans[i].fi],--tag[ans[i].se+1];
				}else{
					++tag[1],--tag[ans[i].fi];
					++tag[ans[i].se+1],--tag[n+1];
				}
			}
			for(int i=1;i<=n;i++)tag[i]+=tag[i-1];
			int mx=-1;
			for(int i=1;i<=n;i++)if(!~mx||tag[i]>tag[mx])mx=i;
			cout<<mx<<endl;
		}else{
			for(int i=1;i<=n/2;i++)ans.pb(MP(i,i+n/2-1));
			cout<<(m=ans.size())<<endl;
			for(pii pos:ans)cout<<pos.fi<<' '<<pos.se<<endl;
			cin>>now;
			for(int i=0;i<m;i++){
				if(now[i]-'0'){
					++tag[ans[i].fi],--tag[ans[i].se+1];
				}else{
					++tag[1],--tag[ans[i].fi];
					++tag[ans[i].se+1],--tag[n+1];
				}
			}
			for(int i=1;i<=n;i++)tag[i]+=tag[i-1];
			int mx=-1;
			for(int i=1;i<=n;i++)if(!~mx||tag[i]>tag[mx])mx=i;
			cout<<mx<<endl;
		}
		return 0;
	}
}signed main(){
//	freopen("Kanon.in","r",stdin);
//	freopen("Kanon.out","w",stdout);
	TYX_YNXK::main();
	return 0;
}/*
y^2=ax^3+bx+c 椭圆曲线保佑
TL: 1.0s
ML: 512MB
*/
/*
 
*/
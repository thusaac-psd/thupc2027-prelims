#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=2e5+5;
ll T,n,a[N],ans[N][3],l,f=0;
map<ll,vector<ll> > mp;
ll dfs(ll s,ll tot){
	if(f) return -1;
	if(mp.count(s)&&!mp[s].empty()){
		ll x=mp[s].back();mp[s].pop_back();
		return x;
	}
	if(s%2&&s%3){f=1;return -1;}
	if(s%2){
		int A=dfs(s/3,tot+1),B=dfs(s/3,tot+1),C=dfs(s/3,tot+1);
		ans[++l][0]=A;ans[l][1]=B;ans[l][2]=C;
		sort(ans[l],ans[l]+3);
		return ans[l][0];
	}
	if(s%3){
		int A=dfs(s/2,tot+1),B=dfs(s/2,tot+1);
		ans[++l][0]=A;ans[l][1]=B;
		sort(ans[l],ans[l]+2);
		return ans[l][0];
	}
	if(s%6==0){
		if(mp.count(s/2)&&!mp[s/2].empty()||!mp.count(s/3)||mp[s/3].empty()){
			int A=dfs(s/2,tot+1),B=dfs(s/2,tot+1);
			ans[++l][0]=A;ans[l][1]=B;
			sort(ans[l],ans[l]+2);
			return ans[l][0];
		}else{
			int A=dfs(s/3,tot+1),B=dfs(s/3,tot+1),C=dfs(s/3,tot+1);
			ans[++l][0]=A;ans[l][1]=B;ans[l][2]=C;
			sort(ans[l],ans[l]+3);
			return ans[l][0];
		}
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin>>T;
	while(T--){
		cin>>n;ll s=0;mp.clear();l=0;f=0;
		for(ll i=1;i<=n;i++) cin>>a[i],mp[a[i]].push_back(i),s+=a[i];
		if(dfs(s,0)==-1||f) cout<<"No\n";
		else{
			cout<<"Yes\n"<<l<<"\n";
			for(ll i=1;i<=l;i++){
				if(ans[i][2])cout<<"3 "<<ans[i][0]<<" "<<ans[i][1]<<" "<<ans[i][2]<<"\n";
				else cout<<"2 "<<ans[i][0]<<" "<<ans[i][1]<<"\n";
			}
		}for(ll i=1;i<=l;i++) ans[i][0]=ans[i][1]=ans[i][2]=0;
	}
	return 0;
}
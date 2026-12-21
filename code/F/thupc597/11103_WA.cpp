#include<bits/stdc++.h>
#define ll long long
#define pll pair<int,int>
using namespace std;
const ll N=5e5+5,mod=998244353;
ll T,n,a[N];
unordered_map<ll,int> cnt,need,split[2];
unordered_map<ll,bool> vis;
inline ll f(ll x){
	while(x%2==0) x/=2;
	while(x%3==0) x/=3;
	return x;
}
struct node{
	ll op,a,b,c;
};
vector<node> ans;
signed main(){
	ios::sync_with_stdio(0),cout.tie(0),cin.tie(0);
	cin>>T;
	dududu:while(T--){
		cin>>n;ll sum=0;
		unordered_map<ll,int> ().swap(cnt);
		unordered_map<ll,int> ().swap(need);
		unordered_map<ll,int> ().swap(split[0]);
		unordered_map<ll,int> ().swap(split[1]);
		unordered_map<ll,bool> ().swap(vis);
		for(int i=1;i<=n;i++) cin>>a[i],sum+=a[i],cnt[a[i]/f(a[i])]++;ll x=f(sum);
		for(int i=1;i<=n;i++) if(f(a[i])!=x){cout<<"No\n";goto dududu;}
		priority_queue<ll> q;q.push(sum/f(sum));need[sum/f(sum)]=1;
		while(q.size()){
			ll u=q.top();
			q.pop();
			if(u==1) break;
			if(vis.count(u)) continue;
			vis[u]=1;
			if(need[u]<cnt[u]){cout<<"No\n";goto dududu;}
			need[u]-=cnt[u];cnt[u]=0;
			vector<pll> t;
			if(u%2==0) t.push_back({u/2,2});
			if(u%3==0) t.push_back({u/3,3});
			for(auto [i,j]:t){
				if(need[i]<cnt[i]){
					ll k=min(need[u],(cnt[i]-need[i]+j-1)/j);
					// cout<<"!"<<i<<" "<<j<<" "<<need[i]<<" "<<cnt[i]<<" "<<need[u]<<" "<<k<<" "<<"\n";
					split[j-2][u]+=k;
					need[i]+=k*j;
					need[u]-=k;
					q.push(i);
				}
			}
			if(need[u]){
				if(u%2==0){
					need[u/2]+=need[u]*2;
					split[0][u]+=need[u];
					q.push(u/2);
				}else{
					need[u/3]+=need[u]*3;
					split[1][u]+=need[u];
					q.push(u/3);
				}
			}
		}
		for(auto [i,j]:cnt) if(j>need[i]){
			// cout<<i<<" "<<j<<"\n";
			cout<<"No\n";goto dududu;
		}
		cout<<"Yes\n";
		multiset<pll> s;
		for(int i=1;i<=n;i++) s.insert({a[i],i});
		while(s.size()>1){
			pll u=*s.begin();
			if(split[0][u.first*2]>0){
				split[0][u.first*2]--;
				ans.push_back({2,0,0,0});
				ans.back().a=s.begin()->second;
				s.erase(s.begin());
				ans.back().b=s.begin()->second;
				s.erase(s.begin());
				s.insert({u.first*2,u.second});
			}else{
				split[1][u.first*3]--;
				ans.push_back({3,0,0,0});
				ans.back().a=s.begin()->second;
				s.erase(s.begin());
				ans.back().b=s.begin()->second;
				s.erase(s.begin());
				ans.back().c=s.begin()->second;
				s.erase(s.begin());
				s.insert({u.first*3,u.second});
			}
		}
		cout<<ans.size()<<"\n";
		for(int i=0;i<ans.size();i++){
			if(ans[i].op==2){
				cout<<"2 "<<ans[i].a<<" "<<ans[i].b<<"\n";
			}else cout<<"3 "<<ans[i].a<<" "<<ans[i].b<<" "<<ans[i].c<<"\n";
		}
		ans.clear();
	}
	return 0;
}
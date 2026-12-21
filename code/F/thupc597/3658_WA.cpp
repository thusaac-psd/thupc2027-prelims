#include<bits/stdc++.h>
#define ll long long
#define pll pair<ll,ll>
using namespace std;
const ll N=5e5+5,mod=998244353;
ll T,n,a[N],cnt;
struct edge{
	ll op,a,b,c;
}ans[N];
struct node{
	ll x,id;
	bool operator<(const node&o)const{
		if(x==o.x) return id<o.id;
		else return x<o.x;
	}
};
signed main(){
	ios::sync_with_stdio(0),cout.tie(0),cin.tie(0);
	cin>>T;
	while(T--){
		cin>>n;cnt=0;
		multiset<node> s;
		for(int i=1;i<=n;i++) cin>>a[i],s.insert({a[i],i});
		while(s.size()>1){
			node u=*(s.begin());ll cc=0,i=0;
			vector<ll> tmp;
			while(s.size() && s.begin()->x==u.x) cc++,tmp.push_back(s.begin()->id),s.erase(s.begin());
			if(tmp.size()==1) break;
			if(tmp.size()%2==1) i=3,s.insert({u.x*3,tmp[0]}),ans[++cnt]={2,tmp[0],tmp[1],tmp[2]};
			for(;i<tmp.size();i+=2) s.insert({u.x*2,tmp[i]}),ans[++cnt]={1,tmp[i],tmp[i+1]};
		}
		if(s.size()==1){
			cout<<"Yes\n";
			for(int i=1;i<=cnt;i++){
				if(ans[i].op==1) cout<<ans[i].op+1<<" "<<ans[i].a<<" "<<ans[i].b<<"\n";
				else cout<<ans[i].op+1<<" "<<ans[i].a<<" "<<ans[i].b<<" "<<ans[i].c<<"\n";
			}
		}else{
			cout<<"No\n";
		}
	}
	return 0;
}
/*
333 和222 3等价吧
*/
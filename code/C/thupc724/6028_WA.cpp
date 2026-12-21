
#include<bits/stdc++.h>
using namespace std;

typedef long long ll;

int n,q,c[100005],cnt[100005],vis[100005];
ll t[100005];

vector<pair<ll,int>> a;

int sum,pos;

void work(){
	while(pos<=sum&&pos<n) sum+=vis[pos++];
}

ll sol(){
	memcpy(vis,cnt,sizeof(int)*(n+1));
	sum = 0,pos = 0;
	ll ans=0;
	work();
	for(auto [cur,id]:a){
		if(sum >= n)
			break;
		if(c[id] < pos)
			continue;
		vis[c[id]]--,sum++,ans=cur;
		work();
	}
	return sum>=n?ans:-1;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> n >> q;
	for(int i = 1;i <= n;i++){
		ll x;
		cin >> x >> t[i];
		c[i]=min(x,(ll)n);
		cnt[c[i]]++;
		if(t[i]>=0) a.push_back({t[i],i});
	}
	sort(a.begin(),a.end());
	cout << sol() <<"\n";
	while(q--){
		int id;
		ll x,y;
		cin >> id >> x >> y;
		cnt[c[id]]--;
		if(t[id] >= 0){
			a.erase(lower_bound(a.begin(),a.end(),make_pair(t[id],id)));
		}
		c[id] = min(x,(ll)n),t[id] = y,cnt[c[id]]++;
		
		cout << sol() <<"\n";
	}
	return 0;
}
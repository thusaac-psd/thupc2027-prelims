#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=2e5+5;
int k,cnt;
ll a[N];
string ans[N];
map<ll,vector<int>>mp;
bool ok(ll x){
	while(x%2==0) x/=2;
	while(x%3==0) x/=3;
	return x==1;
}
void add(int d,int v,vector<int>&cur){
	string s=to_string(d);
	for(int i=0;i<d;i++){
		s+=" "+to_string(cur[k+i]);
	}
	ans[cnt++]=s;
	mp[v*d].push_back(cur[k]);
	k+=d;
}
int main(){
	ios::sync_with_stdio(0); cin.tie(0);
	int t; cin>>t;
	while(t--){
		int n; cin>>n;
		ll V=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			V+=a[i];
		}
		bool ch=1;
		for(int i=1;i<=n;i++){
			if(a[i]<=0||V%a[i]||!ok(V/a[i])) ch=0;
		}
		if(!ch){
			cout << "No\n";
			continue;
		}
		mp.clear();
		for(int i=1;i<=n;i++){
			mp[a[i]].push_back(i);
		}
		cnt=0;
		while(!mp.empty()){
			auto it=mp.begin();
			ll v=it->first;
			vector<int>cur=it->second;
			int c=cur.size();
			if(v==V){
				ch=(c==1);
				break;
			}
			if(c==1){
				ch=0;
				break;
			}
			sort(cur.begin(),cur.end());
			int q=c/6,r=c%6;
			int cp=(r%2==0)?(r/2):(r==1?-1:r==3?0:1);
			int b2=mp.count(2*v)?mp[2*v].size():0;
			int b3=mp.count(3*v)?mp[3*v].size():0;
			int bp=0,bt=0,bs=2e9;
			for(int b=0;b<=q;b++){
				int p=3*(q-b)+cp,t=2*b+(r%2);
				if(p<0||(p&&V%(2*v))||(t&&V%(3*v))) continue;
				int s=10*((b2+p==1)+(b3+t==1))+(p==1)+(t==1);
				if(s<bs||(s==bs&&p>bp)){
					bs=s;
					bp=p;
					bt=t;
				}
			}
			if(bs==2e9){
				ch=0;
				break;
			}
			k=0;
			for(int i=0;i<bp;i++) add(2,v,cur);
			for(int i=0;i<bt;i++) add(3,v,cur);
			mp.erase(it);
		}
		if(!ch||!cnt){
			cout << "No\n";
		}else{
			cout << "Yes\n";
			cout<<cnt<<'\n';
			for(int i=0;i<cnt;i++){
				cout<<ans[i]<<'\n';
			}
		}
	}
	return 0;
}
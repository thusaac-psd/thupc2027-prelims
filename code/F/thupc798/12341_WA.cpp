#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 4e5 + 9;
int n, sum, F, G;
ll d;
ll a[N];
struct node{
	int f, g;
}b[N];
int tot = 0;
set<pair<ll,int>> s;
vector<int> ans[N];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int T; cin >> T;
	while(T--){
		cin >> n;
		for(int i=1; i<=n; ++i)
			cin >> a[i];
		// d = a[1];
		// for(int i=2; i<=n; ++i)
		// 	d = __gcd(d,a[i]);
		for(int i=1; i<=n; ++i)
			//a[i] /= d, 
			s.insert({a[i],i});
		while(1){
			if(s.size()==1){
				cout << "Yes\n";
				cout << tot << endl;
				for(int i=1; i<=tot; ++i){
					cout << ans[i].size() << ' ';
					for(int x:ans[i]) cout << x << ' ';
					cout << endl;
				}
				break;
			}
			ll now = s.begin()->first;
			vector<int> id; id.clear();
			while(s.size() && s.begin()->first==now){
				id.push_back(s.begin()->second);
				s.erase(s.begin());
			}
			int cnt = id.size();
			if(cnt==1){
				cout << "No\n";
				break;
			}
			sort(id.begin(),id.end());
			if(cnt&1){
				ans[++tot].push_back(id[0]);
				ans[tot].push_back(id[1]);
				ans[tot].push_back(id[2]);
				s.insert({now*3,id[0]});
				for(int i=3; i<id.size(); i+=2){
					++tot;
					ans[tot].push_back(id[i]);
					ans[tot].push_back(id[i+1]);
					s.insert({now*2,id[i]});
				}
			}else{
				for(int i=0; i<id.size(); i+=2){
					++tot;
					ans[tot].push_back(id[i]);
					ans[tot].push_back(id[i+1]);
					s.insert({now*2,id[i]});
				}
			}
			id.clear();
		}
		for(int i=1; i<=tot; ++i) ans[i].clear();
		tot = 0; s.clear();
	}
}
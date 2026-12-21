#include<bits/stdc++.h>
#define int long long
#define mem(a) memset(a,0,sizeof(a))
#define fi first
#define se second

using namespace std;

const int N=2e6+5;

long long n,a[N];
priority_queue<pair<int,int>> p;
vector<vector<int>> ans;

void clean(){
	ans.clear();
	while(!p.empty()) p.pop();
	for(int i=0;i<=n+2;i++) a[i]=0;
	n=0;
}

bool get(int o){
	return o>=2||o==0;
}

void solve(){
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i],p.push({-a[i],-i});
	while(p.size()>1){
		int d=p.top().fi;
		vector<int> s;
		while(!p.empty()&&p.top().fi==d) s.push_back(p.top().se),p.pop();
		if(s.size()==1){
			cout<<"No\n";
			return;
		}
		int pp=s.size();
		if(get(pp-5)){
			for(int i=2;i<=pp;i+=2) if((pp-i)%3==0){
				for(int j=2;j<=i;j+=2) p.push({2*d,s[j-1]}),ans.push_back({2,-s[j-1],-s[j-2]});
				for(int j=i+3;j<=pp;j++) p.push({3*d,s[j-1]}),ans.push_back({3,-s[j-1],-s[j-2],-s[j-3]});
				break;
			}
		}
		else{
			for(int i=0;i<=pp;i+=2) if((pp-i)%3==0){
				for(int j=2;j<=i;j+=2) p.push({2*d,s[j-1]}),ans.push_back({2,-s[j-1],-s[j-2]});
				for(int j=i+3;j<=pp;j++) p.push({3*d,s[j-1]}),ans.push_back({3,-s[j-1],-s[j-2],-s[j-3]});
				break;
			}
		}
//		p.push({2*d,s[0]}),ans.push_back({2,-s[0],-s[1]});
	}
	cout<<"Yes\n";
	cout<<ans.size()<<"\n";
	for(auto u:ans){
		for(auto v:u) cout<<v<<" ";
		cout<<"\n";
	}
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	while(t--) solve(),clean();
}

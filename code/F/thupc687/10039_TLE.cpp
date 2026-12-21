#include<bits/stdc++.h>
using namespace std;

#define int long long

signed main(){
	cin.tie(0)->sync_with_stdio(0);
	int T;cin>>T;while(T--){
		int n;cin>>n;
		set<int>v1;
		map<int,set<int> >mp;
		vector<vector<int> >ans;
		for(int i=1,x;i<=n;i++){
			cin>>x;
			mp[x].insert(i);
			if(mp[x].size()<=1u)v1.insert(x);
			else v1.erase(x);
		}
		while(mp.size()>1u||mp.begin()->second.size()>1u){
			const pair<int,set<int> >&p=*mp.begin();
			int x=p.first,y=(int)p.second.size();
			if(y<=1){
				cout<<"No\n";
				goto End;
			}
			if(y==2){
				int u=*p.second.begin(),v=*next(p.second.begin());
				mp[2*x].insert(u);
				ans.push_back({u,v});
				if(mp[2*x].size()<=1u)v1.insert(2*x);
				else v1.erase(2*x);
				mp.erase(mp.begin());
			}else if(y==3){
				int u=*p.second.begin(),v=*next(p.second.begin()),w=*next(next(p.second.begin()));
				mp[3*x].insert(u);
				ans.push_back({u,v,w});
				if(mp[3*x].size()<=1u)v1.insert(3*x);
				else v1.erase(3*x);
				mp.erase(mp.begin());
			}else if(y==4){
				int u=*p.second.begin(),v=*next(p.second.begin());
				mp[2*x].insert(u);
				ans.push_back({u,v});
				if(mp[2*x].size()<=1u)v1.insert(2*x);
				else v1.erase(2*x);
				mp.begin()->second.erase(mp.begin()->second.begin());
				mp.begin()->second.erase(mp.begin()->second.begin());
			}else{
				if(v1.find(3*x)!=v1.end()){
					int u=*p.second.begin(),v=*next(p.second.begin()),w=*next(next(p.second.begin()));
					mp[3*x].insert(u);
					ans.push_back({u,v,w});
					if(mp[3*x].size()<=1u)v1.insert(3*x);
					else v1.erase(3*x);
					mp.begin()->second.erase(mp.begin()->second.begin());
					mp.begin()->second.erase(mp.begin()->second.begin());
					mp.begin()->second.erase(mp.begin()->second.begin());
				}else if(v1.find(2*x)!=v1.end()){
					int u=*p.second.begin(),v=*next(p.second.begin());
					mp[2*x].insert(u);
					ans.push_back({u,v});
					if(mp[2*x].size()<=1u)v1.insert(2*x);
					else v1.erase(2*x);
					mp.begin()->second.erase(mp.begin()->second.begin());
					mp.begin()->second.erase(mp.begin()->second.begin());
				}else if(y&1){
					int u=*p.second.begin(),v=*next(p.second.begin()),w=*next(next(p.second.begin()));
					mp[3*x].insert(u);
					ans.push_back({u,v,w});
					if(mp[3*x].size()<=1u)v1.insert(3*x);
					else v1.erase(3*x);
					mp.begin()->second.erase(mp.begin()->second.begin());
					mp.begin()->second.erase(mp.begin()->second.begin());
					mp.begin()->second.erase(mp.begin()->second.begin());
				}else{
					int u=*p.second.begin(),v=*next(p.second.begin());
					mp[2*x].insert(u);
					ans.push_back({u,v});
					if(mp[2*x].size()<=1u)v1.insert(2*x);
					else v1.erase(2*x);
					mp.begin()->second.erase(mp.begin()->second.begin());
					mp.begin()->second.erase(mp.begin()->second.begin());
				}
			}
		}
		cout<<"Yes\n"<<ans.size()<<'\n';
		for(vector<int>p:ans){
			cout<<p.size();
			for(int x:p)cout<<' '<<x;
			cout<<'\n';
		}
		End:;
	}
}
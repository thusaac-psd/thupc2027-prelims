#include<bits/stdc++.h>
using namespace std;

#define int long long

struct node{
	mutable priority_queue<int,vector<int>,greater<int> >s;
	size_t size()const{return s.size();}
	void insert(int x)const{
		s.push(x);
	}
	int get()const{
		int x=s.top();s.pop();
		return x;
	}
};

signed main(){
	cin.tie(0)->sync_with_stdio(0);
	int T;cin>>T;while(T--){
		int n;cin>>n;
		map<int,node>mp;
		vector<vector<int> >ans;
		for(int i=1,x;i<=n;i++){
			cin>>x;
			mp[x].insert(i);
		}
		while(mp.size()>1u||mp.begin()->second.size()>1u){
			int x=mp.begin()->first,y=(int)mp.begin()->second.size();
			if(y<=1){
				cout<<"No\n";
				goto End;
			}
			if(y==2){
				int u=mp.begin()->second.get(),v=mp.begin()->second.get();
				mp[2*x].insert(u);
				ans.push_back({u,v});
				mp.erase(mp.begin());
			}else if(y==3){
				int u=mp.begin()->second.get(),v=mp.begin()->second.get(),w=mp.begin()->second.get();
				mp[3*x].insert(u);
				ans.push_back({u,v,w});
				mp.erase(mp.begin());
			}else if(y==4){
				int u=mp.begin()->second.get(),v=mp.begin()->second.get();
				mp[2*x].insert(u);
				ans.push_back({u,v});
			}else{
				if(mp.find(3*x)!=mp.end()&&mp[3*x].size()==1u){
					int u=mp.begin()->second.get(),v=mp.begin()->second.get(),w=mp.begin()->second.get();
					mp[3*x].insert(u);
					ans.push_back({u,v,w});
				}else if(mp.find(2*x)!=mp.end()&&mp[2*x].size()==1u){
					int u=mp.begin()->second.get(),v=mp.begin()->second.get();
					mp[2*x].insert(u);
					ans.push_back({u,v});
				}else if(y&1){
					int u=mp.begin()->second.get(),v=mp.begin()->second.get(),w=mp.begin()->second.get();
					mp[3*x].insert(u);
					ans.push_back({u,v,w});
				}else{
					int u=mp.begin()->second.get(),v=mp.begin()->second.get();
					mp[2*x].insert(u);
					ans.push_back({u,v});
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
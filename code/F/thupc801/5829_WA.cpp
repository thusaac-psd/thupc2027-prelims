#include<bits/stdc++.h>
using namespace std;

int main() 
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--)
	{
		int n;
		cin>>n;
		map<long long,vector<int>>mp;
		for(int i=1;i<=n;i++)
		{
			long long a;
			cin>>a;
			mp[a].push_back(i);
		}
		vector<pair<int,vector<int>>>ans;
		bool ok=true;
		while(1)
		{
			if(mp.size()==1&&mp.begin()->second.size()==1) 
			{
				break;
			}
			if(mp.empty()) 
			{
				ok=false;
				break;
			}
			auto it=mp.begin();
			long long x=it->first;
			vector<int>vec=it->second;
			mp.erase(it);
			int c=vec.size();
			if(c==1) 
			{
				ok=false;
				break;
			}
			if(c%2==1) 
			{
				int u=vec[0],v=vec[1],w=vec[2];
				ans.push_back({3,{u,v,w}});
				mp[3*x].push_back(min(min(u,v),w));
				for(int i=3;i<c;i+=2) 
				{
					int u=vec[i],v=vec[i+1];
					ans.push_back({2,{u,v}});
					mp[2*x].push_back(min(u,v));
				}
			} 
			else 
			{
				for(int i=0;i<c;i+=2) 
				{
					int u=vec[i],v=vec[i+1];
					ans.push_back({2,{u,v}});
					mp[2*x].push_back(min(u,v));
				}
			}
		}
		if(ok==1) 
		{
			cout<<"Yes"<<"\n";
			cout<<ans.size()<<"\n";
			for(int i=0;i<ans.size();i++) 
			{
				sort(ans[i].second.begin(),ans[i].second.end());
				cout<<ans[i].first;
				for(int j=0;j<ans[i].second.size();j++) 
				{
					cout<<" "<<ans[i].second[j];
				}
				cout<<"\n";
			}
		} 
		else 
		{
			cout<<"No"<<"\n";
		}
	}
	return 0;
}
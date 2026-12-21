#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
map<int,vector<int> >mp;
vector<int>ans[N];
int n;vector<int>tmp;
void sol()
{
	cin>>n;int sz=0;mp.clear();
	for(int i=1;i<=n;++i)
	{
		int x;cin>>x;
		mp[x].push_back(i);
		ans[i].clear();
	}
	//cout<<mp.size()<<endl;
	while(mp.size()>1||mp.begin()->second.size()>1)
	{
		auto it=mp.begin();tmp=it->second;
		int v=it->first,siz=tmp.size();
		if(siz==1){cout<<"No\n";return;}
		//cout<<v<<' '<<siz<<endl;
		if(siz%2==0)
		{
			for(int i=1;i<=siz/2;++i)
			{
				int pos1=tmp.back();tmp.pop_back();
				int pos2=tmp.back();tmp.pop_back();
				sz++;ans[sz].push_back(min(pos1,pos2));
				ans[sz].push_back(max(pos1,pos2));
				mp[v*2].push_back(min(pos1,pos2));
			}
		}
		else
		{
			int yy=siz/3;
			if(yy%2==0)yy--;
			for(int i=1;i<=yy;++i)
			{
				int pos1=tmp.back();tmp.pop_back();
				int pos2=tmp.back();tmp.pop_back();
				int pos3=tmp.back();tmp.pop_back();
				sz++;
				ans[sz].push_back(min(pos1,min(pos2,pos3)));
				ans[sz].push_back(pos1+pos2+pos3-min(pos1,min(pos2,pos3))-max(pos1,max(pos2,pos3)));
				ans[sz].push_back(max(pos1,max(pos2,pos3)));
				mp[v*3].push_back(min(pos1,min(pos2,pos3)));
			}
			for(int i=1;i<=(siz-3*yy)/2;++i)
			{
				int pos1=tmp.back();tmp.pop_back();
				int pos2=tmp.back();tmp.pop_back();
				sz++;ans[sz].push_back(min(pos1,pos2));
				ans[sz].push_back(max(pos1,pos2));
				mp[v*2].push_back(min(pos1,pos2));
			}
		}
		mp.erase(it);
	}
	cout<<"Yes\n";
	cout<<sz<<"\n";
	for(int i=1;i<=sz;++i)
	{
		cout<<ans[i].size()<<' ';
		for(auto x:ans[i])cout<<x<<' ';
		cout<<"\n";
	}
	return;
}
signed main()
{
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	cin.tie(0);cout.tie(0);
	int _;cin>>_;
	while(_--)sol();
	return 0;
}


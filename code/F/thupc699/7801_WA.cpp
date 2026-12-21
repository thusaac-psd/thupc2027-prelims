#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e5+10;
ll t,n,a[N];
map<ll,ll> mp;
vector<ll> f[N];
int main()
{
 	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
 	cin>>t;
 	while(t--)
 	{
 		cin>>n;
 		mp.clear();
 		priority_queue<pair<ll,ll>,vector<pair<ll,ll> >,greater<pair<ll,ll> > >p;
 		for(ll i=1;i<=n;i++)
		{
		 	cin>>a[i];
		 	mp[a[i]]++;
		 	p.push(make_pair(a[i],i));
		}
		ll len=0,flag=1;
		for(ll i=1;i<=n;i++)
		{
			f[i].clear(); 
		}
		while(p.size()>1) 
		{
			auto k=p.top();
			p.pop();
			if(mp[k.first]==1)
			{
				flag=0;
				break;
			}
			if(mp[k.first]%3==0)
			{
				auto k2=p.top();
				p.pop();
				auto k3=p.top();
				p.pop();
				len++;
				f[len].push_back(3);
				f[len].push_back(k.second);
				f[len].push_back(k2.second);
				f[len].push_back(k3.second);
				p.push(make_pair(k.first*3,k.second));
				mp[k.first]-=3;
				mp[k.first*3]++;
			}
			else if(mp[k.first]%2==0)
			{
				auto k2=p.top();
				p.pop();
				len++;
				f[len].push_back(2);
				f[len].push_back(k.second);
				f[len].push_back(k2.second);
				p.push(make_pair(k.first*2,k.second));
				mp[k.first]-=2;
				mp[k.first*2]++;
			}
			else
			{
				auto k2=p.top();
				p.pop();
				auto k3=p.top();
				p.pop();
				len++;
				f[len].push_back(3);
				f[len].push_back(k.second);
				f[len].push_back(k2.second);
				f[len].push_back(k3.second);
				p.push(make_pair(k.first*3,k.second));
				mp[k.first]-=3;
				mp[k.first*3]++;
			}
		}
		if(flag==0)
		{
			cout<<"No\n";
		}
		else
		{
			cout<<"Yes\n"<<len<<"\n";
			for(ll i=1;i<=len;i++)
			{
				for(ll j=0;j<f[i].size();j++)
				{
					cout<<f[i][j]<<" ";
				}
				cout<<"\n";
			}
		} 
	}
	return 0;
}
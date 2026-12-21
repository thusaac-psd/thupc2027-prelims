#include<bits/stdc++.h>
using namespace std;
const int N=1e6+9;
int n;
vector<pair<int,int> >vc;
string s;
int L,R;
int v[N];
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n;
	if(n==2)
	{
		cout<<1<<'\n'<<2<<' '<<2<<'\n';
		cout.flush();
		int p;
		cin>>p;
		cout<<p+1<<'\n';
		return 0;
	}
	vc.push_back({2,3});
	for(int r=5,l=3;r;r+=2)
	{
		if(r>n)
		{
			r=n;
			vc.push_back({l,r});
			break;
		}
		vc.push_back({l,r});
		l=r;
	}
	cout<<vc.size()<<'\n';
	for(auto u:vc)
	cout<<u.first<<' '<<u.second<<'\n';
	cout.flush();
	cin>>s;
	int now=0;
	for(auto u:vc)
	{
		int p=s[now]-'0';
		if(p)
		{
			for(int i=u.first;i<=u.second;i++)
			v[i]++;
		}
		else
		{
			for(int i=u.first;i<=u.second;i++)
			v[i]--;
		}
		now++;
	}
	int p=1;
	for(int i=1;i<=n;i++)
	if(v[i]>v[p])
	p=i;
	cout<<p<<'\n';
	return 0;
}
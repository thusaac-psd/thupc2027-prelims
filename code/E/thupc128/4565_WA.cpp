#include<bits/stdc++.h>
using namespace std;
const int N=1e6+9;
int n;
vector<pair<int,int> >vc;
string s;
void solve(int l,int r)
{
	if(l==r||r==l+1)
	return ;
	int mid=(l+r)/2;
	int lmid=(l+mid+1)/2;
	int rmid=(mid+1+r)/2;
	vc.push_back({lmid,rmid});
	solve(l,mid);
	solve(mid+1,r);
}
int L,R;
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n;
	L=1,R=n;
	vc.push_back({1,(1+n)/2});
	solve(1,n);
	cout<<vc.size()<<'\n';
	for(auto u:vc)
	{
		cout<<u.first<<' '<<u.second<<'\n';
	}
	cout.flush();
	cin>>s;
	int now=0;
	for(auto u:vc)
	{
		int p=s[now]-'0';
		if(p)
		{
			L=max(L,u.first);
			R=min(R,u.second);
		}
		else
		{
			if(R>u.second)
			{
				L=max(L,u.second+1);
			}
			else
			{
				R=min(R,u.first-1);
			}
		}
		now++;
	}
	cout<<L<<'\n';
	return 0;
}
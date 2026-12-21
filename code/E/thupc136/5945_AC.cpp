#include<bits/stdc++.h>
using namespace std;
#define int long long
void solve(int l,int r);
int n,ansl[2000005],ansr[2000005],vis[2000005],cnt;
map<pair<int,int>,int>mp;
void add(int l,int r)
{
	if(mp.count({l,r}))
	return;
	mp[{l,r}]=1;
	cnt++;
	ansl[cnt]=l;
	ansr[cnt]=r;
}
void solve(int l,int r)
{
	if(l==r)
	return;
	for(int i=(n+1)/2;i>=2;i--)
	add(i,n-i+1);
	add(1,n/2);
}
signed main()
{
	cin>>n;
	solve(1,n);
	cout<<cnt<<endl;
	for(int i=1;i<=cnt;i++)
	cout<<ansl[i]<<" "<<ansr[i]<<endl;
	for(int i=1;i<=cnt;i++)
	{
		char x;
		cin>>x;
		if(x=='1')
		{
			vis[ansl[i]]++;
			vis[ansr[i]+1]--;
		} 
		else
		{
			vis[1]++;
			vis[ansl[i]]--;
			vis[ansr[i]+1]++;
		}
	}
	for(int i=1;i<=n;i++)
	vis[i]+=vis[i-1];
	for(int i=1;i<=n;i++)
	if(vis[i]==cnt)
	cout<<i<<endl;
}
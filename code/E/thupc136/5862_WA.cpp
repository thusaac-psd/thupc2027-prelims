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
void solve2(int l,int k,int r)
{
//	cout<<l<<" "<<k<<" "<<r<<endl;
	if(l+1>=r)
	return;
	add((l+k+1)/2,(r+k+1)/2);
	int mid1=(l+k+1)/2-1;
	int mid2=(r+k+1)/2+1;
	if((l+mid1)/2!=1||(r+mid2)/2!=n)
	add((l+mid1)/2,(r+mid2)/2);	
	solve2((l+k+1)/2,(l+r)/2,(r+k+1)/2);
}
void solve(int l,int r)
{
	if(l>=r)
	return;
	if(l+1==r)
	{
		add(l,l);
		return;
	}
	add(l,(l+r)/2);
	solve2(l,(l+r)/2,r);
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
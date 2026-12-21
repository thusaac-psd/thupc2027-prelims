#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,ansl[2000005],ansr[2000005],vis[2000005],cnt;
void add(int l,int r)
{
	cnt++;
	ansl[cnt]=l;
	ansr[cnt]=r;
}
void solve2(int l,int k,int r)
{
	if(l+1>=r)
	return;
	if((l+k+1)/2>=1)
	add((l+k+1)/2,(r+k)/2);
	solve2(l,(l+k)/2,k);
	solve2(k+1,(r+k)/2,r);
}
void solve(int l,int r)
{
	if(l==r)
	return;
	if(l+1==r)
	{
		add(l,l);
		return;
	}
	int k1=n/4,k2=3*n/4;//[1,k1],(k1,k2],(k2,n]
	if(k1+1<=k2)
	add(k1+1,k2);
	
	if((k1+1)/2>=1)
	add((k1+1)/2,(k2+n)/2);
	
	solve2(1,(k1-1)/2,k1);
	solve2(k2+1,(k2+n)/2,n);
	
	if(1<=n/2)
	add(1,n/2);
	
	solve2(k1+1,n/2,k2);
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
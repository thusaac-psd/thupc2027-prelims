#include<bits/stdc++.h>
#define int long long
#pragma GCC optimize("Ofast")
using namespace std;
int n;
int a[300005];
void test()
{
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		char c;
		cin>>c;
		a[i]=c-'0';
	}
	int num=0;
	for(int i=1;i<=n;i++)
		num+=a[i];
	if(!a[n-1]&&!a[n]&&num<=n/2)
	{
		cout<<2*num<<"\n";
		for(int i=1;i<=n;i++)
			if(a[i])
				cout<<i+1<<" "<<i+2<<" ";
		cout<<"\n";
		return;
	}
	if(!a[1]&&!a[2]&&num<=n/2)
	{
		cout<<2*num<<"\n";
		for(int i=n;i>=1;i--)
			if(a[i])
				cout<<i-1<<" "<<i-2<<" ";
		cout<<"\n";
		return;
	}
	a[0]=a[n+1]=0;
	int p=-1;
	if(a[1]==a[2])
		p=0;
	if(a[n-1]==a[n])
		p=n-1;
	for(int i=1;i<=n-2;i++)
		if(a[i]==a[i+1]&&a[i+1]==a[i+2])
			p=i;
	if(p<0)
	{
		cout<<"-1\n";
		return;
	}
	vector<int> ans;
	if(!p&&!a[1])
		ans.push_back(1),a[1]^=1,a[2]^=1,p=1;
	else if(p==n-1&&!a[n-1])
		ans.push_back(n),a[n-1]^=1,a[n]^=1,p=n-2;
	if(a[p])
		ans.push_back(p+1),a[p]^=1,a[p+1]^=1,a[p+2]^=1;
	int cur=0;
	for(int i=p-1;i>=1;i--)
	{
		if(!a[i])
			continue;
		int j=i;
		while(a[j]) j--;
		j++;
		if((i-j+1)%3==1)
			ans.push_back(i+2),a[i+1]^=1,a[i+2]^=1,a[p+2-cur]^=1,cur++,i+=2;
		else if((i-j+1)%3==2)
			ans.push_back(p+1-cur),a[i+1]^=1,a[p+1-cur]^=1,a[p+2-cur]^=1,cur+=2,i++;
		while(i>=j)
			ans.push_back(i-1),a[i-2]^=1,a[i-1]^=1,a[i]^=1,i-=3;
		while(cur>=3)
			ans.push_back(p+4-cur),a[p+3-cur]^=1,a[p+4-cur]^=1,a[p+5-cur]^=1,cur-=3;
	}
	if(cur==2)
	{
		ans.push_back(p-1),a[p-2]^=1,a[p-1]^=1,a[p]^=1;
		ans.push_back(p+1),a[p]^=1,a[p+1]^=1,a[p+2]^=1;
		p-=2;
	}
	else if(cur==1)
	{
		ans.push_back(p),a[p]^=1,a[p+1]^=1;
		ans.push_back(p+1),a[p]^=1,a[p+1]^=1,a[p+2]^=1;
		cur=0;
	}
	for(int i=p+3;i<=n;i++)
	{
		if(!a[i])
			continue;
		int j=i;
		while(a[j]) j++;
		j--;
		if((j-i+1)%3==1)
			ans.push_back(i-2),a[p+cur]^=1,a[i-2]^=1,a[i-1]^=1,cur++,i-=2;
		else if((j-i+1)%3==2)
			ans.push_back(p+cur+1),a[p+cur]^=1,a[p+cur+1]^=1,a[i-1]^=1,cur+=2,i--;
		while(i<=j)
			ans.push_back(i+1),a[i]^=1,a[i+1]^=1,a[i+2]^=1,i+=3;
		while(cur>=3)
			ans.push_back(p+cur-2),a[p+cur-3]^=1,a[p+cur-2]^=1,a[p+cur-1]^=1,cur-=3;
	}
	if(cur==2)
	{
		ans.push_back(p+2),a[p+2]^=1,a[p+3]^=1;
		ans.push_back(p+2),a[p+1]^=1,a[p+2]^=1,a[p+3]^=1;
		ans.push_back(p+1),a[p+1]^=1,a[p+2]^=1;
		ans.push_back(p+1),a[p]^=1,a[p+1]^=1,a[p+2]^=1;
	}
	else if(cur==1)
	{
		ans.push_back(p+1),a[p+1]^=1,a[p+2]^=1;
		ans.push_back(p+1),a[p]^=1,a[p+1]^=1,a[p+2]^=1;
	}
	reverse(ans.begin(),ans.end());
	cout<<ans.size()<<"\n";
	for(int x:ans)
		cout<<x<<" ";
	cout<<"\n";
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	for(int i=1;i<=t;i++)
		test();
}
#include<bits/stdc++.h>
using namespace std;
#define int long long
int rd()
{
	int x;cin>>x;return x;
}
#define pii pair<int,int>
#define a first
#define b second
signed main()
{
	int n=rd();
	int m=(n+1)/2;
	cout<<m<<endl;
	for(int i=0;i<m;i++)cout<<i+1<<' '<<i+m<<'\n';
	cout<<flush;
	string s;cin>>s;
	int res=m*2;
	if(s[0]=='1')
	{
		res=0;while(res<m&&s[res]=='1')res++;
	}
	if(s[m-1]=='1')
	{
		res=m-1;while(res!=-1&&s[res]=='1')res--;
		res+=m+1;
	}
	cout<<res<<endl;
}

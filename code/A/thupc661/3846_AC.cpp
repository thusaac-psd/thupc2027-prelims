#include <bits/stdc++.h>
using namespace std;
const int N=27;
int cnt1[N],cnt2[N];
string s,t;
int T;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--)
	{
		cin>>s>>t;
		bool f=0;
		int n=s.length(),m=t.length();
		memset(cnt1,0,sizeof(cnt1));
		memset(cnt2,0,sizeof(cnt2));
		for(int i=0;i<n;++i)
		{
			cnt1[s[i]-'a']++;
		}
		for(int i=0;i<m;++i)
		{
			cnt2[t[i]-'a']++;
		}
		for(int i=0;i<=25;++i)
		{
			if((cnt1[i]-cnt2[i])%2!=0)
			{
				cout<<0;
				f=1;
				break;
			}
		}
		if(f==0)
			cout<<1;
	}
	
	
	return 0;
	
}
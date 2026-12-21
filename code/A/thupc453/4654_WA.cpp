#include <bits/stdc++.h>

using namespace std;

#define endl '\n'

#define TRACE 1
#define tcout TRACE && cout

#define fst ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

#define int long long

const int P = 998244353;
const int Base = 3221225477;
const int INF = 0x3f3f3f3f3f3f3f3f;

const int N = 1e6 + 10, M = 2e6 + 10;
int aa[27];
int bb[27];
signed main()
{
    int t;
	cin>>t;
	while(t--)
	{
		string a,b;
		cin>>a>>b;
		for(int i=0;i<26;i++)
		{
			aa[i]=0;
			bb[i]=0;
		}
		int len1 =a.size();
		int len2 =b.size();
		for(int i=0;i<len1;i++)
		{
			aa[a[i]-'a']++;
		}
		for(int i=0;i<len2;i++)
		{
			bb[b[i]-'a']++;
		}
		if(len1%2!=len2%2)
		{
			cout<<0;
			continue;
		}
		sort(a.begin(),a.end());
		sort(b.begin(),b.end());
		if(a==b)
		{
			cout<<1;
			continue;
		}else{
			string s1;
			string s2;
			for(int i=0;i<len1;i++)
			{
				if(aa[i]%2==1)
				{
					s1+='a'+i;
				}
			}
			for(int i=0;i<len2;i++)
			{
				if(bb[i]%2==1)
				{
					s2+='a'+i;
				}
			}
			if(s1==s2)
			{
				cout<<1;
			}else{
				cout<<0;
			}
		}
	}
	return 0;
}

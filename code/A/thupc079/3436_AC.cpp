#include<bits/stdc++.h> 
using namespace std;
const int N=1e6+6;
char s[N],t[N];
int n,m;
int cnt[30];
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int o;
	cin>>o;
	while(o--)
	{
		cin>>s>>t;
		n=strlen(s),m=strlen(t);
		for(int i=1;i<=26;i++)cnt[i]=0;
		for(int i=0;i<n;i++)
			cnt[s[i]-'a'+1]++;
		for(int i=0;i<m;i++)
			cnt[t[i]-'a'+1]++;
		bool flag=true;
		for(int i=1;i<=26;i++)
			if(cnt[i]&1)
				flag=false;
		if(flag)cout<<1;
		else cout<<0;
	}
	return 0;
}
#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,cnta[30],cntb[30];
string a,b,ans; 
signed main()
{
	cin>>t;
	while(t--)
	{
		cin>>a>>b;
		int lena=a.size(),lenb=b.size();
		int fa=0,fb=0;
		for(int i=0;i<lena;i++) fa^=(1<<(a[i]-'a'));
		for(int i=0;i<lenb;i++) fb^=(1<<(b[i]-'a'));
		if(fa==fb) ans+="1";
		else ans+="0";
	}
	cout<<ans;
	return 0;
}
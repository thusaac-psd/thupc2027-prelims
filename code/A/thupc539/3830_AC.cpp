#include<bits/stdc++.h>
using namespace std;

int T;
string a,b;
int tonga[100],tongb[100];

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--)
	{
		cin>>a>>b;
		memset(tonga,0,sizeof(tonga));
		memset(tongb,0,sizeof(tongb));
		for(int i=0;i<a.size();i++)
		{
			tonga[a[i]-'a']++;
		}
		for(int i=0;i<b.size();i++)
		{
			tongb[b[i]-'a']++;
		}
		int f=1;
		for(int i=0;i<26;i++)
		{
			if(abs(tonga[i]-tongb[i])%2==1)f=0;
		}
		cout<<f;
	}
	
	
	return 0;
}
#include<iostream>
#include<string>
#define zym my_best_friend
using namespace std;
bool flaga[26],flagb[26];
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	while(t--)
	{
		string a,b;
		cin>>a>>b;
		for(int i=0;i<a.size();i++)flaga[a[i]-'a']^=1;
		for(int i=0;i<b.size();i++)flagb[b[i]-'a']^=1;
		bool flag=1;
		for(int i=0;i<26;i++)
		{
			if(flaga[i]!=flagb[i])flag=0;
			flaga[i]=flagb[i]=0;
		}
		if(flag)cout<<1;
		else cout<<0;
	}
	return 0;
}
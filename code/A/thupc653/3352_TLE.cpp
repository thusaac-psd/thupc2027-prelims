#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
int T,i,fl,a[N],b[N];
string s1,s2;
int main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--)
	{
		cin>>s1>>s2;
		memset(a,0,sizeof(a));
		memset(b,0,sizeof(b));
		for(auto x:s1)a[x-'a']++;
		for(auto x:s2)b[x-'a']++;
		fl=1;
		for(i=0;i<26;i++)
		{
			if(a[i]%2!=b[i]%2)
			{
				fl=0;
				break;
			}
		}
		cout<<fl;
	}
} 
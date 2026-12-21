#include<bits/stdc++.h>
using namespace std;
int t1[30],t2[30];
int main()
{
	int t;
	cin>>t;
	string x,y;
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	while(t--)
	{
		cin>>x>>y;
		for(int i=1;i<=26;i++)t1[i]=t2[i]=0;
		for(char c:x)t1[int(c-'a')+1]++;
		for(char c:y)t2[int(c-'a')+1]++;
		bool f=1;
		for(int i=1;i<=26;i++)
		{
			if(abs(t1[i]-t2[i])%2!=0)
			{
				f=0;
				break;
			}
		
		}
		if(f)cout<<"1";
		else cout<<"0";
	}
    return 0;
} 
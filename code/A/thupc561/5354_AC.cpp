#include<bits/stdc++.h>
#define int long long
using namespace std;
int cnt[2][26];
string s[2];
int n[2],m;

void solve()
{
	memset(cnt,0,sizeof cnt);
	cin>>s[0]>>s[1];
    n[0]=s[0].size(),n[1]=s[1].size();
    if((abs(n[1]-n[0]))&1)
    {
    	cout<<"0";
    	return;
	}
	
	for(int i=0;i<2;i++)
	{
		s[i]=" "+s[i];
		for(int j=1;j<=n[i];j++)
		{
			cnt[i][s[i][j]-'a']++;
		}
	}
	for(int i=0;i<26;i++)
	{
		if((cnt[0][i]&1)||(cnt[1][i]&1))
		{
			if((cnt[0][i]&1)+(cnt[1][i]&1)==1)
			{
				cout<<"0";
				return;
			}
		}
	}
	cout<<"1";
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
   	int t;
   	cin>>t;
   	while(t--)
   	{
   		solve();
	}
    
    
    return 0;
}
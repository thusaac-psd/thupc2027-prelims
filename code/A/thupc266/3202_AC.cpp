#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define int long long
const int N=1e6+10;
int cnt[30]; 
string s,r; 
void run()
{
	memset(cnt,0,sizeof(cnt));
	cin>>s>>r;
	for(char c:s)cnt[c-'a']^=1;
	for(char c:r)cnt[c-'a']^=1;
	for(int i=0;i<26;i++)if(cnt[i])
	{
		cout<<"0";
		return;
	}
	cout<<"1";
	return;
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(NULL);cout.tie(NULL);
	int t;
	cin>>t;
	while(t--)run();
	return 0; 
} 
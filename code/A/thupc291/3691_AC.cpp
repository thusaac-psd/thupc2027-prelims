#include <iostream>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;
int T,n,k,a[2000005];
string s,t;
void solve()
{
	cin >> s >> t;
	sort(s.begin(),s.end());
	for(int i = 'a';i <= 'z';i ++)a[i] = 0;
	for(int i = 0;i < s.size();i ++)a[s[i]] ++;
	for(int i = 0;i < t.size();i ++)a[t[i]] --;
	for(int i = 'a';i <= 'z';i ++)
	{
		if(a[i] % 2)
		{
			cout << "0";
			return ;
		}
	}
	cout << "1";
}
signed main()
{
	//ios::sync_with_stdio(0);
	//cin.tie(0),cout.tie(0);
	cin >> T;
	while(T --)solve();
}/*
aabcc
aaabbcc*/
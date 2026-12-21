#include<bits/stdc++.h>
#define int long long
using namespace std;
string ans="";
int dl(string s)
{
    int ret=0;
    for(auto c:s)ret^=(1<<(c-'a'));
    return ret;
}
void solve()
{
    string a,b;
    cin>>a>>b;
    if(dl(a)==dl(b))ans=ans+'1';
    else ans=ans+'0';
    return;
}
signed main()
{
	cin.tie(0);cout.tie(0);
	int _;cin>>_;
	while(_--)solve();
    cout<<ans<<"\n";
	return 0;
}


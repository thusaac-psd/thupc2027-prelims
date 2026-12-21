#include<bits/stdc++.h>
#define int long long
using namespace std;
int n;
string s;
vector<int>ans;
void go_though()
{
	for(int i=3;i<=n;i++)
	{
		if(!s[i]) continue;
		s[i]=0,ans.push_back(i-2),ans.push_back(i-1);
	}
	return;
}
void output()
{
	reverse(ans.begin(),ans.end());
	cout<<ans.size()<<"\n";
	for(int x:ans) cout<<x<<" ";
	cout<<"\n";
	return;
}
void solve()
{
	cin>>n>>s;
	s=" "+s;
	for(int i=1;i<=n;i++) s[i]-='0';
	if(n==1)
	{
		if(s[1]) cout<<"1\n1\n";
		else cout<<"0\n";
		return;
	}
	ans.clear();
	if(s[1]==s[2])
	{
		if(s[1]) s[1]=s[2]=0,ans.push_back(1);
		go_though(),output();
		return;
	}
	int id=0;
	for(int i=1;i<=n-2;i++) if(s[i]==s[i+1]&&s[i+1]==s[i+2]) id=i;
	if(!id&&s[n-1]==s[n])
	{
		s[n]^=1,s[n-1]^=1,ans.push_back(n);
		id=n-2;
	}
	if(!id) return cout<<"-1\n",void();
	if(s[id]) s[id]=s[id+1]=s[id+2]=0,ans.push_back(id+1);
	for(int i=id;i>=2;i--) if(s[i-1]) s[i-1]=0,s[i+2]=1,ans.push_back(i+1),ans.push_back(i);
	go_though(),output();
	return;
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t=1;
	cin>>t;
	while(t--) solve();
	return 0;
}
//00000
//01110
//00010
//00100
//01000
//01111
//01100
/*
s->t
不管无解 
caozuo1
...000...->...111...
...111...->...000...
caozuo2
0000...000...00->0010...010...00
rev
caozuo3
...100->...111 变成2！！！
rev 
110...->000...

我们钦定只有肯能是这些
caozuo1.1
...1000...->...1111...->...0001... 左移

现在满足 前缀=0

000...0001->000...0111->000...0000
做完了！
那么如果不能移到最前面就无解

s1,s2!=1&!(si=si+1=si+2)&!(sn-1=sn) 
*/
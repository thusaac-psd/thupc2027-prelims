#include<bits/stdc++.h>
#define int long long
#define fir first
#define sec second
using namespace std;
pair<int,int> ans[100005];
signed main()
{
	int n,cnt=0;
	cin>>n;
	ans[++cnt].fir=1,ans[cnt].sec=n/2;
	for(int i=1;i<=20;i++)
		for(int j=(1<<(i-1))+1;j+(1<<i)-1<=n;j+=(1<<(i+1)))
			ans[++cnt].fir=j,ans[cnt].sec=j+(1<<i)-1;
	cout<<cnt<<endl;
	for(int i=1;i<=cnt;i++) cout<<ans[i].fir<<" "<<ans[i].sec<<endl;
	int l=1,r=n;
	string s;
	cin>>s;
	if(s[0]=='0') l=n/2+1;
	else r=n/2;
	for(int i=s.length()-1;i>=1;i--)
	{
		int j=i+1;
		if(ans[j].fir>r||ans[j].sec<l) continue;
		if(s[i]=='1')
		{
			if(ans[j].fir<=r&&ans[j].sec>=r) l=ans[j].fir;
			else r=ans[j].sec;
		}
		else
		{
			if(ans[j].fir<=r&&ans[j].sec>=r) r=ans[j].fir-1;
			else l=ans[j].sec+1;
		}
	}
	if(l!=r) cout<<"gzrakioi"<<endl;
	cout<<l<<endl;
	return 0;
}
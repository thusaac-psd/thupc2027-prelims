#include<bits/stdc++.h>
#define int long long
using namespace std;
int n;
signed main()
{
	cin>>n;
	int m=n-(n%2==0);
	int l=(m+1)/2;
	int sz=(n+1)/2;
	cout<<sz<<"\n";
	for(int i=1;i<=(m+1)/2;i++) cout<<i<<" "<<l++<<"\n";
	string s;
	cin>>s;s=" "+s;
	int x=0,y=0;
	for(int i=1;i<=sz;i++)
		if(s[i]=='1')
		{
			if(!x)x=i;
			y=i;
		}
	if(!x) cout<<n<<"\n";
	else if(x==1) cout<<y<<"\n";
	else cout<<x+y-1<<"\n";
	return 0;
}
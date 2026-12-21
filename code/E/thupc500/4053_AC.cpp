#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define per(i,l,r) for(int i=l;i>=r;i--)
#define pb push_back
#define lb(x) (x&(-x))
const int maxn=200005;
int n,flag;
string s;
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n;
	cout<<(n+1)/2<<endl;
	cout<<1<<' '<<n/2<<endl;
	rep(i,2,(n+1)/2)cout<<i<<' '<<n-i+1<<endl;
	cin>>s;s+="0";
	flag=s[0]-'0';
	if(s[1]=='0')
	{
		if(flag)cout<<1<<endl;
		else cout<<n<<endl;
	}
	else rep(i,1,(n-1)/2)if(s[i]=='1'&&s[i+1]=='0')cout<<(flag?i+1:n-i);
	return 0;
}
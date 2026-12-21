#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ull unsigned long long
#define pii pair<int,int>
#define fir first
#define sec second
#define chmin(a,b) a=min(a,b)
#define chmax(a,b) a=max(a,b)
#define pb push_back
const int inf=0x3f3f3f3f3f3f3f3f;
const int mod=998244353;

signed main()
{
//	freopen("test.in","r",stdin);
//	freopen("test.out","w",stdout);
//	ios::sync_with_stdio(false);
//	cin.tie(0),cout.tie(0);
	int n;
	cin>>n;
	int k=(n+1)/2;
	cout<<k<<'\n';
	for(int i=1;i<k;i++)cout<<k-i+1<<" "<<k+i<<'\n';
	cout<<1<<" "<<k<<endl;
	string s;
	cin>>s;
	s=" "+s; 
	int p=k;
	for(int i=k-1;i;i--)if(s[i]=='1')p=i;
//	cout<<"p="<<p<<endl;
	if(s[k]=='1')cout<<k-p+1<<endl;
	else cout<<k+p<<endl;
	return 0;
}

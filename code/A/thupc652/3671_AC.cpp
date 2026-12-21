#include<bits/stdc++.h>
#define rep(x,y,z) for(int x=(y);x<=(z);++x)
#define per(x,y,z) for(int x=(y);x>=(z);--x)
#define fi first
#define se second
#define int long long
#define pii pair<int,int>
#define _(x,y) (x+=y)%=mod
#define cmax(a,b) a=max(a,b)
#define	cmin(a,b) a=min(a,b)
#define pb emplace_back
#define eb emplace_back
#define vi vector<int>
#define vvi vector<vi>
#define vpii vector<pii>
#define all(x) x.begin(),x.end()
#define mkp make_pair
using namespace std;
const int inf=1e18;
string s,t;
int mp1[30],mp2[30];
void solve(){
	cin>>s>>t;
	rep(i,1,26)
		mp1[i]=mp2[i]=0;
	for(char c:s)
		mp1[c-'a'+1]++;
	for(char c:t)
		mp2[c-'a'+1]++;
	bool flag=true;
	rep(i,1,26){
		int num=mp1[i]-mp2[i];
		if(num<0)num=-num;
		if(num&1)flag=false;
	}
	if(flag)cout<<'1';
	else cout<<'0';
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int T;cin>>T;
	while(T--)solve();
    return 0;
}














#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define ll long long
#define cmax(a,b) a=max(a,b)
#define cmin(a,b) a=min(a,b)
#define rst(a,x) memset(a,x,sizeof(a))
#define ls p<<1
#define rs p<<1|1
#define lowbit(x) ((x)&-(x))
#define FAST ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
#define file(filename) FAST;freopen(filename ".in","r",stdin);freopen(filename ".out","w",stdout);
#define Test(filename,number) FAST;freopen(filename number ".in","r",stdin);freopen(filename ".out","w",stdout);
#define btp __builtin_popcount
#define pb push_back

using namespace std;

string s;
int cnt[30];

void solve(){
	cin>>s;
	rst(cnt,0);
	for(char c:s) cnt[c-'a']^=1;
	cin>>s;
	for(char c:s) cnt[c-'a']^=1;
	for(int i=0;i<26;i++){
		if(cnt[i]&1){
			cout<<0;
			return ;
		}
	}
	cout<<1;
}

signed main(){
	int t;cin>>t;
	while(t--) solve();
	
	return 0;
}

/*
things to check:
* Will it MLE?
* Is array big enough?
* Do you need long long?
* Is inf big enough?
* max or min?
* Yes,No or YES,NO?
* Is there anything extra to output?
* Did you Countershoot?
* Have you measured the limit data?
* More measurements should be cleared!!!
*/
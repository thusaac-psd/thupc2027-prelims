#include <bits/stdc++.h>
#define In(x) freopen(x".in","r",stdin)
#define Out(x) freopen(x".out","w",stdout)
#define File(x) (In(x),Out(x))
using namespace std;
int n,m;
string a,b;
int visa[100],visb[100];
inline void solve(){
	cin>>a>>b;n=a.size(),m=b.size();
	for(int i=0;i<26;i++)visa[i]=visb[i]=0;
	for(int i=0;i<n;i++){
		visa[a[i]-'a']^=1;
	}
	for(int i=0;i<m;i++){
		visb[b[i]-'a']^=1;
	}
	for(int i=0;i<26;i++){
		if(visa[i]!=visb[i]){
			cout<<"0";
			return ;
		}
	}
	cout<<"1";
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int T;cin>>T;
	while(T--)solve();
	return 0;
}
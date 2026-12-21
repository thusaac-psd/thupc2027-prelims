#include <bits/stdc++.h>
#define int long long
#define mid ((l+r)>>1)
#define lowbit(x) (x&(-x))
using namespace std;
string A,B;
int cnta[26],cntb[26];
void solve(){
	cin>>A>>B; bool ok=1;
	for(int i=0;i<26;i++) cnta[i]=cntb[i]=0;
	for(int i=0;i<A.size();i++) cnta[A[i]-'a']++;
	for(int i=0;i<B.size();i++) cntb[B[i]-'a']++;
	for(int i=0;i<26;i++) if(llabs(cnta[i]-cntb[i])&1) ok=0;
	if(ok) cout<<1;
	else cout<<0;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int T; cin>>T; while(T--) solve(); 
	return 0;
}
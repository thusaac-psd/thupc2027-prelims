#include <bits/stdc++.h>
#define fo(i,l,r) for(int i(l); i<=(r); ++i)
#define fu(i,l,r) for(int i(l); i<(r); ++i)
#define fd(i,l,r) for(int i(l); i>=(r); --i)
#define il inline 
#define pb push_back
#define sz(x) (int((x).size()))
using namespace std;
string a,b;
int c[30],d[30];
// int T(int x,int y) {
// 	if(!x) return -1;
// 	return x;
// }
void solve() {
	cin>>a>>b;
	if(sz(a)+sz(b)&1) return cout<<'0',void();
	memset(c,0,sizeof(c));
	memset(d,0,sizeof(d));
	fu(i,0,sz(a)) ++c[a[i]-'a'];
	fu(i,0,sz(b)) ++d[b[i]-'a'];
	int c1=0,c2=0,d1=0,d2=0;
	string f,g;
	fu(i,0,30) if(c[i]) {
		if(c[i]&1) ++c1,f+='a'+i;
		else ++c2;
	}
	fu(i,0,30) if(d[i]) {
		if(d[i]&1) ++d1,g+='a'+i;
		else ++d2;
	}
	cout<<"01"[f==g];
}
void clear() {

}
int main() {
	cin.tie(0)->sync_with_stdio(0);
	int Tc;
	cin>>Tc;
	while(Tc--) solve(),clear();
	return 0;
}
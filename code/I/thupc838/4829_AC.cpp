#include <bits/stdc++.h>
#define ll long long
#define pb push_back
#define fi first
#define se second
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define print(arr,n) { cerr<<#arr<<": ";\
for(int ind=0;ind<=(n);ind++) cerr<<arr[ind]<<' '; cerr<<'\n'; }
using namespace std;
const int inf=0x3f3f3f3f;
const ll INF=0x3f3f3f3f3f3f3f3f;
bool solve(){
	pair<ll,ll> a,b,c,A,B,C;
	cin>>a.fi>>a.se>>b.fi>>b.se>>c.fi>>c.se;
	cin>>A.fi>>A.se>>B.fi>>B.se>>C.fi>>C.se;
	auto chk=[&](pair<ll,ll> t,int o)-> pair<ll,ll> {
		ll dx=t.fi-a.fi,dy=t.se-a.se;
		ll bx=b.fi-a.fi,by=b.se-a.se,cx=c.fi-a.fi,cy=c.se-a.se;
		ll wx=cx*dy-cy*dx,wy=by*dx-bx*dy,w=cx*by-cy*bx;
		if(wx%w||wy%w) return {INF,0};
		if(((wx/w+wy/w*2)%3+3)%3!=o) return {INF,0};
		return {wx/w,wy/w};
	};
	auto p=chk(A,0),q=chk(B,1),r=chk(C,2);
	for(auto i:{p,q,r}) if(i.fi==INF) return 0;
	for(auto t:{make_pair(p,q),make_pair(q,r),make_pair(p,r)}){
		auto [u,v]=t;
		if(u.fi==v.fi&&abs(u.se-v.se)==1) continue;
		if(u.se==v.se&&abs(u.fi-v.fi)==1) continue;
		if(u.fi+u.se==v.fi+v.se&&abs(u.fi-v.fi)==1) continue;
		return 0;
	}
	return 1;
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T; cin>>T;
	while(T--) puts(solve()?"Yes":"No");
	return 0;
}
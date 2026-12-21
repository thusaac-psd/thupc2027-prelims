#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define mkp make_pair
#define fi first
#define se second
using namespace std;
const int Inf=(int)(1e18)+7;
int tc;
pii p[3],q[3];
pii d[3][3],delta[3];
pii operator + (pii x,pii y){
	return mkp(x.fi+y.fi,x.se+y.se);
}
pii operator - (pii x,pii y){
	return mkp(x.fi-y.fi,x.se-y.se);
}
bool check1(int x,int y){
	if(x==0) return y==0;
	return y%x==0;
}
int calc(int x,int y){
	if(x==0) return Inf;
	return y/x;
}
bool check3(int x,int y){
	if(x==Inf||y==Inf) return 1;
	return (x==y);
}
bool as(){
	sort(p,p+3);sort(q,q+3);
	return p[0].fi-q[0].fi==p[1].fi-q[1].fi&&p[0].fi-q[0].fi==p[2].fi-q[2].fi&&p[0].se-q[0].se==p[1].se-q[1].se&&p[0].se-q[0].se==p[2].se-q[2].se;
}
bool check2(){
	if(as()) return 1;
	p[0].fi=p[1].fi+p[2].fi-p[0].fi;
	p[0].se=p[1].se+p[2].se-p[0].se;
	return as();
}
bool check(int x,int y,int s,int t){
	return (check1(x,y)&&check1(s,t)&&check3(calc(x,y),calc(s,t)));
}
void solve(){
	for(int i=0;i<3;i++) cin>>p[i].fi>>p[i].se;
	for(int i=0;i<3;i++) cin>>q[i].fi>>q[i].se;
	{
		d[0][0]=p[2]+p[2]-p[1];
		d[0][1]=p[1]+p[1]-p[2];
		d[0][2]=p[1]+p[2]-p[0];
		
		d[1][0]=p[2]+p[2]-p[0];
		d[1][1]=p[0]+p[0]-p[2];
		d[1][2]=p[0]+p[2]-p[1];
		
		d[2][0]=p[0]+p[0]-p[1];
		d[2][1]=p[1]+p[1]-p[0];
		d[2][2]=p[0]+p[1]-p[2];
	}
	for(int i=0;i<3;i++){
		delta[i]=mkp(q[i].fi-p[i].fi,q[i].se-p[i].se);
		//cout<<"// "<<d[i][0].fi<<' '<<d[i][0].se<<' '<<d[i][1].fi<<' '<<d[i][1].se<<' '<<delta[i].fi<<' '<<delta[i].se<<'\n';
	}
	bool flag=0;
	for(int i=0;i<3;i++){
		bool ok=0;
		for(int j=0;j<3;j++) ok|=check(p[i].fi-d[i][j].fi,delta[i].fi,p[i].se-d[i][j].se,delta[i].se);
		if(!ok){
			flag=1;break;
		}
	}
	if((!flag)&&check2()) cout<<"Yes\n";
	else cout<<"No\n";
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>tc;
	while(tc--) solve();
	return 0;
}
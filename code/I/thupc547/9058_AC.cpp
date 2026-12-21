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
pii dx[3];
int sx,sy;
int gcd(int x,int y){
	if(y==0) return x;
	return gcd(y,x%y);
}
struct line{
	int a,b,c;
	line()=default;
	line(int _a,int _b,int _c):a(_a),b(_b),c(_c){}
	void comm(){
		int g=gcd(a,gcd(b,c));
		if(g==0) return;
		if(a<0) g=-g;
		a/=g;b/=g;c/=g;
	}
	bool has(){
		int g=gcd(a,b);
		if(g==0) return c==0;
		return c%g==0;
	}
} eq[3];
pii operator + (pii x,pii y){
	return mkp(x.fi+y.fi,x.se+y.se);
}
pii operator - (pii x,pii y){
	return mkp(x.fi-y.fi,x.se-y.se);
}
bool check(line eq1,line eq2){
	eq1.comm();eq2.comm();
	if(eq1.a==0&&eq1.b==0&&eq1.c) return 0;
	if(eq2.a==0&&eq2.b==0&&eq2.c) return 0;
	if((!eq1.has())||(!eq2.has())) return 0;
	if(eq1.a*eq2.b==eq2.a*eq1.b&&eq1.a*eq2.c==eq2.a*eq1.c) return eq1.has();
	if(eq1.a*eq2.b==eq2.a*eq1.b) return 0;
	return ((eq1.b*eq2.c-eq2.b*eq1.c)%(eq1.a*eq2.b-eq2.a*eq1.b)==0&&(eq1.a*eq2.c-eq2.a*eq1.c)%(eq1.a*eq2.b-eq2.a*eq1.b)==0);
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
	}
	bool flag=0;
	for(int i=0;i<3;i++){
		for(int j=0;j<3;j++) dx[j]=(d[i][j]-p[i]);
		for(int j=0;j<3;j++) if(dx[j].fi<0||(dx[j].fi==0&&dx[j].se<0)){
			dx[j].fi=-dx[j].fi;dx[j].se=-dx[j].se;
		}
		sort(dx,dx+3);
		if(dx[0]==dx[1]) swap(dx[1],dx[2]);
		tie(sx,sy)=(q[i]-p[i]);
		eq[0]=line(dx[0].fi,dx[1].fi,-sx);
		eq[1]=line(dx[0].se,dx[1].se,-sy);
		if(!check(eq[0],eq[1])){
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
/*
1
0 1 0 3 0 4
0 1 0 3 0 0
*/
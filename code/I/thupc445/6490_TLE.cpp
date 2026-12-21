#include<bits/stdc++.h>
#define vec pair<int,int>
#define x first
#define int long long
#define y second
using namespace std;
int T,X1,X2,X3,Y1,Y2,Y3;
int p1,q1,p2,q2,p3,q3;
inline vec get(vec A){
	if(A.x<0) return {-A.x,-A.y};
	if(A.x>0) return A;
	if(A.y<0) return {-A.x,-A.y};
	return A;
}
inline vec get(int x,int y){return {x,y};}
inline int GCD(int x,int y){
	if(x<0) x=-x;
	if(y<0) y=-y;
	return __gcd(x,y);
}
vec A[3],B[3];
inline bool chk(){
	A[0]=get(X2-X1,Y2-Y1),A[1]=get(X3-X2,Y3-Y2),A[2]=get(X1-X3,Y1-Y3);
	B[0]=get(p2-p1,q2-q1),B[1]=get(p3-p2,q3-q2),B[2]=get(p1-p3,q1-q3);
	for(int i=0;i<3;++i) if(A[i]!=B[i]) return 0;
	return 1;
}

inline void dfs(int d,int F){
	if(chk()) return;
	if(d==12) return;
	int tx=X1,ty=Y1;
	if(F!=1){
		X1=X2+X3-X1,Y1=Y2+Y3-Y1;
		dfs(d+1,1);
		if(chk()) return;
		X1=tx,Y1=ty;	
	}
	tx=X2,ty=Y2;
	if(F!=2){
		X2=X1+X3-X2,Y2=Y1+Y3-Y2;
		dfs(d+1,2);
		if(chk()) return;
		X2=tx,Y2=ty;
	}
	tx=X3,ty=Y3;
	if(F!=3){
		X3=X2+X1-X3,Y3=Y2+Y1-Y3;
		dfs(d+1,3);
		if(chk()) return;
		X3=tx,Y3=ty;	
	}
}
const int L=1e9;
inline void solve(){
	cin>>X1>>Y1>>X2>>Y2>>X3>>Y3;
	cin>>p1>>q1>>p2>>q2>>p3>>q3;
	dfs(0,0);
	if(!chk()) return cout<<"No\n",void();
	int dx=p1-X1,dy=q1-Y1;
	int dx1=X2-X1,dy1=Y2-Y1,dx2=X3-X1,dy2=Y3-Y1;
	if(T==L){
		cerr<<X1<<" "<<Y1<<" "<<X2<<" "<<Y2<<" "<<X3<<" "<<Y3<<"\n";
		cerr<<"c1*"<<dx1<<"+c2*"<<dx2<<"="<<dx<<"\n";
		cerr<<"c1*"<<dy1<<"+c2*"<<dy2<<"="<<dy<<"\n";
	}
	int gx=GCD(dx1,dx2),gy=GCD(dy1,dy2);
	assert(gx>0),assert(gy>0);
	if(dx%gx) return cout<<"No\n",void();
	if(dy%gy) return cout<<"No\n",void();
	int D1=dx1*dy2-dy1*dx2,D2=dx*dy2-dy*dx2;
	if(T==L) cerr<<D1<<" "<<D2<<"\n";
	if(D2%D1) return cout<<"No\n",void();
	int c1=D2/D1;
	// if(c1%3) return cout<<"No\n",void();
	int r=dx-c1*dx1;
	if(!dx2){
		if((dy-dy1*c1)%dy2) return cout<<"No\n",void();
	}
	else if(r%dx2) return cout<<"No\n",void();
	// if((r/dx2)%3) return cout<<"No\n",void();
	int c2=dx2?r/dx2:(dy-dy1*c1)/dy2;
	if(T==L) cerr<<c1<<" " <<c2<<"\n";
	if((c1%3+3)%3!=(c2%3+3)%3) return cout<<"No\n",void();
	cout<<"Yes\n";
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--) solve();
}
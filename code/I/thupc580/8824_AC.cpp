#include<bits/stdc++.h>
#define int long long
#define F(i,a,b) for(int i=(a);i<=(b);i++)
#define R(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
int T,a1,b1,a2,b2,a3,b3,u1,v1,u2,v2,u3,v3,a,b,c,d,det;
bool in(int x,int y,long long &A,long long &B){
	long long dx=x-a1,dy=y-b1;
	long long X=dx*d-dy*b,Y=a*dy-c*dx;
	if(X%det!=0||Y%det!=0) return 0;
	A=X/det,B=Y/det;
	return 1;
}void solve(){
	cin>>a1>>b1>>a2>>b2>>a3>>b3;
	cin>>u1>>v1>>u2>>v2>>u3>>v3;
	a=a2-a1,b=a3-a1,c=b2-b1,d=b3-b1,det=a*d-b*c;
	long long A1,B1,A2,B2,A3,B3;
	if(!in(u1,v1,A1,B1)||!in(u2,v2,A2,B2)||!in(u3,v3,A3,B3)){cout<<"No\n";return;}
	long long l00=A2-A1,l01=A3-A1,l10=B2-B1,l11=B3-B1;
	int idx=-1;
	long long pat[6][4]={
		{1,0,0,1},
		{0,-1,-1,0},
		{-1,0,1,1},
		{1,1,0,-1},
		{-1,-1,1,0},
		{0,1,-1,-1}
	};
	F(i,0,5){
		if(l00==pat[i][0]&&l01==pat[i][1]&&l10==pat[i][2]&&l11==pat[i][3]){
			idx=i;break;
		}
	}if(idx==-1){cout<<"No\n";return;}
	bool ok=0;
	if(idx==0||idx==1||idx==2||idx==4){
		if(((1-2*A3-B3)%3+3)%3==0) ok=1;
	}else{
		long long lhs=(1-A1-B1)+(1-A2-B2)-(1-A3-B3);
		long long rhs=A1+A2-A3;
		if(((lhs-rhs)%3+3)%3==0) ok=1;
	}if(ok) cout<<"Yes\n";
	else cout<<"No\n";
}signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>T;while(T--) solve();
	return 0;
}
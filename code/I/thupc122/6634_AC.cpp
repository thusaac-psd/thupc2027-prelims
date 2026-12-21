#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define F first
#define S second
#define mkp make_pair
#define vi vector<int>
#define psb push_back
const int N=1e6+1000,inf=1e15;
pii nd[5],tnd[5];
int T;
void rd(pii &p){
	cin>>p.F>>p.S;
}
int MAX1(int x,int y){
	if(nd[x].S==nd[y].S) return nd[x].F>nd[y].F?x:y;
	return nd[x].S>nd[y].S?x:y;
}int MAX2(int x,int y){
	if(tnd[x].S==tnd[y].S) return tnd[x].F>tnd[y].F?x:y;
	return tnd[x].S>tnd[y].S?x:y;
}
int chk(){
	int A=0,B=4,C=0,X=0,Y=4,Z=0;
	for(int i=1;i<=3;i++){
		A=MAX1(A,i),X=MAX2(X,i);
		B=B+i-MAX1(B,i),Y=Y+i-MAX2(Y,i);
	}C=6-A-B,Z=6-X-Y;
	int xa=-nd[A].F+nd[C].F,ya=-nd[A].S+nd[C].S, \
		xb=-nd[C].F+nd[B].F,yb=-nd[C].S+nd[B].S;
	int xd=-nd[A].F+tnd[X].F,yd=-nd[A].S+tnd[X].S;
//	cerr<<"??\n";
//	cerr<<A<<" "<<B<<" "<<C<<" "<<X<<" "<<Y<<" "<<Z<<"::\n";
//	cerr<<xa<<" "<<ya<<" "<<xb<<" "<<yb<<" "<<xd<<" "<<yd<<"????\n";
//	cerr<<a<<" "<<b<<"???\n";
	if(tnd[X].F-tnd[Z].F!=-xa||tnd[X].S-tnd[Z].S!=-ya) return 0;
	if(tnd[Z].F-tnd[Y].F!=-xb||tnd[Z].S-tnd[Y].S!=-yb) return 0;
	
	int fz=ya*xd-xa*yd,fm=xb*ya-xa*yb;
	if(fm==0) return 0;
	if(fz%fm!=0) return 0;
	int b=fz/fm;
	fz=xd-b*xb,fm=xa;
	if(fm==0){
		fm=ya,fz=yd-b*yb;
	}
	if(fz%fm!=0) return 0;
	int a=fz/fm;
	int dt=((a+b)%3+3)%3;
	int nA=A,nB=B,nC=C;
	
	for(int tms=1;tms<=dt;tms++){
		swap(nC,nB);swap(nB,nA);
	}
	
	if(nA==X&&nB==Y&&nC==Z) return 1;
	return 0;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	nd[0]=tnd[0]=mkp(-inf,-inf);
	nd[4]=tnd[4]=mkp(inf,inf);
	cin>>T;
	while(T--){
		for(int i=1;i<=3;i++) rd(nd[i]);
		for(int i=1;i<=3;i++) rd(tnd[i]);
		if(chk()) cout<<"Yes\n";
		else{
			nd[1].F=nd[2].F+nd[3].F-nd[1].F;
			nd[1].S=nd[2].S+nd[3].S-nd[1].S;
			if(chk()) cout<<"Yes\n";
			else cout<<"No\n";
		}
		
	}
	
	return 0;
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

1
0 0 2 0 0 2
2 2 4 2 2 4

3
0 0 1 0 -1 1
0 0 1 -1 -1 0
0 0 1 0 -1 1
0 0 -1 0 1 -1
0 0 1 0 1 -1 
1 0 2 -1 3 -1

1
0 0 1 0 -1 1
3 -1 1 0 2 -1
*/
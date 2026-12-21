#include<bits/stdc++.h>
#define B7 __int128
#define pb push_back
#define point pair<int,int>
#define U6 unsigned long long
#define x first
#define y second
#define Qin ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define mpr make_pair
using namespace std;void solve();void init();
void file(string s){freopen((s+".in").c_str(),"r",stdin);freopen((s+".out").c_str(),"w",stdout);}
int main(){Qin;init();int t,M=1;M?(cin>>t,0):t=1;while(t--)solve();return 0;}
#define int long long
const int inf=1e18,N_=100050,mod=998244353,P=1e9+7,N=1e6+50,N2=5050;
void init(){}
struct triangle{
	int x1,x2,x3,y1,y2,y3;
}A[6],B;
void R(triangle&a){
	cin>>a.x1>>a.y1>>a.x2>>a.y2>>a.x3>>a.y3;
}
triangle move(triangle A,int x){
	if(x==1){
		A.x1=A.x2+A.x3-A.x1;
		A.y1=A.y2+A.y3-A.y1;
	}else if(x==2){
		A.x2=A.x1+A.x3-A.x2;
		A.y2=A.y1+A.y3-A.y2;
	}else if(x==3){
		A.x3=A.x2+A.x1-A.x3;
		A.y3=A.y2+A.y1-A.y3;
	}
	return A;
}
void solve(){
	R(A[0]);R(B);
	A[1]=move(A[0],2);
	A[2]=move(A[0],3);
	A[3]=move(A[1],3);
	A[4]=move(A[2],2);
	A[5]=move(A[4],3);
	triangle U,V;
	U=move(A[2],1);
	V=move(A[0],1);
	int X1=U.x1-A[0].x1;
	int Y1=U.y1-A[0].y1;
	int X2=V.x1-A[0].x1;
	int Y2=V.y1-A[0].y1;
	for(int i=0;i<6;i++){
		triangle A=::A[i];
		if(B.x1-A.x1==B.x2-A.x2&&B.x2-A.x2==B.x3-A.x3&&
		   B.y1-A.y1==B.y2-A.y2&&B.y2-A.y2==B.y3-A.y3
		){
			int X=B.x1-A.x1;
			int Y=B.y1-A.y1;
			int p=(X*Y2-Y*X2)/(X1*Y2-Y1*X2);
			int q=(X*Y1-Y*X1)/(X2*Y1-Y2*X1);
			if(p*X1+q*X2==X&&p*Y1+q*Y2==Y){
				cout<<"Yes"<<endl;
				return;
			}
		}
	}
	cout<<"No"<<endl;
}
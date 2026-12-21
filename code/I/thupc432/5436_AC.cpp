#include<bits/stdc++.h>
using namespace std;
#define int long long
int T;
struct node{
	int x,y;
	inline node operator+(const node &B)const{
		return (node){x+B.x,y+B.y};
	}
	inline node operator-(const node &B)const{
		return (node){x-B.x,y-B.y};
	} 
}p[5],q[5],a[10][3];


inline int check(int dx,int dy,int ux,int uy,int vx,int vy){
	int d0=ux*vy-uy*vx;
	int d1=dx*vy-dy*vx;
	int d2=ux*dy-uy*dx;
	if (d1%d0==0 && d2%d0==0){
		return 1;
	}
	return 0;
}
inline void solve(){ 
	for (int i=0;i<3;i++){
		cin>>p[i].x>>p[i].y;
	}
	for (int i=0;i<3;i++){
		cin>>q[i].x>>q[i].y;
	}
	
	a[0][0]=p[0];
	a[0][1]=p[1];
	a[0][2]=p[2];
	
	a[1][0]=p[1]+p[2]-p[0];
	a[1][1]=p[1];
	a[1][2]=p[2];
	
	a[2][0]=p[0];
	a[2][1]=p[0]+p[2]-p[1];
	a[2][2]=p[2];
	
	a[3][0]=p[0];
	a[3][1]=p[1];
	a[3][2]=p[0]+p[1]-p[2];
	
	 
	a[4][0]=p[2]+p[2]-p[1];
	a[4][1]=p[0]+p[2]-p[1];
	a[4][2]=p[2];
	
	a[5][0]=p[1]+p[2]-p[0];
	a[5][1]=p[2]+p[2]-p[0];
	a[5][2]=p[2];
	for (int i=0;i<6;i++){
		int dx=q[0].x-a[i][0].x;
		int dy=q[0].y-a[i][0].y;
		int flag=1;
		for (int j=1;j<=2;j++){
			if (q[j].x-a[i][j].x!=dx || q[j].y-a[i][j].y!=dy){
				flag=0;
				break;
			}
		}
		if (!flag){
			continue;
		}
		int ux=a[i][0].x+a[i][1].x-a[i][2].x-a[i][2].x;
		int uy=a[i][0].y+a[i][1].y-a[i][2].y-a[i][2].y;
		int vx=a[i][0].x+a[i][2].x-a[i][1].x-a[i][1].x;
		int vy=a[i][0].y+a[i][2].y-a[i][1].y-a[i][1].y;
		
		if (check(dx,dy,ux,uy,vx,vy)){
			cout<<"Yes\n";
			return;
		}
	}
	cout<<"No\n";
	return;
}



signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--){
		solve();
	}
	return 0;
}



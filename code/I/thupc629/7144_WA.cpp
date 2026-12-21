#include<bits/stdc++.h>
using namespace std;
#define int long long
int ans=0;
void chk(int x1,int y1,int x2,int y2,int x3,int y3,int u1,int v1,int u2,int v2,int u3,int v3){
	if(u1-x1!=u2-x2||u1-x1!=u3-x3)return;
	if(v1-y1!=v2-y2||v1-y1!=v3-y3)return;
	int dx=x3-x2,dy=y3-y2;
	dx*=3,dy*=3;
	int tx=x3-x1+x2-x1,ty=y3-y1+y2-y1;
	int sx=u1-x1,sy=v1-y1;
	if((sx*dy-sy*dx)%(tx*dy-ty*dx))return;
	if((sx*ty-sy*tx)%(tx*dy-ty*dx))return;
	ans=1;
}
signed main(){
	int t;
	cin>>t;
	while(t--){
		ans=0;
		int x1,y1,x2,y2,x3,y3;
		int u1,v1,u2,v2,u3,v3;
		cin>>x1>>y1>>x2>>y2>>x3>>y3;
		cin>>u1>>v1>>u2>>v2>>u3>>v3;
		for(int i=1;i<=6;i++){
			chk(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3);
			x1=x2+x3-x1,y1=y2+y3-y1;
			chk(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3);
			x2=x1+x3-x2,y2=y1+y3-y2;
		}
		if(ans)cout<<"Yes"<<endl;
		else cout<<"No"<<endl; 
	}
	return 0;
}
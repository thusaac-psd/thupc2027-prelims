#include<bits/stdc++.h>
#define int long long
#define rep(i,a,b) for(int i(a);i<=(b);++i)
#define req(i,a,b) for(int i(a);i>=(b);--i)
using namespace std;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin>>T;
	while(T--){
		int x1,y1,x2,y2,x3,y3;
		int u1,v1,u2,v2,u3,v3;
		cin>>x1>>y1>>x2>>y2>>x3>>y3>>u1>>v1>>u2>>v2>>u3>>v3;
		vector<array<pair<int,int>,3>> p(10);
		p[1]={{{x1,y1},{x2,y2},{x3,y3}}};
		int vx1=x2+x3-x1,vy1=y2+y3-y1;
		p[2]={{{vx1,vy1},{x2,y2},{x3,y3}}};
		int vx2=vx1+x3-x2,vy2=vy1+y3-y2;
		p[3]={{{vx1,vy1},{vx2,vy2},{x3,y3}}};
		int vx3=vx1+vx2-x3,vy3=vy1+vy2-y3;
		p[4]={{{vx1,vy1},{vx2,vy2},{vx3,vy3}}};
		bool flag=false;
		int vvx2=vx1+vx3-vx2,vvy2=vy1+vy3-vy2;
		p[5]={{{vx1,vy1},{vvx2,vvy2},{vx3,vy3}}};
		vector<array<int,7>> e(5);
		e[1][1]=p[5][0].first-p[1][0].first;
		e[1][2]=p[5][0].second-p[1][0].second;
		e[1][3]=p[5][1].first-p[1][1].first;
		e[1][4]=p[5][1].second-p[1][1].second;
		e[1][5]=p[5][2].first-p[1][2].first;
		e[1][6]=p[5][2].second-p[1][2].second;
		e[2][1]=x1-x2+x3-x2;
		e[2][2]=y1-y2+y3-y2;
		e[2][3]=p[3][1].first-p[1][1].first;
		e[2][4]=p[3][1].second-p[1][1].second;
		e[2][5]=p[3][2].first-p[1][2].first;
		e[2][6]=p[3][2].second-p[1][2].second;
		int vvx3=vx1+x2-x3,vvy3=vy1+y2-y3;
		p[6]={{{vx1,vy1},{x2,y2},{vvx3,vvy3}}};
		int vvvx3=x1+x2-x3,vvvy3=y1+y2-y3;
		p[7]={{{x1,y1},{x2,y2},{vvvx3,vvvy3}}};
		rep(i,1,7){
			auto cur=p[i];
			int d1=u1-cur[0].first;
			int d2=v1-cur[0].second;
			int d3=u2-cur[1].first;
			int d4=v2-cur[1].second;
			int d5=u3-cur[2].first;
			int d6=v3-cur[2].second;
			if(d1!=d3||d1!=d5||d2!=d4||d2!=d6) continue;
			__int128 v=(__int128)e[1][1]*e[2][2]-(__int128)e[1][2]*e[2][1];
			__int128 v1=(__int128)d1*e[2][2]-(__int128)d2*e[2][1];
			__int128 v2=(__int128)e[1][1]*d2-(__int128)e[1][2]*d1;
			if(v1%v==0&&v2%v==0){
				flag=true;
				break;
			}
		}
		cout<<(flag?"Yes\n":"No\n");
	}
	return 0;
}

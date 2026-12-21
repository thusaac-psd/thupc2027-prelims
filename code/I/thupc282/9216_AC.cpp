#include<bits/stdc++.h>
using namespace std;

#define int long long
#define ll long long
#define Int __int128
#define pii pair<int,int>

struct vec{
	int x,y;
};
vec operator + (vec a,vec b){
	return {a.x+b.x,a.y+b.y};
}
vec operator - (vec a,vec b){
	return {a.x-b.x,a.y-b.y};
}
bool operator == (vec a,vec b){
	return a.x==b.x&&a.y==b.y;
}
int cross(vec a,vec b){
	return a.x*b.y-a.y*b.x;
}
int T;
vec p[3],q[3];

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	cin>>T;
	while(T--){
		for(int i=0;i<3;i++)cin>>p[i].x>>p[i].y;
		for(int i=0;i<3;i++)cin>>q[i].x>>q[i].y;
		vec a=p[1]-p[0],b=p[2]-p[0];
		vec A=q[1]-q[0],B=q[2]-q[0];
		vec c[6][2]={{a,b},{{-b.x,-b.y},{-a.x,-a.y}},
		{{b.x-a.x,b.y-a.y},b},{a,{a.x-b.x,a.y-b.y}},
		{{-b.x,-b.y},{a.x-b.x,a.y-b.y}},
		{{b.x-a.x,b.y-a.y},{-a.x,-a.y}}};
		bool flag=0;
		for(int i=0;i<6;i++){
			if(c[i][0]==A&&c[i][1]==B){
				flag=1;
				break;
			}
		}
		if(flag){
			vec t=q[0]-p[0];
			int cr=cross(a,b),ta=cross(t,b),tb=cross(a,t);
			if(ta%cr==0&&tb%cr==0){
				int x=ta/cr,y=tb/cr;
				if((x-y)%3!=0)flag=0;
			}else flag=0;
		}
		if(flag)cout<<"Yes\n";
		else cout<<"No\n";
	}

	return 0;
}

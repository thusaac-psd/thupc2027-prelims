#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
//#define int long long
void init(){
}
using i64=long long;
using i128=__int128_t;
struct node{
	i64 x,y;
} p[3],q[3],o[3];
int now;
int mod3(i128 x){
	x%=3;
	if(x<0) x+=3;
	return(int)x;
}
i128 cross(i128 ax,i128 ay,i128 bx,i128 by){
	return ax*by-ay*bx;
}
bool check(){
	for(int i=0;i<3;i++){
		int j=(i+1)%3;
		if((i128)p[i].x-p[j].x!=(i128)q[i].x-q[j].x||(i128)p[i].y-p[j].y!=(i128)q[i].y-q[j].y)
			return false;
	}
	i128 ax=(i128)p[0].x-p[1].x;
	i128 ay=(i128)p[0].y-p[1].y;
	i128 bx=(i128)p[2].x-p[1].x;
	i128 by=(i128)p[2].y-p[1].y;
	i128 dx=(i128)q[0].x-p[0].x;
	i128 dy=(i128)q[0].y-p[0].y;
	i128 det=cross(ax,ay,bx,by);
	if(det==0) return 0;
	i128 A=cross(dx,dy,bx,by);
	i128 B=cross(ax,ay,dx,dy);
	if(A%det!=0||B%det!=0)
		return false;
	i128 alpha=A/det;
	i128 beta=B/det;
	if(beta!=0&&beta!=-1)
		return false;
	now=mod3(-alpha+beta);
	return true;
}

bool work(){
	for(int i=0;i<3;i++){
		for(int j=0;j<3;j++)
			q[(i+j)%3]=o[j];
		if(check()&&now==(3-i)%3)
			return 1;
	}
	return 0;
}
void Solve(){
	for(int i=0;i<3;i++)
		cin>>p[i].x>>p[i].y;
	for(int i=0;i<3;i++)
		cin>>o[i].x>>o[i].y;
	if(work()){
		cout<<"YES\n";
		return;
	}
	p[0].x=(i64)((i128)p[1].x+p[2].x-p[0].x);
	p[0].y=(i64)((i128)p[1].y+p[2].y-p[0].y);
	cout<<(work()?"YES\n":"NO\n");
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	int T=1;init();
	cin>>T;
	while(T--) Solve();
	return 0;
}
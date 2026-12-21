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
};
node p[3],o[3];
struct vec{
	i128 x,y;
};
i128 cross(vec a,vec b){
	return a.x*b.y-a.y*b.x;
}
int mod3(i128 x){
	x%=3;
	if(x<0) x+=3;
	return (int)x;
}
bool check(const node base[3],int id){
	node q[3];
	for(int i=0;i<3;i++)
		q[i]=o[(i-id+3)%3];
	vec d={
		(i128)q[0].x-base[0].x,
		(i128)q[0].y-base[0].y
	};
	for(int i=1;i<3;i++){
		if((i128)q[i].x-base[i].x!=d.x||(i128)q[i].y-base[i].y!=d.y)
			return false;
	}
	vec a={
		(i128)base[0].x-base[1].x,
		(i128)base[0].y-base[1].y
	};
	vec b={
		(i128)base[2].x-base[1].x,
		(i128)base[2].y-base[1].y
	};
	i128 det=cross(a,b);
	if(det==0) return false;
	i128 A=cross(d,b);
	i128 B=cross(a,d);
	if(A%det!=0||B%det!=0) return false;
	i128 alpha=A/det;
	i128 beta=B/det;
	return mod3(alpha-beta)==id;
}
void Solve(){
	for(int i=0;i<3;i++)
		cin>>p[i].x>>p[i].y;
	for(int i=0;i<3;i++)
		cin>>o[i].x>>o[i].y;
	for(int i=0;i<3;i++){
		if(check(p,i)){
			cout<<"Yes\n";
			return;
		}
	}
	node r[3]={p[0],p[1],p[2]};
	r[0].x=(i64)((i128)p[1].x+p[2].x-p[0].x);
	r[0].y=(i64)((i128)p[1].y+p[2].y-p[0].y);
	for(int i=0;i<3;i++){
		if(check(r,i)){
			cout<<"Yes\n";
			return;
		}
	}
	cout<<"No\n";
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
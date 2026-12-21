//我坐好了
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 _ll;
const _ll INF=1e36;
struct Node{
	_ll x,y;
	Node operator-(Node b){
		b.x=x-b.x;
		b.y=y-b.y;
		return b;
	}
	bool operator==(Node b){
		return(x==b.x&&y==b.y);
	}
	void operator~(){
		x=(x%3+3)%3,y=(y%3+3)%3;
	}
	bool eq(){
		return(x==y);
	}
	pair<_ll,_ll>operator()(){
		if(x<0)
			return{-x,-y};
		if(x==0)
			return{x,(y<0?-y:y)};
		return{x,y};
	}
}a[4],b[4],c[4],d[4];
void p(Node g){
	// cout<<"Node:("<<g.x<<','<<g.y<<")\n";
}
Node calc(Node X){
	_ll x1=d[1].x*d[1].y,x2=d[2].x*d[1].y,x=X.x*d[1].y;
	_ll y1=d[1].y*d[1].x,y2=d[2].y*d[1].x,y=X.y*d[1].x;
	if(x2==y2){
		if(x!=y){
			return{INF,INF};
		}
		return{0,0};
	}
	_ll bx=x2-y2,xx=x-y;
	if(xx%bx)
		return{INF,INF};
	_ll b=xx/bx;
	if(!d[1].y){
		x=X.x-b*d[2].x;
		if(x%d[1].x)
			return{INF,INF};
		else
			return{x/d[1].x,b};
	}
	else{
		x=X.y-b*d[2].y;
		if(x%d[1].y)
			return{INF,INF};
		else
			return{x/d[1].y,b};
	}
}
map<pair<_ll,_ll>,int>ump;
void solve(){
	ll x,y,z,u,v,w;
	cin>>x>>u>>y>>v>>z>>w;
	a[1]={x,u};
	a[2]={y,v};
	a[3]={z,w};
	d[1]=a[2]-a[1],d[2]=a[3]-a[1],d[3]=a[3]-a[2];
	cin>>x>>u>>y>>v>>z>>w;
	c[1]={x,u};
	c[2]={y,v};
	c[3]={z,w};
	b[1]=a[1]-c[1];
	b[2]=a[2]-c[2];
	b[3]=a[3]-c[3];
//	if()
	Node d1=calc(b[1]),d2=calc(b[2]),d3=calc(b[3]);
	if(d1.x==INF||d2.x==INF||d3.x==INF)
		return puts("No"),void();
	~d1,~d2,~d3;
	// p(d1),p(d2),p(d3);
	if(!d1.eq()||!d2.eq()||!d3.eq())
		return puts("No"),void();
	map<pair<_ll,_ll>,int>().swap(ump);
	ump[(c[1]-c[2])()]++;
	ump[(c[2]-c[3])()]++;
	ump[(c[1]-c[3])()]++;
	// d[1]=a[2]-a[1],d[2]=a[3]-a[1],d[3]=a[3]-a[2];
	for(int i=1;i<=3;i++){
		if(ump[d[i]()]==0)
			return puts("No"),void();
		ump[d[i]()]--;
	}
	puts("Yes");
}
int main(){
	// ios::sync_with_stdio(0);
	// cin.tie(0); cout.tie(0);
	int T;
	cin>>T;
	while(T--)
		solve();
	return 0;
}

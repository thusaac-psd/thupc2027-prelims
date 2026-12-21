#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define int long long
void init(){
}
const long double eps=1e-9;
struct node{
	int x,y;
}p[3],q[3],t[3],o[3],r[3];
int now;
long double S(node a,node b,node c){
	b.x-=a.x;b.y-=a.y;
	c.x-=a.x;c.y-=a.y;
	return abs(b.x*c.y-c.x*b.y);
}
long double len(node a,node b){
	return sqrtl((a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y));
}
bool check_len(node a,node b,node c){
	vector<long double> vec;
	vec.push_back(len(a,c));
	vec.push_back(len(a,b));
	vec.push_back(len(b,c));
	sort(vec.begin(),vec.end());
	if(abs(vec[2]-vec[0]-vec[1])<eps) return 1;
	return 0;
}
bool check(){
	now=0;
	for(int i=0;i<3;i++){
		int j=(i+1)%3;
		if(p[i].x-p[j].x!=q[i].x-q[j].x||p[i].y-p[j].y!=q[i].y-q[j].y) return 0;
	}
	long double h=S(p[0],p[1],p[2])/len(p[1],p[2]);
	long double hq=S(q[0],p[1],p[2])/len(p[1],p[2]);
	int op=hq/h;
	if(abs(h*op-hq)>eps) return 0;
	int dx=p[0].x-p[1].x,dy=p[0].y-p[1].y;
	for(int i=0;i<3;i++){
		t[i].x=p[i].x+dx*(op-1);
		t[i].y=p[i].y+dy*(op-1);
	}
	if(!check_len(t[1],q[1],q[2])){
		op=-op;
		for(int i=0;i<3;i++){
			t[i].x=p[i].x+dx*(op-1);
			t[i].y=p[i].y+dy*(op-1);
		}
	}
	op--;
	now=((now-op)%3+3)%3;
	long double data=len(t[2],q[2]);
	op=data/len(p[1],p[2]);
	if(abs(len(p[1],p[2])*op-len(t[2],q[2]))>eps) return 0;
	dx=t[2].x-t[1].x,dy=t[2].y-t[1].y;
	op=(q[2].x-t[2].x)/dx;
	now=(now+op%3+3)%3;
	return 1;
}
void Solve(){
	for(int i=0;i<3;i++) cin>>p[i].x>>p[i].y;
	for(int i=0;i<3;i++) cin>>o[i].x>>o[i].y;
	for(int i=0;i<3;i++){
		for(int j=0;j<3;j++) q[(i+j)%3]=o[j];
		if(check()){
			if(now==(3-i)%3){
				cout<<"YES\n";
				return;
			}
		}
	}
	if(check()){
		cout<<"YES\n";
		return;
	}
	p[0].x=(p[1].x+p[2].x-p[0].x);
	p[0].y=(p[1].y+p[2].y-p[0].y);
	for(int i=0;i<3;i++){
		for(int j=0;j<3;j++) q[(i+j)%3]=o[j];
		if(check()){
			if(now==(3-i)%3){
				cout<<"YES\n";
				return;
			}
		}
	}
	cout<<"NO\n";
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
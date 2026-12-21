#include<bits/stdc++.h>
using namespace std;
int T=1;
struct point{
	long long x,y;
}p[4],q[4];
point operator-(const point &a,const point &b){
	return {a.x-b.x,a.y-b.y};
}
bool operator<(const point &a,const point &b){
	if(a.x!=b.x) return a.x<b.x;
	return a.y<b.y;
}
bool operator==(const point &a,const point &b){
	return a.x==b.x&&a.y==b.y;
}
long long change(const point &a,const point &b){
	return a.x*b.y-a.y*b.x;
}

void solve(){
	for(int i(1);i<=3;++i){
		cin>>p[i].x>>p[i].y;
	}
	for(int i(1);i<=3;++i){
		cin>>q[i].x>>q[i].y;
	}
	vector<point> pl={p[1]-p[2],p[2]-p[3],p[3]-p[1]};
	vector<point> ql={q[1]-q[2],q[2]-q[3],q[3]-q[1]};
	sort(pl.begin(),pl.end());
	sort(ql.begin(),ql.end());
	int ans=pl==ql;
	if(ans){
		point a=p[2]-p[1],b=p[3]-p[1],c=q[1]-p[1];
		long long md=change(a,b),xl=change(c,b),yl=change(a,c);
		if(xl%md||yl%md) ans=0;
		else{
			long long m=xl/md,n=yl/md;
			ans=(m-n)%3==0;
		}
	}
	if(ans){
		cout<<"YES\n";
	}else{
		cout<<"NO\n";
	}
	return;
}
signed main(){
	cin>>T;
	while(T--) solve();
	return 0;
}
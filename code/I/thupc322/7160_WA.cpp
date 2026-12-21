#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define int __int128
struct node{
	int x,y;
};
bool operator <(const node &a,const node &b){
	if(a.x==b.x) return a.y<b.y;
	return a.x<b.x;
}
bool operator ==(const node &a,const node &b){
	return a.x==b.x&&a.y==b.y;
}
node operator -(node a,node b){
	node c;
	c.x=a.x-b.x;
	c.y=a.y-b.y;
	return c;
}
node operator +(node a,node b){
	node c;
	c.x=a.x+b.x;
	c.y=a.y+b.y;
	return c;
}
node operator *(int a,node b){
	b.x*=a;b.y*=a;
	return b;
}
int len(node a,node b){
	node o=a-b;
	return o.x*o.x+o.y*o.y;
}
int S(node a,node b){
	return a.x*b.y-a.y*b.x;
}
vector<pair<node,node> > g;
void init(){
	set<pair<node,node> > G;
	G.insert({{1,0},{0,1}});
	while(1){
		set<pair<node,node> > ng=G;
		for(auto o:G){
			node u=o.first,v=o.second;
			ng.insert({node{0,0}-v,node{0,0}-u});
			ng.insert({v-u,v});
			ng.insert({u,u-v});
		}
		if(ng==G) break;
		G.swap(ng);
	}
	for(auto o:G) g.push_back(o);
}
bool check(node p[3],node q[3]){
	vector<int> lp={len(p[0],p[1]),len(p[1],p[2]),len(p[2],p[0])};
	vector<int> lq={len(q[0],q[1]),len(q[1],q[2]),len(q[2],q[0])};
	sort(lp.begin(),lp.end());
	sort(lq.begin(),lq.end());
	if(lp!=lq) return 0;
	node u=p[1]-p[0],v=p[2]-p[0];
	if(S(u,v)==0) return 0;
	node U=q[1]-q[0],V=q[2]-q[0];
	for(auto o:g){
		node gu=o.first,gv=o.second;
		node nu=u.x*gu+u.y*gv,nv=v.x*gu+v.y*gv;
		if(!(nu==U&&nv==V)) continue;
		node ooo=p[0].x*gu+p[0].y*gv,t=q[0]-ooo;
		int Sa=S(t,v),Sb=S(u,t);
		if(Sa%S(u,v)!=0||Sb%S(u,v)!=0) continue;
		int da=Sa/S(u,v),db=Sb/S(u,v);
		if(((da-db)%3+3)%3==0) return 1;
	}
	return 0;
}
void Solve(){
	node p[3],q[3];
	for(int i=0;i<3;i++){
		signed x,y;
		cin>>x>>y;
		p[i].x=x;p[i].y=y;
	}
	for(int i=0;i<3;i++){
		signed x,y;
		cin>>x>>y;
		q[i].x=x;q[i].y=y;
	}
	if(check(p,q)) cout<<"Yes\n";
	else cout<<"No\n";
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	signed T=1;init();
	cin>>T;
	while(T--) Solve();
	return 0;
}
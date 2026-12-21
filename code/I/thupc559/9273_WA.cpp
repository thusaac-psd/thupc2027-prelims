#include<bits/stdc++.h>
#define N 216
#define id(a,b,c) (36*a+6*b+c)
#define ERR 1e-5
using namespace std;
typedef long long ll;
typedef double ld;
ll pa[3],qa[3];
bool vst[N],flag=0;
struct Node{
	ll x,y;
	bool operator==(const Node&now)const{
		return x==now.x&&y==now.y;
	}
} p[4],q[4];
struct Vec{
	ll x,y;
} vec,vecL,vecR;
struct Node2{
	ll a[4];
};
struct Fenshu{
	ll a,b;
};
bool ok(Node u1,Node u2,Node u3){
	if(u1.x-u2.x!=q[1].x-q[2].x) return 0;
	if(u1.x-u3.x!=q[1].x-q[3].x) return 0;
	if(u2.x-u3.x!=q[2].x-q[3].x) return 0;
	if(u1.y-u2.y!=q[1].y-q[2].y) return 0;
	if(u1.y-u3.y!=q[1].y-q[3].y) return 0;
	if(u2.y-u3.y!=q[2].y-q[3].y) return 0;
	return 1;
}
void dfs(Node u1,Node u2,Node u3,Node2 ptn){
	vst[id(ptn.a[1],ptn.a[2],ptn.a[3])]=1;
	if(ok(u1,u2,u3)){
		p[1]=u1; p[2]=u2; p[3]=u3;
		flag=1; return;
	}
	Node eld=u1;
	u1=(Node){u2.x+u3.x-eld.x,u2.y+u3.y-eld.y};
	swap(ptn.a[1],ptn.a[3]); ptn.a[1]=5-ptn.a[1]; ptn.a[3]=5-ptn.a[3];
	if(!vst[id(ptn.a[1],ptn.a[2],ptn.a[3])]){
		dfs(u1,u2,u3,ptn);
		if(flag) return;
	}
	ptn.a[1]=5-ptn.a[1]; ptn.a[3]=5-ptn.a[3]; swap(ptn.a[1],ptn.a[3]);
	u1=eld;
	eld=u2;
	u2=(Node){u1.x+u3.x-eld.x,u1.y+u3.y-eld.y};
	swap(ptn.a[1],ptn.a[2]); ptn.a[1]=5-ptn.a[1]; ptn.a[2]=5-ptn.a[2];
	if(!vst[id(ptn.a[1],ptn.a[2],ptn.a[3])]){
		dfs(u1,u2,u3,ptn);
		if(flag) return;
	}
	ptn.a[1]=5-ptn.a[1]; ptn.a[2]=5-ptn.a[2]; swap(ptn.a[1],ptn.a[2]);
	u2=eld;
	eld=u3;
	u3=(Node){u2.x+u1.x-eld.x,u2.y+u1.y-eld.y};
	swap(ptn.a[2],ptn.a[3]); ptn.a[2]=5-ptn.a[2]; ptn.a[3]=5-ptn.a[3];
	if(!vst[id(ptn.a[1],ptn.a[2],ptn.a[3])]){
		dfs(u1,u2,u3,ptn);
		if(flag) return;
	}
	ptn.a[2]=5-ptn.a[2]; ptn.a[3]=5-ptn.a[3]; swap(ptn.a[2],ptn.a[3]);
	u1=eld;
}
bool eq(ld x,ld y){
	if(x-y>ERR) return 0;
	if(y-x>ERR) return 0;
	return 1;
}
bool cmp(const ll&x,const ll&y){
	return abs(x)<abs(y);
}
ll sqrr(ll x){
	return x*x;
}
ll gcd(ll x,ll y){
	if(!y) return x;
	return gcd(y,x%y);
}
void input(){
	for(ll i=0;i<N;i++) vst[i]=0;
	flag=0;
	for(ll i=1;i<=3;i++) scanf("%lld %lld",&p[i].x,&p[i].y);
	for(ll i=1;i<=3;i++) scanf("%lld %lld",&q[i].x,&q[i].y);
}
void solve(){
	pa[0]=p[1].x-p[2].x; pa[1]=p[2].x-p[3].x; pa[2]=p[1].x-p[3].x;
	qa[0]=q[1].x-q[2].x; qa[1]=q[2].x-q[3].x; qa[2]=q[1].x-q[3].x;
	sort(pa,pa+3,cmp); sort(qa,qa+3,cmp);
	for(ll i=0;i<3;i++)
		if(abs(pa[i])!=abs(qa[i])){
			printf("No\n");
			return;
		}
	pa[0]=p[1].y-p[2].y; pa[1]=p[2].y-p[3].y; pa[2]=p[1].y-p[3].y;
	qa[0]=q[1].y-q[2].y; qa[1]=q[2].y-q[3].y; qa[2]=q[1].y-q[3].y;
	sort(pa,pa+3,cmp); sort(qa,qa+3,cmp);
	for(ll i=0;i<3;i++)
		if(abs(pa[i])!=abs(qa[i])){
			printf("No\n");
			return;
		}
	dfs(p[1],p[2],p[3],(Node2){{0,0,1,2}});
	if(!flag){
		printf("No\n");
		return;
	}
//	printf("(%lld,%lld)->(%lld,%lld)\n",p[1].x,p[1].y,q[1].x,q[1].y);
	vec=(Vec){q[1].x-p[1].x,q[1].y-p[1].y};
	vecL=(Vec){p[2].x+p[3].x-2*p[1].x,p[2].y+p[3].y-2*p[1].y};
	vecR=(Vec){2*p[2].x-p[1].x-p[3].x,2*p[2].y-p[1].y-p[3].y};
	ll v1=vecR.y*vecL.x-vecR.x*vecL.y,v2=vec.y*vecL.x-vec.x*vecL.y;
	if(v1==0){
		if(v2!=0) printf("No\n");
		else if(vec.x!=gcd(vecL.x,vecR.x)) printf("No\n");
		else printf("Yes\n");
	}else{
		if(v2%v1!=0){
			printf("No\n");
			return;
		}
		ll y=v2/v1;
		v1=vecL.x; v2=vec.x-vecR.x*y;
		if(v1==0){
			v1=vecL.y;
			v2=vec.y-vecR.y*y;
		}
		if(v2%v1!=0) printf("No\n");
		else printf("Yes\n");
	}
}
int main(){
	ll T; scanf("%lld",&T);
	for(ll t=1;t<=T;t++){
		input();
		solve();
	}
	return 0;
}

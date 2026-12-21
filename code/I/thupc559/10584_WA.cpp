#include<bits/stdc++.h>
#define N 27
#define id(a,b,c) (9*a+3*b+c)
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
	if(u3.x-u1.x!=q[3].x-q[1].x) return 0;
	if(u2.x-u3.x!=q[2].x-q[3].x) return 0;
	if(u1.y-u2.y!=q[1].y-q[2].y) return 0;
	if(u3.y-u1.y!=q[3].y-q[1].y) return 0;
	if(u2.y-u3.y!=q[2].y-q[3].y) return 0;
	return 1;
}
void dfs(Node u1,Node u2,Node u3,Node2 ptn){
	vst[id(ptn.a[1],ptn.a[2],ptn.a[3])]=1;
//	printf("(%lld,%lld) (%lld,%lld) (%lld,%lld)\n",u1.x,u1.y,u2.x,u2.y,u3.x,u3.y);
	if(ok(u1,u2,u3)){
//		printf("ed\n");
		p[1]=u1; p[2]=u2; p[3]=u3;
		flag=1; return;
	}
	Node eld=u1;
	u1=(Node){u2.x+u3.x-eld.x,u2.y+u3.y-eld.y};
	swap(ptn.a[1],ptn.a[3]);
	if(!vst[id(ptn.a[1],ptn.a[2],ptn.a[3])]){
		dfs(u1,u2,u3,ptn);
		if(flag) return;
	}
	swap(ptn.a[1],ptn.a[3]);
	u1=eld;
	eld=u2;
	u2=(Node){u1.x+u3.x-eld.x,u1.y+u3.y-eld.y};
	swap(ptn.a[1],ptn.a[2]);
	if(!vst[id(ptn.a[1],ptn.a[2],ptn.a[3])]){
		dfs(u1,u2,u3,ptn);
		if(flag) return;
	}
	swap(ptn.a[1],ptn.a[2]);
	u2=eld;
	eld=u3;
	u3=(Node){u2.x+u1.x-eld.x,u2.y+u1.y-eld.y};
	swap(ptn.a[2],ptn.a[3]);
	if(!vst[id(ptn.a[1],ptn.a[2],ptn.a[3])]){
		dfs(u1,u2,u3,ptn);
		if(flag) return;
	}
	swap(ptn.a[2],ptn.a[3]);
	u3=eld;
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
		else if((!vecL.x)&&(!vecR.x)){
			if(vec.x==0){
				if((!vecL.y)&&(!vecR.y)){
					if(vec.y==0) printf("Yes\n");
					else printf("No\n");
				}else if((!vecL.y)||(!vecR.y)){
					v1=vecL.y+vecR.y; v2=vec.y;
					if(v2%v1==0) printf("Yes\n");
					else printf("No\n");
				}else{
					if(vec.y%gcd(vecL.y,vecR.y)==0) printf("Yes\n");
					else printf("No\n");
				}
			}else printf("No\n");
		}else if((!vecL.x)||(!vecR.x)){
			v1=vecL.x+vecR.x; v2=vec.x;
			if(v2%v1==0) printf("Yes\n");
			else printf("No\n");
		}else{
			if(vec.x%gcd(vecL.x,vecR.x)==0) printf("Yes\n");
			else printf("No\n");
		}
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

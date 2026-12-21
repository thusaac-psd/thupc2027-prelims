#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=2e5+10;
const int mod=1e9+7;
#define inf 1e9
inline int read(){
	int x=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=(x<<1)+(x<<3)+c-'0';c=getchar();}
	return x*f;
}
int T,n,m;
struct node{
	int x,y;
}a1,b1,c1,a2,b2,c2,prd,X,Y;
node nxt(node a,node b,node c){
	return (node){b.x+c.x-a.x,b.y+c.y-a.y};
}
inline bool prl(node a,node b,node u,node v){
	if(a.x-u.x!=b.x-v.x||a.y-u.y!=b.y-v.y)return false;
//	if(abs(a.x-u.x)%prd.x)return false;
//	if(abs(a.y-u.y)%prd.y)return false;
	return true;
}
inline bool chk(node a,node b,node c){
	if(prl(a,b,a2,b2)&&prl(b,c,b2,c2)&&prl(a,c,a2,c2))return true;
	return false;
}
inline bool Chk(node a){
//	if(prd.x==0&&a2.x!=a.x)return false;
//	if(prd.y==0&&a2.y!=a.y)return false;
//	if((prd.x!=0&&abs(a2.x-a.x)%prd.x!=0)||(prd.y!=0&&abs(a2.y-a.y)%prd.y!=0))return false;
	int z1=a2.x-a.x,z2=a2.y-a.y;
	int A=X.y*Y.x-X.x*Y.y;
	int B=z1*X.y-z2*X.x;
	int C=X.x*Y.y-X.y*Y.x;
	int D=z1*Y.y-z2*Y.x;
	A=abs(A),B=abs(B),C=abs(C),D=abs(D);
	if(A==0&&B!=0)return false;
	if(A!=0&&B%A!=0)return false;
	if(C==0&&D!=0)return false;
	if(C!=0&&D%C!=0)return false;
	return true;
}
signed main(){
	T=read();
	while(T--){
		a1.x=read(),a1.y=read();
		b1.x=read(),b1.y=read();
		c1.x=read(),c1.y=read();
		a2.x=read(),a2.y=read();
		b2.x=read(),b2.y=read();
		c2.x=read(),c2.y=read();
		node an=nxt(a1,b1,c1);
		node bn=nxt(b1,an,c1);
		node ann=nxt(an,c1,bn);
		node bnn=nxt(b1,a1,c1);
		node cn=nxt(c1,b1,an);
		node bnnn=nxt(b1,cn,an);
		node annn=nxt(an,cn,bnnn);
		prd=(node){abs(ann.x-annn.x),abs(ann.y-annn.y)};
		X=(node){a1.x-ann.x,a1.y-ann.y};
		Y=(node){a1.x-annn.x,a1.y-annn.y};
		if(!Chk(a1)&&!Chk(an)){puts("No");continue;}
//		printf("%d %d %d %d %d %d %d %d\n",an.x,an.y,bn.x,bn.y,ann.x,ann.y,bnn.x,bnn.y);
//		puts(chk(a1,b1,c1)?"Yes":"No");
		if(chk(a1,b1,c1)||chk(an,b1,c1)||chk(an,bn,c1)||chk(ann,bn,c1)||chk(ann,bnn,c1)||chk(a1,bnn,c1))puts("Yes");
		else puts("No"); 
	}
	return 0;
}
/*
1
0 0 1 0 0 1
1 0 2 0 1 1
*/
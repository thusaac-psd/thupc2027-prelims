#include<bits/stdc++.h>
#define int long long
#define double long double
using namespace std;
inline int read(){char c=getchar();int f=1,ans=0;while(c<48||c>57) f=(c==45?f=-1:1),c=getchar();while(c>=48&&c<=57) ans=(ans<<1)+(ans<<3)+(c^48),c=getchar();return ans*f;}
inline int get(int x1,int y1,int x2,int y2,int x3,int y3){
	return (x2-x1)*(y3-y1)-(y2-y1)*(x3-x1);
}
const double eps=1e-6;
struct node{
	double x,y;
	node operator *(const int &xx) const{return {x*xx,y*xx};}
	node operator +(const node &xx) const{return {x+xx.x,y+xx.y};}
	bool operator ==(const node &xx) const{return fabs(xx.x-x)<eps&&fabs(xx.y-y)<eps;} 
};
int p[3];
inline bool check(int x1,int y1,int x2,int y2,int x3,int y3,int u1,int v1,int u2,int v2,int u3,int v3){
	int x=get(x1,y1,x2,y2,x3,y3),y=get(u1,v1,u2,v2,u3,v3);
	int k;
	if (x>=0&&y>=0||x<=0&&y<=0) k=1;else k=-1;
	if (k==-1) return 0;
	double mx=1.0*(x1+x2+x3)/3,my=1.0*(y1+y2+y3)/3;
	double nx=1.0*(u1+u2+u3)/3,ny=1.0*(v1+v2+v3)/3;
//	cout <<mx<<" "<<my<<" "<<nx<<" "<<ny<<endl;
	node a={x1-mx,y1-my},b={x2-mx,y2-my},c={x3-mx,y3-my};
	node ap={u1-nx,v1-ny},bp={u2-nx,v2-ny},cp={u3-nx,v3-ny};
//	cout <<a.x<<" "<<a.y<<" "<<b.x<<" "<<b.y<<" "<<c.x<<" "<<c.y<<endl;
//	cout <<ap.x<<" "<<ap.y<<" "<<bp.x<<" "<<bp.y<<" "<<cp.x<<" "<<cp.y<<endl;
	vector<node>tmp1={a,b,c},tmp2={ap*k,bp*k,cp*k};
	for (int i=0;i<3;i++) p[i]=i;
	bool fl=0;
	do{
		bool ffl=1;
		for (int i=0;i<3;i++) if (!(tmp1[i]==tmp2[p[i]])) ffl=0;
		if (ffl) fl=1;
	}while(next_permutation(p,p+3));
	if (!fl) return 0;
//	puts("dd");
	node dx={nx-mx,ny-my};
//	cout <<dx.x<<" "<<dx.y<<endl; 
	double tmp=a.x*b.y-a.y*b.x;
	double p=(dx.x*b.y-dx.y*b.x)/tmp,q=(dx.y*a.x-dx.x*a.y)/tmp;
	if (!(fabs(p-round(p))<eps&&fabs(q-round(q))<eps)) return 0;
	int pp=round(p),qq=round(q);
//	cout <<pp<<" "<<qq<<endl;
//	if ((a*pp)+(b*qq)==dx) puts("ac");
	return pp%3==0&&qq%3==0;
}
bool fl=0;
void dfs(int s,int x1,int y1,int x2,int y2,int x3,int y3,int u1,int v1,int u2,int v2,int u3,int v3){
	if (s>=3) return ;
	fl|=check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3);
	dfs(s+1,x2+x3-x1,y2+y3-y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3);
	dfs(s+1,x1,y1,x1+x3-x2,y1+y3-y2,x2,y3,u1,v1,u2,v2,u3,v3);
	dfs(s+1,x1,y1,x2,y2,x1+x2-x3,y1+y2-y3,u1,v1,u2,v2,u3,v3);
}
inline void solve(){
	int x1=read(),y1=read(),x2=read(),y2=read(),x3=read(),y3=read();
	int u1=read(),v1=read(),u2=read(),v2=read(),u3=read(),v3=read();
	int x=get(x1,y1,x2,y2,x3,y3),y=get(u1,v1,u2,v2,u3,v3);
	int k;
	if (x>=0&&y>=0||x<=0&&y<=0) k=1;else k=-1;
	if (k==1) return puts(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3)?"Yes":"No"),void();
	if (k==-1){
		fl=0;
		dfs(0,x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3);
		puts(fl?"Yes":"No");
	}
}
main(){
	int T=read();
	while(T--) solve(); 
    return 0;
}

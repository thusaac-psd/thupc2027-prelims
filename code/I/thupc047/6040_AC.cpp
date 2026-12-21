#include<bits/stdc++.h>
using namespace std;
#define int __int128 
#define y1 asdf
#define y2 setg
#define x1 sdgg
#define x2 ewrg
inline int read(){
	int x=0,f=1;
	char c;
	while((c=getchar())<'0'||c>'9')if(c=='-')f=-f;
	while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return x*f;
}
int T=1;
inline bool check(int x1,int y1,int x2,int y2,int x3,int y3,int u1,int v1,int u2,int v2,int u3,int v3){
//	cerr<<x1<<' '<<y1<<' '<<x2<<' '<<y2<<' '<<x3<<' '<<y3<<'\n';
//	cerr<<u1<<' '<<v1<<' '<<u2<<' '<<v2<<' '<<u3<<' '<<v3<<'\n';
	if(x2-x1!=u2-u1||x3-x1!=u3-u1||y2-y1!=v2-v1||y3-y1!=v3-v1)return false; 
	x2-=x1,y2-=y1,x3-=x1,y3-=y1,u1-=x1,v1-=y1;
	if(x2*y3==y2*x3||(u1*y3-v1*x3)%(x2*y3-y2*x3)!=0||(u1*y2-v1*x2)%(x3*y2-x2*y3)!=0)return false;
	int k1=(u1*y3-v1*x3)/(x2*y3-y2*x3),k2=(u1*y2-v1*x2)/(x3*y2-x2*y3); 
//	cerr<<(signed)k1<<' '<<(signed)k2<<'\n';
	if((k1-k2)%3==0)return true;
	return false;
}
inline void solve()
{
	int x1=read(),y1=read(),x2=read(),y2=read(),x3=read(),y3=read();
	int u1=read(),v1=read(),u2=read(),v2=read(),u3=read(),v3=read();
	if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void();
	x2=x1+x3-x2,y2=y1+y3-y2;
	if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void();
	x1=x2+x3-x1,y1=y2+y3-y1;
	if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void();
	x3=x1+x2-x3,y3=y1+y2-y3;
	if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void();
	x2=x1+x3-x2,y2=y1+y3-y2;
	if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void();
	x1=x2+x3-x1,y1=y2+y3-y1;
	if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void();
	x3=x1+x2-x3,y3=y1+y2-y3;
	if(check(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return cout<<"Yes\n",void();
	cout<<"No\n";
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	T=read();
	while(T--)solve();
	return 0;
}
/*
1
1 1 2 4 3 5
0 10 -2 6 -1 7


7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0
*/
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
template <typename T> inline void read(T& x) {
	x=0;T f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9') {if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	x=x*f;
	return;
}
template <typename T,typename ...Arg>void read(T& x,Arg& ...arg){
	read(x);
	read(arg...);
}
template <typename T>void write(T x) {
	if(x<0)putchar('-'),x=-x;
	if(x<10)putchar(x+'0');
	else write(x/10),putchar(x%10+'0');
}
template <typename T,typename ...Arg>void write(T& x,Arg& ...arg){
	write(x);
	putchar(' ');
	write(arg...);
}
#define MAXN 10
#define int long long
int T;
struct Node{
	int x,y;
	Node operator+(const Node& a)const{
		return (Node){x+a.x,y+a.y};
	}
	Node operator-(const Node& a)const{
		return (Node){x-a.x,y-a.y};
	}
	Node operator*(const int& a)const{
		return (Node){x*a,y*a};
	}
	Node operator/(const int& a)const{
		return (Node){x/a,y/a};
	}
	bool operator==(const Node& a)const{
		return x==a.x&&y==a.y;
	}
}node[MAXN];
int calc(Node a,Node b){
	return a.x*b.y-a.y*b.x;
}
int p[6][4]={
	{0,1,2,1},
	{1,2,0,1},
	{2,0,1,1},
	{0,2,1,-1},
	{1,0,2,-1},
	{2,1,0,-1}
};
signed main(){
	read(T);
	while(T--){
		for(int i=0;i<6;i++) read(node[i].x,node[i].y);
		Node u=node[1]-node[0];
		Node v=node[2]-node[0];
		Node w=node[3]-node[0];
		int d=calc(u,v);
		int x=calc(w,v),y=calc(u,w);
		if(x%d||y%d){
			puts("No");
			continue;
		}
		x/=d,y/=d;
		if((x%3-y%3)%3){
			puts("No");
			continue;
		}
		bool f=0;
		for(int i=0;i<6;i++){
			int a=p[i][0],b=p[i][1],c=p[i][2],s=p[i][3];
			if((node[b]-node[a])*s==node[4]-node[3]&&(node[c]-node[a])*s==node[5]-node[3]){
				f=1;
				break;
			}
		}
		if(f) puts("Yes");
		else puts("No");
	}
	return 0;
}
/*
A B C
B+C-A B+C-C B+C-B
t-A t-C t-B
A-A B-A C-A
0 u(B-A) v(C-A)
u+v u v
0 1 2
*/
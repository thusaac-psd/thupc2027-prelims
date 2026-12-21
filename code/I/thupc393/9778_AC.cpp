#include<bits/stdc++.h>
#define int long long
#define lint __int128
#define double long double
#define pii pair<int,int>
#define pb push_back
#define mkp make_pair
#define fi first
#define se second

using namespace std;

int T;

struct node{
	int x,y;
	node operator+(const node &b)const{return (node){x+b.x,y+b.y};}
	node operator-(const node &b)const{return (node){x-b.x,y-b.y};}
	node operator*(const int &k)const{return (node){k*x,k*y};}
	bool operator==(const node &b)const{return x==b.x&&y==b.y;}
}a,b,c,d,e,f;

struct tri{
	node a,b,c;
	tri f_a()const{
		node _a;
		_a.x=b.x+c.x-a.x;
		_a.y=b.y+c.y-a.y;
		return (tri){_a,b,c};
	}
	tri f_b()const{
		node _b;
		_b.x=a.x+c.x-b.x;
		_b.y=a.y+c.y-b.y;
		return (tri){a,_b,c};
	}
	tri f_c()const{
		node _c;
		_c.x=a.x+b.x-c.x;
		_c.y=a.y+b.y-c.y;
		return (tri){a,b,_c};
	}
}t[1010],tt;

int tot;

inline int read(){
	int ret=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')ret=ret*10+(ch&15),ch=getchar();
	return ret*f;
}

bool _chk(tri p,tri q){
	node d_a=p.a-q.a,d_b=p.b-q.b,d_c=p.c-q.c;
	return d_a==d_b&&d_a==d_c;
}

int tmp[8];

void dfs(int stp){
	if(stp>4)return;
	for(int i=1;i<=3;i++){
		tmp[stp]=i;
		tri t_k=t[0];
		for(int j=1;j<=stp;j++){
			if(tmp[j]==1)t_k=t_k.f_a();
			if(tmp[j]==2)t_k=t_k.f_b();
			if(tmp[j]==3)t_k=t_k.f_c();
		}
		t[++tot]=t_k;
		dfs(stp+1);
	}
}

void _solve(){
	tot=0;
	a.x=read(),a.y=read(),b.x=read(),b.y=read(),c.x=read(),c.y=read();
	d.x=read(),d.y=read(),e.x=read(),e.y=read(),f.x=read(),f.y=read();
	t[0]=(tri){a,b,c},tt=(tri){d,e,f};
	dfs(1);
	for(int i=0;i<=tot;i++){
		if(_chk(t[i],tt)){
			node alpha=t[i].b-t[i].a,beta=t[i].c-t[i].a;
			node D=tt.a-t[i].a;
			int rhs=D.x*alpha.y-D.y*alpha.x;
			int lft=beta.x*alpha.y-alpha.x*beta.y;
			if(rhs%lft==0){
				int l=rhs/lft;
				int Rhs=D.x*beta.y-D.y*beta.x;
				int Lft=alpha.x*beta.y-beta.x*alpha.y;
				if(Rhs%Lft==0){
					int k=Rhs/Lft;
					if((k+l*2)%3==0){
//						printf("Start: (%lld, %lld) (%lld, %lld) (%lld, %lld)\n",t[i].a.x,t[i].a.y,t[i].b.x,t[i].b.y,t[i].c.x,t[i].c.y);
//						printf("alpha = (%lld, %lld), beta = (%lld, %lld)\n",alpha.x,alpha.y,beta.x,beta.y);
//						printf("k = %lld, l = %lld\n",k,l);
						printf("Yes\n");
						return;
					}
				}
			}
		}
	}
	printf("No\n");
}

signed main(){
	T=read();
	while(T--)_solve();
	return 0;
}


/*

9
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

0 0 1 0 0 1
8 -4 9 -4 8 -3

0 0 1 0 0 1
0 0 0 1 0 2

*/
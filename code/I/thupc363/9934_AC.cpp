#include<bits/stdc++.h>
#define fi first
#define se second
using namespace std;
using ll=__int128;
using pii=pair<int,int>;
inline void read(auto &a){
	a=0;register char c=getchar();bool ff=0;
	while(c<'0'||'9'<c){if(c=='-') ff=1;c=getchar();}
	while('0'<=c&&c<='9'){a=(a<<3)+(a<<1)+(c^48);c=getchar();}
	if(ff) a=-a;
}
inline void write(auto a){
	if(a<0) putchar('-'),a=-a;
	if(a>9) write(a/10);
	putchar(a%10^48);
}
inline void write(auto a,char c){
	write(a);putchar(c);
}
namespace SHEEP{
	struct node{
		ll x,y;
		void Read(){
			read(x);read(y);
		}
		friend node operator + (node a,node b){
			return {a.x+b.x,a.y+b.y};
		}
		friend node operator - (node a,node b){
			return {a.x-b.x,a.y-b.y};
		}
		friend bool operator == (node a,node b){
			return a.x==b.x&&a.y==b.y;
		}
		friend node operator * (node a,ll b){
			return {a.x*b,a.y*b};
		}
	};
	ll gcd(ll x,ll y){
		return y?gcd(y,x%y):x;
	}
	struct Node{
		node x,y,z;
		void Read(){
			x.Read();y.Read();z.Read();
		}
		void ps(int op){
			if(op==0) x=y+z-x;
			if(op==1) y=x+z-y;
			if(op==2) z=x+y-z;
		}
		friend bool operator == (Node a,Node b){
			bool ff=a.x-a.y==b.x-b.y&&a.y-a.z==b.y-b.z&&a.z-a.x==b.z-b.x;
			if(!ff) return 0;node p=a.x-b.x,x1=(a.x-a.y)*3,x2=(a.y-a.z)*3;
			if(p.x==0&&p.y==0) return 1;
			if(x1.x!=0&&x1.y!=0&&p.x%x1.x==0&&p.y%x1.y==0&&p.x/x1.x==p.y/x1.y) return 1;
			if(x2.x!=0&&x2.y!=0&&p.x%x2.x==0&&p.y%x2.y==0&&p.x/x2.x==p.y/x2.y) return 1;
			if(p.x==0&&x1.x==0&&x2.x==0){
				ll d=gcd(x1.y,x2.y);
				if(d!=0&&p.y%d==0) return 1;
				else return 0;
			}
			if(p.y==0&&x1.y==0&&x2.y==0){
				ll d=gcd(x1.x,x2.x);
				if(d!=0&&p.x%d==0) return 1;
				else return 0;
			}
			if(x1.x==0){
				if(x1.y==0||x2.x==0) return 0;
				if(p.x%x2.x!=0) return 0;
				p.y-=p.x/x2.x*x2.y;
				if(p.y%x1.y!=0) return 0;
				else return 1;
			}
			if(x1.y==0){
				if(x2.y==0) return 0;
				if(p.y%x2.y!=0) return 0;
				p.x-=p.y/x2.y*x2.x;
				if(p.x%x1.x!=0) return 0;
				else return 1;
			}
			if(x2.x==0){
				if(x2.y==0||x1.x==0) return 0;
				if(p.x%x1.x!=0) return 0;
				p.y-=p.x/x1.x*x1.y;
				if(p.y%x2.y!=0) return 0;
				else return 1;
			}
			if(x2.y==0){
				if(x1.y==0) return 0;
				if(p.y%x1.y!=0) return 0;
				p.x-=p.y/x1.y*x1.x;
				if(p.x%x2.x!=0) return 0;
				else return 1;
			}
			if(x2.x*x1.y==x1.x*x2.y){
				ll dx=gcd(x1.x,x2.x),dy=gcd(x1.y,x2.y);
				if(dx==0||dy==0) return 0;
				if(p.x%dx!=0||p.y%dy!=0) return 0;
				if(p.x/dx!=p.y/dy) return 0;
				else return 1;
			}
			ll W1=(x2.x*x1.y-x1.x*x2.y),W2=p.x*x1.y-p.y*x1.x;
			if(W2%W1!=0) return 0;
			ll Y=W2/W1;
			if((p.x-Y*x2.x)%x1.x!=0) return 0;
			if((p.y-Y*x2.y)%x1.y!=0) return 0;
			if((p.x-Y*x2.x)/x1.x!=(p.y-Y*x2.y)/x1.y) return 0;
			else return 1;
		}
	}; 
	bool dfs(Node a,Node b,int x){
		if(a==b) return 1;
		if(x==5) return 0;
		Node aa;
		for(int i=0;i<3;i++){
			aa=a;aa.ps(i);
			if(dfs(aa,b,x+1)) return 1;
		}
		return 0; 
	}
	void solve(){
		Node a,b;a.Read();b.Read();
		printf("%s\n",dfs(a,b,0)?"Yes":"No");
	}
}
int main(){
//	int _=clock();
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	int T=1;
	read(T);
	while(T--) SHEEP::solve();
//	cerr<<clock()-_<<endl;
	return 0;
}


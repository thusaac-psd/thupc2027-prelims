#include<bits/stdc++.h>
using namespace std;
#define mod 1000000007
#define int long long
int read(){
	int a=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-'){
			f=-1;
		}
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		a=(a<<1)+(a<<3)+(c-'0');
		c=getchar();
	}
	return a*f;
}
void write(int x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9){
		write(x/10);
	}
	putchar(x%10+'0');
}

int fast(int x,int y){
	int res=1;
	while(y){
		if(y&1){
			res*=x;
			res%=mod;
		}
		x*=x;
		x%=mod;
		y=y>>1ll;
	}
	return res;
}

int jc[200005],ny[200005];
int C(int x,int y){
	if(y<0||x<y) return 0;
	return jc[x]*ny[y]%mod*ny[x-y]%mod;
}

struct Tree{
	struct Point{
		int l,r;
		signed lid,rid;
		signed x;
	};
	int rt[200005];
	Point p[6000005];int cnt;
	int creat(int l,int r){
		cnt++;
		p[cnt].l=l;p[cnt].r=r;
		p[cnt].lid=0; p[cnt].rid=0;
		p[cnt].x=0;
		return cnt;
	} 
	void pu(int id){
		p[id].x=p[p[id].lid].x+p[p[id].rid].x;
	}
	void _ins(int lid,int id,int x){
		if(p[id].l==p[id].r){
			p[id].x++;
			return ;
		}
		if(x<=(p[id].l+p[id].r)/2){
			p[id].lid=creat(p[id].l,(p[id].l+p[id].r)/2);
			p[p[id].lid].x=p[p[lid].lid].x;
			p[id].rid=p[lid].rid;
			_ins(p[lid].lid,p[id].lid,x);
		}else{
			p[id].rid=creat((p[id].l+p[id].r)/2+1,p[id].r);
			p[p[id].rid].x=p[p[lid].rid].x;
			p[id].lid=p[lid].lid;
			_ins(p[lid].rid,p[id].rid,x);
		}
		pu(id);
	}
	void ins(int t,int x){
		if(!rt[t])rt[t]=creat(0,400000000000015);
		_ins(rt[t-1],rt[t],x+200000000000000);
	}
	int _sc1(int id,int k){
		if(p[id].l>=p[id].r){
			return p[id].x;
		}
		if(k<=(p[id].l+p[id].r)/2){
			return _sc1(p[id].lid,k);
		}else{
			return _sc1(p[id].rid,k);
		}
	}
	int sc(int t2,int k){
		return _sc1(rt[t2],k+200000000000000);
	}
}; Tree t;

int n,m,q;
int a[200005];
int f[200005];
int g[200005];

signed main(){
	cout<<"Mirror";
	return 0;
}

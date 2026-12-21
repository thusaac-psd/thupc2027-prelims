#include<iostream>
#include<algorithm>
#include<random>
#include<cstring>
#include<cmath>
#include<unordered_map>
#include<set>
#include<queue>
#include<assert.h>
#include<complex>
using namespace std;
namespace KitoTaisu{
	char *p1,*p2,buf[32769];
	#define nc() ((p1==p2&&(p2=(p1=buf)+fread(buf,1,32767,stdin),p1==p2))?EOF:*p1++)
	template<typename ra>
	ra read(){
		ra x=0,f=1;
		char ch=nc();
		while(ch<48||ch>57){
			if(ch=='-')f=-1;
			ch=nc();
		}
		while(47<ch&&ch<58){
			x=(x<<3)+(x<<1)+(ch^48);
			ch=nc();
		}
		return x*f;
	}
	template<typename ra>
	ra readmod(ra mod){
		ra x=0,f=1;
		char ch=nc();
		while(ch<48||ch>57){
			if(ch=='-')f=-1;
			ch=nc();
		}
		while(47<ch&&ch<58){
			x=(x<<3)+(x<<1)+(ch^48);
			x%=mod;
			ch=nc();
		}
		return x*f;
	}
	int readstr(char* str,char vl='a',char vr='z'){
		int len=0;
		char ch=nc();
		while(ch<vl||ch>vr){
			ch=nc();
		}
		while(vl<=ch&&ch<=vr){
			str[len++]=ch;
			ch=nc();
		}
		str[len]=0;
		return len;
	}
	char readchar(char vl='a',char vr='z'){
		char ch=nc();
		while(ch<vl||ch>vr){
			ch=nc();
		}
		return ch;
	}
}
using KitoTaisu::read;
using KitoTaisu::readmod;
using KitoTaisu::readstr;
using KitoTaisu::readchar;
int t,n,tot,op[200002],v1[200002],v2[200002],v3[200002];
long long rk,sum,nd,a[200002],f[63][40],g[63][40],p2[63],p3[40];
set<int> st[63][40];
struct Chtholly{
	int i,j;
	long long k;
};
Chtholly rs(long long x){
	Chtholly ret=(Chtholly){0,0,0};
	while(x%2==0)++ret.i,x/=2; 
	while(x%3==0)++ret.j,x/=3; 
	ret.k=x;
	//printf("Algebra %d %d %lld\n",ret.i,ret.j,ret.k);
	return ret;
}
Chtholly bs,tmp;
bool mark;
int main(){
	p2[0]=p3[0]=1;
	for(int i=1;i<62;++i)p2[i]=p2[i-1]*2;
	for(int i=1;i<39;++i)p3[i]=p3[i-1]*3;
	t=read<int>();
	while(t--){
		sum=0,mark=1,tot=0;
		for(int i=0;i<62;++i)for(int j=0;j<40;++j)st[i][j].clear(),f[i][j]=g[i][j]=0;
		n=read<int>();
		for(int i=1;i<=n;++i)a[i]=read<long long>(),sum+=a[i];
		bs=rs(sum);
		rk=bs.k;
		for(int i=1;i<=n;++i){
			tmp=rs(a[i]);
			if(tmp.k!=rk||tmp.i>bs.i||tmp.j>bs.j){
				mark=0;
				break;
			}
			st[tmp.i][tmp.j].insert(i);
		}
		if(!mark){
			printf("No\n");
			continue;
		}
		for(int j=bs.j;j>=0;--j){
			for(int i=bs.i;i>=0;--i){
				nd=f[i][j]+g[i][j]+(i==bs.i&&j==bs.j)-st[i][j].size();
				//printf("Chtholly %d %d %lld %lld %lld\n",i,j,f[i][j],g[i][j],nd);
				if(i==0&&j==0){
					if(nd)mark=0;
					break;
				}
				if(nd<0){
					mark=0;
					break;
				}
				if(i==0){
					f[i][j-1]+=3*nd;
					nd=0;
					continue;
				}
				else if(j==0){
					g[i-1][j]+=2*nd;
					nd=0;
					continue;
				}
				long long ts=0;
				for(int p=0;p<i;++p)ts+=(st[p][j].size()-f[p][j])*p2[p],ts=max(ts,0ll);
				long long num=(ts+p2[i]-1)/p2[i];
				nd-=num;
				g[i-1][j]+=num*2;
				if(nd<0){
					mark=0;
					break;
				}
				f[i][j-1]+=nd*3;
				nd=0;
			}
			if(!mark)break;
		}
		if(!mark){
			printf("No\n");
			continue;
		}
		printf("Yes\n");
		for(int i=0;i<=bs.i;++i){
			for(int j=0;j<=bs.j;++j){
				while(f[i][j]){
					set<int>::iterator it=st[i][j].begin();
					st[i][j+1].insert(*it);
					op[++tot]=3;
					v1[tot]=*it,it=st[i][j].erase(it);
					v2[tot]=*it,it=st[i][j].erase(it);
					v3[tot]=*it,st[i][j].erase(it);
					f[i][j]-=3;
				}
				while(g[i][j]){
					set<int>::iterator it=st[i][j].begin();
					st[i+1][j].insert(*it);
					op[++tot]=2;
					v1[tot]=*it,it=st[i][j].erase(it);
					v2[tot]=*it,st[i][j].erase(it);
					g[i][j]-=2;
				}
			}
		}
		printf("%d\n",tot);
		for(int i=1;i<=tot;++i){
			printf("%d ",op[i]);
			if(op[i]==3)printf("%d %d %d\n",v1[i],v2[i],v3[i]);
			else printf("%d %d\n",v1[i],v2[i]);
		}
	}
	return 0;
}
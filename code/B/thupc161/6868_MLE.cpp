/* 
 * Author: $%U%$
 * Time: $%Y%$-$%M%$-$%D%$ $%h%$:$%m%$:$%s%$
 */
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i,a,b) for(ll i=(a);i<=(b);i++)
#define per(i,a,b) for(ll i=(a);i>=(b);i--)
#define re(i,a,b) for(ll i=(a);i<(b);i++)
#define pe(i,a,b) for(ll i=(a);i>(b);i--)
#define getchar()(p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
char buf[1<<21],*p1=buf,*p2=buf;
template <typename T>
inline void read(T& r) {
	r=0;bool w=0; char ch=getchar();
	while(ch<'0'||ch>'9') w=ch=='-'?1:0,ch=getchar();
	while(ch>='0'&&ch<='9') r=r*10+(ch^48), ch=getchar();
	r=w?-r:r;
}
template <typename T>
inline void readupp(T& r){
	r=0;
	char ch=getchar();
	while(ch>'Z'||ch<'A')ch=getchar();
	r=ch;
}
template <typename T>
inline void readlow(T& r){
	r=0;
	char ch=getchar();
	while(ch>'z'||ch<'a')ch=getchar();
	r=ch;
}
template <typename T>
inline void readdig(T& r){
	r=0;
	char ch=getchar();
	while(ch>'9'||ch<'0')ch=getchar();
	r=ch-'0';
}
template <typename T>
inline void readvisi(T& r){
	r=0;
	char ch=getchar();
	while(ch>126||ch<33)ch=getchar();
	r=ch;
}
template <typename T>
inline ll readlowstr(T& r){
	ll n=0;
	char ch=getchar();
	while(ch>'z'||ch<'a')ch=getchar();
	while(ch<='z'&&ch>='a')r[++n]=ch-'a',ch=getchar();
	return n;
}
template <typename T>
inline ll readuppstr(T& r){
	ll n=0;
	char ch=getchar();
	while(ch>'Z'||ch<'A')ch=getchar();
	while(ch<='Z'&&ch>='A')r[++n]=ch-'A',ch=getchar();
	return n;
}
template <typename T>
inline ll readdigstr(T& r){
	ll n=0;
	char ch=getchar();
	while(ch>'9'||ch<'0')ch=getchar();
	while(ch<='9'&&ch>='0')r[++n]=ch-'0',ch=getchar();
	return n;
}
template <typename T>
inline ll readvisistr(T& r){
	ll n=0;
	char ch=getchar();
	while(ch>126||ch<33)ch=getchar();
	while(ch<=126&&ch>=33)r[++n]=ch,ch=getchar();
	return n;
}
const ll MOD=998244353;
ll gcd(ll A,ll B){return B?gcd(B,A%B):A;}
template<typename T>
void chkmax(T&A,T B){if(A<B)A=B;}
template<typename T>
void chkmin(T&A,T B){if(A>B)A=B;}
template<typename T>
T Madd(T A,T B){return A+B>=MOD?A+B-MOD:A+B;}
template<typename T>
T Msub(T A,T B){return A-B<0?A-B+MOD:A-B;}
template<typename T>
void MODed(T &A){A%=MOD;A+=(A<0?MOD:0);}
ll pw(ll A,ll B){
	ll res=1;
	while(B){
		if(B&1)res=res*A%MOD;
		A=A*A%MOD;
		B>>=1;
	}
	return res;
}
void _FILE(string s){
	freopen((s+".in").c_str(),"r",stdin);
	freopen((s+".out").c_str(),"w",stdout);
}
const ll N=150003,M=15000003,INF=2000000000000000007ll;
int n,m,p[N];
bool pp[M];
char s[M];
//vector<int> e1[M],e2[M];
int hd[M],nxt[M],V[M];
char W[M];
int cnt0=0;
void add(int u,int vv,int ww){
	cnt0++;
	nxt[cnt0]=hd[u],V[cnt0]=vv,W[cnt0]=ww;
	hd[u]=cnt0;
}
int fail[M],fa[M],dep[M];
char c[M];
int dfn[M][2],low[M][2],dfs_clock;
int cnt=1;
int lb,rb,mid;
queue<int> q;
bool Flag;
int X;
void dfs(int u,bool t){
	dfn[u][t]=++dfs_clock;
	low[u][t]=dfn[u][t];
	for(int j=hd[u];j;j=nxt[j]){
		if(dep[V[j]]>=X){
			if(!dfn[V[j]][pp[V[j]]])dfs(V[j],pp[V[j]]);
			low[u][t]=min(low[u][t],low[V[j]][pp[V[j]]]);
			if(!Flag)return;
		}
	}
	if(t){
		if(dep[fail[u]]>=X){
			if(!dfn[fail[u]][t])dfs(fail[u],t);
			low[u][t]=min(low[u][t],low[fail[u]][t]);
			if(!Flag)return;
		}
	}
	if(low[u][t]>=dfn[u][t]&&dfn[u][t]!=1){
		Flag=0;
		return;
	}
}
/*
bool check(int x){
	//cout<<"x:"<<x<<endl;
	X=x;
	dfs_clock=0;
	Flag=1;
	memset(dfn,0,sizeof(dfn));
	if(x>dep[p[1]])return 0;
	dfs(p[1],1);
	//rep(i,1,cnt)cout<<dfn[i]<<' '<<low[i]<<endl;
	if(!Flag)return 0;
	rep(i,1,n)if(!dfn[p[i]][1])return 0;
	return 1;
}*/
int main(){
	read(n);
	rep(i,1,n){
		m=readlowstr(s);
		int tmp=1;
		rep(j,1,m){
			bool flag=0;
			for(int k=hd[tmp];k;k=nxt[k]){
				if(W[k]==s[j]){
					flag=1;
					tmp=V[k];
					break;
				}
			}
			if(!flag){
				add(tmp,++cnt,s[j]);
				fa[cnt]=tmp;
				dep[cnt]=dep[tmp]+1;
				c[cnt]=s[j];
				tmp=cnt;
			}
		}
		p[i]=tmp;
		pp[tmp]=1;
	}
	//rep(i,1,n)cout<<p[i]<<" "<<dep[p[i]]<<endl;
	q.push(1);
	fail[1]=1;
	while(!q.empty()){
		int u=q.front();
		q.pop();
		for(int i=hd[u];i;i=nxt[i])q.push(V[i]);
		if(dep[u]<=1)fail[u]=1;
		else{
			int tmp=fail[fa[u]];
			bool flag=0;
			while(1){
				//cout<<tmp<<endl;
				for(int j=hd[tmp];j;j=nxt[j])if(W[j]==c[u]){
					flag=1;
					fail[u]=V[j];
					break;
				}
				if(flag)break;
				if(tmp==1)break;
				tmp=fail[tmp];
			}
			if(!flag)fail[u]=1;
		}
	}
	//rep(i,1,cnt)cout<<fail[i]<<" ";cout<<endl;
	lb=0,rb=dep[p[1]];
	while(lb<rb){
		mid=(lb+rb+1)/2;
		X=mid;
		dfs_clock=0;
		Flag=1;
		memset(dfn,0,sizeof(dfn));
		if(mid>dep[p[1]]){rb=mid-1;continue;}
		dfs(p[1],1);
		if(!Flag){rb=mid-1;continue;}
		bool fflag=1;
		rep(i,1,n)if(!dfn[p[i]][1]){fflag=0;break;}
		if(fflag)lb=mid;
		else rb=mid-1;
	}
	printf("%d",lb);
	return 0;
}

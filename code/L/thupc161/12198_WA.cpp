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
const ll MOD=1000000007;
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
const ll N=2003,M=3003,INF=2000000000000000007ll;
ll T,n,k,a[N],ans,dep[N],fa[N][12],fk[N],rt;
vector<ll> e[N];
void dfs0(ll u,ll F){
	dep[u]=dep[F]+1;
	fa[u][0]=F;
	rep(i,1,10)fa[u][i]=fa[fa[u][i-1]][i-1];
	re(i,0,e[u].size())if(e[u][i]!=F)dfs0(e[u][i],u);
}
ll cnt0=1;
map<ll,ll> conv;
ll tmp[N],ttmp;
vector<ll> sk[N],sk2[N];
void dfs00(ll u,ll F){
	if(u!=rt&&a[u]-dep[u]==a[rt]-dep[rt]){
		cnt0++;
		ans=(ans+pw(2,cnt0-2))%MOD;
	}
	re(i,0,e[u].size())if(e[u][i]!=F)dfs00(e[u][i],u);
	if(u!=rt&&a[u]-dep[u]==a[rt]-dep[rt]){
		cnt0--;
	}
}
bool cmp(const ll&A,const ll&B){return (a[A]-dep[A])<(a[B]-dep[B]);}
void dfs1(ll u,ll F){
	//cout<<"u:"<<u<<endl;
	//rep(i,1,ttmp)cout<<tmp[i]<<" ";cout<<endl;
	for(int j=0,k;j<sk2[u].size();){
		for(k=j;k<sk2[u].size()&&(a[sk2[u][k]]==a[sk2[u][j]]);k++);
			//cout<<j<<" "<<k<<endl;
			int ooo=a[sk2[u][j]]-dep[sk2[u][j]],ppp=conv[ooo];
			//cout<<ooo<<" "<<ppp<<endl;
			ans=(ans+MOD-tmp[ppp])%MOD;
			j=k;
	}
	//cout<<"---"<<endl;
	re(i,0,e[u].size())if(e[u][i]!=F){
		ll v=e[u][i];
		for(int j=0,k;j<sk[v].size();){
			for(k=j;k<sk[v].size()&&(a[sk[v][k]]==a[sk[v][j]]);k++);
			//cout<<j<<" "<<k<<endl;
			int ooo=a[sk[v][j]]-dep[sk[v][j]],ppp=conv[ooo];
			//cout<<ooo<<" "<<ppp<<endl;
			tmp[ppp]=(tmp[ppp]*(k-j+1))%MOD;
			j=k;
		}
	}
	//cout<<"tans:"<<ans<<endl;
	for(int j=0,k;j<sk2[u].size();){
		for(k=j;k<sk2[u].size()&&(a[sk2[u][k]]==a[sk2[u][j]]);k++);
			int ooo=a[sk2[u][j]]-dep[sk2[u][j]],ppp=conv[ooo];
			ans=(ans+tmp[ppp])%MOD;
			j=k;
	}
	//cout<<"tans:"<<ans<<endl;
	if(u==rt)ans=(ans+MOD-(ll)sk2[u].size())%MOD;
	//cout<<"tans:"<<ans<<endl;
	//rep(i,1,ttmp)cout<<tmp[i]<<" ";cout<<endl;
	re(i,0,e[u].size())if(e[u][i]!=F){
		ll v=e[u][i];
		for(int j=0,k;j<sk[v].size();){
			for(k=j;k<sk[v].size()&&(a[sk[v][k]]==a[sk[v][j]]);k++);
			int ooo=a[sk[v][j]]-dep[sk[v][j]],ppp=conv[ooo];
			tmp[ppp]=(tmp[ppp]*pw(k-j+1,MOD-2))%MOD;
			j=k;
		}
		if(u==rt){
			rep(j,1,ttmp)tmp[j]=(tmp[j]+MOD-1)%MOD;
		}
		dfs1(v,u);
		if(u==rt){
			rep(j,1,ttmp)tmp[j]=(tmp[j]+1)%MOD;
		}
		for(int j=0,k;j<sk[v].size();){
			for(k=j;k<sk[v].size()&&(a[sk[v][k]]==a[sk[v][j]]);k++);
			int ooo=a[sk[v][j]]-dep[sk[v][j]],ppp=conv[ooo];
			tmp[ppp]=(tmp[ppp]*(k-j+1))%MOD;
			j=k;
		}
	}
}
int main(){
	read(T);
	while(T--){
		read(n),read(k);
		ans=0;
		rep(i,1,n)e[i].clear();
		rep(i,1,n-1){
			ll in1,in2;
			read(in1),read(in2);
			e[in1].push_back(in2),e[in2].push_back(in1);
		}
		rep(i,1,n)read(a[i]);
		if(k>0||(-k)%2==1||k<-n){
			rep(i,1,n){
				dfs0(i,0);
				rep(j,i+1,n){
					if(abs(dep[j]-dep[i])+k==abs(a[j]-a[i]))ans++;
				}
			}
			ans+=n;
			printf("%lld\n",ans%MOD);
			continue;
		}
		if(k==0){
			rep(i,1,n){
				dfs0(i,0);
				rt=i;
				dfs00(i,0);
			}
			ans=(ans+n)%MOD;
			printf("%lld\n",ans);
			continue;
		}
		k=-k/2;
		rep(i,1,n){
			//cout<<"i:"<<i<<endl;
			dfs0(i,0);
			rt=i;
			conv.clear();
			rep(j,1,n)sk[j].clear(),sk2[j].clear();
			rep(j,1,n){
				fk[j]=j;
				rep(l,0,10)if((k-1)&(1<<l))fk[j]=fa[fk[j]][l];
			}
			rep(j,1,n)if(fk[j]&&fk[j]!=rt&&fa[fk[j]][0]==rt)conv[a[j]-dep[j]]=1;
			rep(j,1,n)if(fk[j])sk[fk[j]].push_back(j);
			rep(j,1,n)if(fa[fk[j]][0])sk2[fa[fk[j]][0]].push_back(j);
			ttmp=0;
			for(map<ll,ll>::iterator it=conv.begin();it!=conv.end();it++){
				it->second=++ttmp;
				//cout<<it->first<<' '<<ttmp<<endl;
			}
			rep(j,1,ttmp)tmp[j]=1;
			rep(j,1,n)sort(sk[j].begin(),sk[j].end(),cmp),sort(sk2[j].begin(),sk2[j].end(),cmp);
			dfs1(i,0);
			//cout<<"ans:"<<ans<<endl;
		}
		ans=(ans+n)%MOD;
		printf("%lld\n",ans);
	}
	return 0;
}

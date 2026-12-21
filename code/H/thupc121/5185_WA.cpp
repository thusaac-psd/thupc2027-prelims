#include<bits/stdc++.h>
#define ll long long
#define int long long
#define fr(i,j,k) for(register int i=j;i<=k;++i)
#define rf(i,j,k) for(register int i=j;i>=k;--i)
#define foredge(i,j) for(register int i=head[j];i;i=e[i].nxt)
#define pb push_back
#define Times printf("Time:%.3lf\n",clock()/CLOCKS_PER_SEC)
#define pii pair<int,int>
#define mk make_pair
using namespace std;
inline int read(){
	int x=0;
	bool f=0;
	char c=getchar();
	while(!isdigit(c)) f|=(c=='-'),c=getchar();
	while(isdigit(c)) x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return f?-x:x;
}
inline void write(int x){
    if(x<0){putchar('-');x=-x;}
    if(x>9)write(x/10);
    putchar(x%10+'0');
}
inline void writeln(int x){write(x); puts("");}
inline void writepl(int x){write(x); putchar(' ');}
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
inline int randfind(int l,int r){return rnd()%(r-l+1)+l;}
const int Maxn=2e6+10;
int f[Maxn],z[Maxn];
vector<int> vc[Maxn];
int n;
int a[Maxn];
int Ans=0;
inline void dfs(int x,int fa){
    a[x]=-a[x];f[x]=z[x]=0;
    int secz=0,secf=0;
    for(int y:vc[x]){
        if(y==fa) continue;
        dfs(y,x);
        if(f[y]>f[x]) secf=f[x],f[x]=f[y];
        else secf=max(secf,f[y]);
        if(z[y]>z[x]) secz=z[x],z[x]=z[y];
        else secz=max(secz,z[y]);
    }
    int deltaz=0,deltaf=0;
    int prez,pref;prez=z[x];pref=f[x];
    z[x]=max(z[x],f[x]+a[x]);f[x]=max(f[x],z[x]-a[x]);
    z[x]=max(z[x],f[x]+a[x]);f[x]=max(f[x],z[x]-a[x]);
    int limz=z[x]-secz,limf=f[x]-secf;
    deltaz=z[x]-prez;deltaf=f[x]-pref;f[x]=pref;z[x]=prez;
    if(deltaz){
        int minn=min(limf,min(f[x],deltaz));
        f[x]-=minn;z[x]+=deltaz-minn;Ans+=minn;
    }
    else if(deltaf){
        int minn=min(limz,min(z[x],deltaf));
        z[x]-=minn;f[x]+=deltaf-minn;Ans+=minn;
    }
}
inline void work(){
    n=read();
    fr(i,1,n) a[i]=read();
    fr(i,1,n) vector<int> ().swap(vc[i]);
    fr(i,1,n-1){
        int x,y;
        x=read();y=read();
        vc[x].pb(y);vc[y].pb(x);
    }
    fr(i,1,n) f[i]=z[i]=0;Ans=0;
    dfs(1,0);
    // fr(i,1,n) cout<<i<<' '<<z[i]<<' '<<f[i]<<endl;
    writeln(f[1]+z[1]+Ans);
}
inline void init(){
	int t=read();
	while(t--) work();
}
signed main(){
	// freopen("input.in","r",stdin);
	// freopen("output.out","w",stdout);
    init();
    // printf("\nTIME:%.3lf",(double)clock()/CLOCKS_PER_SEC);
	return 0;
}
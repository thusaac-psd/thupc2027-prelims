#include<bits/stdc++.h>
using namespace std;
const int mod=1e9+7,xn=2e3+5;
int T,s,d,a[xn],ax[xn],bx[xn*2],cx[xn*2],dis[xn][xn],fa[xn][xn],ans,af[xn],af1[xn],dl,aw[xn],aw1[xn],aw2[xn],pd[xn],
w2[xn],w3[xn];bool us[xn];
int ww(int x,int y){int kk=1;while(y){if(y&1)kk=1ll*kk*x%mod;x=1ll*x*x%mod,y>>=1;}return kk;}
template<typename T>inline void read(T &n){
	T w=1;n=0;char ch=getchar();
	while(!isdigit(ch)&&ch!=EOF){if(ch=='-')w=-1;ch=getchar();}
	while(isdigit(ch)&&ch!=EOF)n=(n<<1)+(n<<3)+(ch&15),ch=getchar();
	n*=w;
}
int wk(int x,int y){
	if(aw1[y]==0)return aw[x];
	return 1ll*aw2[y]*aw[x]%mod;
}
void dfs3(int x,int y){
	for(int g=ax[x];g;g=bx[g])if(cx[g]!=y)dfs3(cx[g],x),
		pd[x]=(pd[x]+1ll*pd[cx[g]]*wk(x,cx[g]))%mod;
	pd[x]=(pd[x]+aw[x]+1ll*mod-1)%mod;
}
void dfs2(int x,int y,int z){
	if(dis[z][x]<dl)af[x]=0;else if(dis[z][x]==dl)af[x]=z;else af[x]=fa[x][af[y]];
	for(int g=ax[x];g;g=bx[g])if(cx[g]!=y)dfs2(cx[g],x,z);
}
int dfs1(int x,int y){
	int kk=1;
	for(int g=ax[x];g;g=bx[g])if(cx[g]!=y)kk=(kk+dfs1(cx[g],x)+1ll*mod-1)%mod;
	if(us[x])kk=2*kk%mod;return kk;
}
void dfs(int x,int y,int z){
	fa[z][x]=y;for(int g=ax[x];g;g=bx[g])if(cx[g]!=y)dis[z][cx[g]]=dis[z][x]+1,dfs(cx[g],x,z);
}
bool ck(int x,int y){return x!=y&&abs(a[x]-a[y])==d+dis[x][y];}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	read(T);
	while(T--){
		read(s),read(d),ans=0;for(int g=1;g<=s;g++)ax[g]=0;w2[0]=1;for(int g=1;g<=s;g++)w2[g]=2*w2[g-1]%mod;
		for(int g=1;g<=s;g++)w3[g]=ww(g,mod-2);
		for(int g=1;g<s;g++){
			int o,i;read(o),read(i),bx[g*2-1]=ax[o],ax[o]=g*2-1,cx[g*2-1]=i,bx[g*2]=ax[i],ax[i]=g*2,cx[g*2]=o;
		}
		for(int g=1;g<=s;g++)read(a[g]);for(int g=1;g<=s;g++)dis[g][g]=0,dfs(g,0,g);
		for(int v=1;v<=s;v++){
			for(int g=1;g<=s;g++)us[g]=0;for(int g=1;g<=s;g++)if(ck(v,g)&&(a[v]<a[g]||a[v]==a[g]&&v<g))us[g]=1;
			if(d>0||d%2!=0||(-d/2)*2>s-1){
				ans=(ans+1)%mod;for(int g=1;g<=s;g++)if(us[g])ans=(ans+1)%mod;continue;
			}
			dl=-d/2;if(dl==0){ans=(ans+dfs1(v,0))%mod;continue;}
			dfs2(v,0,v);for(int g=1;g<=s;g++)aw[g]=1,aw1[g]=1,pd[g]=0;
			for(int g=1;g<=s;g++)if(af[g])af1[g]=fa[g][af[g]];
			for(int g=1;g<=s;g++)if(us[g]&&af[g])aw1[af1[g]]++;
			for(int g=1;g<=s;g++)aw[fa[v][g]]=1ll*aw[fa[v][g]]*(aw1[g]>0?aw1[g]:1)%mod,aw2[g]=w3[aw1[g]];
			dfs3(v,0),ans=(ans+pd[v]+1)%mod;for(int g=1;g<=s;g++)if(us[g]&&dis[v][g]<dl)ans=(ans+1)%mod;
		}
		cout<<ans<<'\n';
	}
	return 0;
}
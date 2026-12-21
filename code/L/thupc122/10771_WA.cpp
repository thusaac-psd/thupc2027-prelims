#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=1e9+7;
int T;
int n,k;
int c[3005];
struct node{
	int v,nxt;
}a[6005];
int head[3005],tot;
void add(int u,int v){
	a[++tot].v=v;
	a[tot].nxt=head[u];
	head[u]=tot;
	return;
}
int dep[3005],bel[3005];
void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	if(dep[x]<=2)bel[x]=x;
	else bel[x]=bel[fa];
	for(int i=head[x];i;i=a[i].nxt){
		int y=a[i].v;
		if(y==fa)continue;
		dfs(y,x);
	}
	return;
}
int f[3005],rt,ans=0;//从x开始
void dfs2(int x,int fa){
	int tp=f[x];
	if(c[x]==c[rt]-dep[x]+1){
		int tp2=tp;
		if(x==rt)tp2=1;
		ans=(ans+tp2)%mod,tp=(tp+tp2)%mod;
	}
	for(int i=head[x];i;i=a[i].nxt){
		int y=a[i].v;
		if(y==fa)continue;
		f[y]=tp;
		dfs2(y,x);
	}
	return;
}
struct node2{
	int c,s,ty;//0:P 1:N 2:Z 
}q[6005];
int zc[6005],zt,qt;
bool cmp(node2 x,node2 y){
	if(x.c!=y.c)return x.c<y.c;
	if(x.s!=y.s)return x.s<y.s;
	return x.ty<y.ty;
}
int find(int x){
	int l=1,r=zt;
	while(l<r){
		int mid=(l+r)>>1;
		if(zc[mid]>=x)r=mid;
		else l=mid+1;
	}
	if(l>zt)return 0;
	return (zc[l]==x);
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		for(int i=1;i<=n;i++)cin>>c[i];
		ans=n;
		for(int i=1;i<=n;i++){
			dfs(i,0);
			for(int j=i+1;j<=n;j++)if(dep[j]-1+k==abs(c[i]-c[j]))ans++;
		}
		if(k==0){
			ans=0;
			for(int i=1;i<=n;i++)rt=i,dfs(i,0),f[i]=0,dfs2(i,0);
		}
		else if(k<0){
			int h=-k;
			if(h%2==0&&h/2<=n){
				int tp1=h/2;
				for(int o=1;o<=n;o++){
					dfs(o,0),qt=0,zt=0;
					for(int i=1;i<=n;i++)if(dep[i]-1==tp1)zc[++zt]=c[i];
					sort(zc+1,zc+zt+1);
					int tp2=0;
					for(int i=1;i<=n;i++){
						int di=dep[i]-1,x=0;
						if(di>tp1){
							x=c[i]-(di-tp1);
							if(find(x)){
								node2 tpp;
								tpp.c=x,tpp.s=bel[i],tpp.ty=0;
								q[++qt]=tpp;
							}
							x=c[i]+(di-tp1);
							if(find(x)){
								node2 tpp;
								tpp.c=x,tpp.s=bel[i],tpp.ty=1;
								q[++qt]=tpp;
							}
						}
						else if(di==tp1){
							node2 tpp;
							tpp.c=c[i],tpp.s=bel[i],tpp.ty=2;
							q[++qt]=tpp;
						}
					}
					sort(q+1,q+qt+1,cmp);
					for(int p=1;p<=qt;){
						int cc=q[p].c,e=p;
						while(e<=qt&&q[e].c==cc)e++;
						int tpf[2][2][4]={0};
						tpf[0][0][0]=1;
						for(int t=p;t<e;){
							int tp3=q[t].s,hp=0,hn=0,cntz=0;
							while(t<e&&q[t].s==tp3){
								int tp=q[t].ty;
								if(tp==0)hp=1;
								else if(tp==1)hn=1;
								else cntz++;
								t++;
							}
							int f2[2][2][4]={0};
							for(int u=0;u<=1;u++){
								for(int v=0;v<=1;v++){
									for(int s=0;s<=3;s++){
										int pre=tpf[u][v][s];
										f2[u][v][s]=(f2[u][v][s]+pre)%mod;
										if(hp&&!u)f2[1][v][s]=(f2[1][v][s]+pre)%mod;
										if(hn&&!v)f2[u][1][s]=(f2[u][1][s]+pre)%mod;
										if(cntz){
											int tp4=s+1;
											if(tp4>3)tp4=3;
											f2[u][v][tp4]=(f2[u][v][tp4]+pre*cntz%mod)%mod;
										}
									}
								}
								
							}
							memcpy(tpf,f2,sizeof tpf);
						}
						for(int u=0;u<=1;u++)for(int v=0;v<=1;v++)for(int s=0;s<=3;s++)if(u+v+s>=3)ans=(ans+tpf[u][v][s])%mod;
						p=e;
						
					}
				}
			}
		}
		cout<<ans%mod<<"\n";
		tot=0;
		for(int i=1;i<=n;i++)head[i]=0;
	}
	return 0;
}
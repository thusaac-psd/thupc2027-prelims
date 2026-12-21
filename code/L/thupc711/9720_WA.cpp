#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=2010,mod=1e9+7;
int t,n,k,u,v,p2[N],d[N][N],l[N][N],ln[N],br[N],a[N],fa[N];
vector<int> g[N];
struct node{int a,b;}x[N];
bool cmp(node x,node y){return x.a!=y.a?x.a<y.a:x.b<y.b;}
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
void bfs(int s){
    queue<int>q;int u;
    for(int i=1;i<=n;i++)d[s][i]=-1;
    d[s][s]=0,q.push(s);
    while(!q.empty()){
        u=q.front();q.pop();
        for(int v:g[u])if(d[s][v]==-1)d[s][v]=d[s][u]+1,q.push(v);
    }
}
void dfsbr(int u,int p,int b){
    br[u]=b;
    for(int v:g[u])if(v!=p)dfsbr(v,u,b);
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0);
    p2[0]=1;for(int i=1;i<N;i++)p2[i]=p2[i-1]*2%mod;
    cin>>t;
    while(t--){
        cin>>n>>k;
        for(int i=1;i<=n;i++)g[i].clear(),ln[i]=0;
        for(int i=1;i<n;i++)cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
        for(int i=1;i<=n;i++)cin>>a[i],bfs(i);
        int ans=n;
        if(k>0||(k<0&&((-k)&1))){
            for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(abs(a[i]-a[j])==d[i][j]+k)ans++;
            cout<<ans%mod<<'\n';continue;
        }else if(k==0){
            for(int i=1;i<=n;i++)fa[i]=i;
            for(int u=1;u<=n;u++)for(int v:g[u])if(u<v&&abs(a[u]-a[v])==1)fa[find(u)]=find(v);
            for(int i=1;i<=n;i++){
            	for(int j=i+1;j<=n;j++){
            		if(find(i)==find(j)&&abs(a[i]-a[j])==d[i][j])ans=(ans+p2[d[i][j]-1])%mod;
				}
			}
            cout<<ans%mod<<'\n';continue;
        }
        int c=-k,dv=c/2;
		memset(br,0,sizeof(br));
        for(int i=1;i<=n;i++){
            for(int x=1;x<=n;x++){
                if(x!=i&&a[x]-d[i][x]==a[i]+k)l[i][ln[i]++]=x;
            }
        }
        for(int i=1;i<=n;i++){
        	for(int p=0;p<ln[i];p++){
                int j=l[i][p],m=0;
                if(a[j]<=a[i]||a[j]-a[i]!=d[i][j]+k)continue;
                for(int q=0;q<ln[i];q++){
                    int x=l[i][q];
                    if(x==j||a[x]<a[i]||a[x]>a[j])continue;
                    if(a[j]-a[x]==d[j][x]+k)m++;
                }
                ans=(ans+p2[m])%mod;
            }
		}
        for(int r=1;r<=n;r++){
            for(int v:g[r])dfsbr(v,r,v);
            int cnt=0;
            for(int u=1;u<=n;u++)if(u!=r&&d[r][u]==dv)x[cnt++]={a[u],br[u]};
            sort(x,x+cnt,cmp);
            int p=0;
            while(p<cnt){
                int q=p,pr=1,sm=0,s=p,e,cb;
                while(q<cnt&&x[q].a==x[p].a)q++;
                while(s<q){
                    e=s;
                    while(e<q&&x[e].b==x[s].b)e++;
                    cb=e-s,pr=pr*(cb+1)%mod,sm=(sm+cb)%mod,s=e;
                }
                ans=(ans+(pr-1-sm)%mod)%mod,p=q;
            }
        }
        cout<<(ans+mod)%mod<<'\n';
    }
}
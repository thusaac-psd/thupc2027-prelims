#include<cstdio>
#include<vector>
#include<utility>
#include<algorithm>
#define N 2000005
std::vector<int>G[N];
int n,A[N],a[N];
long long ans;
bool deld[N],isn[N];
int p[N],size[N],esize[N];
std::pair<int,int>P[N];
int qup(int o){return (p[o]-o)?(p[o]=qup(p[o])):o;}
int lian,nodel;
void solve(){
    for(int i=1;i<=n;i++)P[i]={a[i],i};
    std::sort(P+1,P+n+1);
    lian=1,nodel=0;
    for(int i=1;i<=n;i++){
        deld[i]=isn[i]=esize[i]=0;
        p[i]=i,size[i]=1;
    }
    for(int i=1;i<=n;i++){
        ans+=(lian+nodel)*1ll*(P[i].first-P[i-1].first);
        int I=P[i].second;
        isn[I]=1,nodel++;
        for(int j:G[I]){
            if(isn[j]&&!deld[qup(j)]){
            	int J=qup(j);
                esize[J]--;
        		if(esize[J]<=size[J]){
            		nodel-=size[J];
            		lian+=esize[J];
            		deld[J]=1;
        		}
            }
            else if(!isn[j])esize[I]++;
        }
        int re=0;
        for(int j:G[I]){
            if(isn[j]&&!deld[qup(j)])re++;
        }
        if(esize[I]==0&&re<=1){
            nodel--;
            if(re==0)lian--;
            deld[I]=1;
        	for(int j:G[I]){
            	if(isn[j]&&!deld[qup(j)]){
            		int J=qup(j);
        			if(esize[J]<=size[J]){
            			nodel-=size[J];
            			lian+=esize[J]-1;
            			deld[J]=1;
        			}
            	}
        	}
            continue;
        }
        for(int j:G[I])if(isn[j]&&!deld[qup(j)]){
            int J=qup(j);
            p[J]=I,size[I]+=size[J],esize[I]+=esize[J];
        }
        if(esize[I]<=size[I]){
            nodel-=size[I];
            lian+=esize[I]-1;
            deld[I]=1;
        }
    }
}
void Main(){
    scanf("%d",&n),ans=0;
    for(int i=1;i<=n;i++)scanf("%d",&A[i]),G[i].clear();
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for(int i=1;i<=n;i++)if(A[i]>0)a[i]=A[i];else a[i]=0;
    solve();
    for(int i=1;i<=n;i++)if(A[i]<0)a[i]=-A[i];else a[i]=0;
    solve();
    printf("%lld\n",ans);
}
int main(){
    int t;
    scanf("%d",&t);
    while(t--)Main();
}
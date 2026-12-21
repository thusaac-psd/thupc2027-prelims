#include<bits/stdc++.h>
using namespace std;
const int maxn=2e6+5;
const long long neginf=-(1LL<<60);
int n; int a[maxn]; int head[maxn],to[maxn<<1],nxt[maxn<<1],edgecnt;
int parent[maxn]; int order[maxn];
long long dp[maxn][6];
inline void addedge(int u,int v)
{
	to[++edgecnt]=v; nxt[edgecnt]=head[u]; head[u]=edgecnt;

return;}
inline int getidx(int M,int m)
{
	if(M==-1&&m==-1) return 0;
	if(M==0&&m==-1) return 1;
	if(M==0&&m==0) return 2;
	if(M==1&&m==-1) return 3;
	if(M==1&&m==0) return 4;
	if(M==1&&m==1) return 5;
}
inline void solve()
{
	cin>>n;
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	edgecnt=0; for(int i=1;i<=n;i++) head[i]=0;
	for(int i=1;i<n;i++)
	{
		int u,v; scanf("%d%d",&u,&v);
		addedge(u,v); addedge(v,u);
	}
	int front=0,tail=0;
	parent[1]=0;
	order[tail++]=1;
	while(front<tail)
	{
		int u=order[front++];
		for(int e=head[u];e;e=nxt[e])
		{
			int v=to[e];
			if(v==parent[u]) continue;
			parent[v]=u; order[tail++]=v;
		}
	}
	for(int idx=n-1;idx>=0;idx--)
	{
		int u=order[idx];
		long long pack[3][3];
		for(int p=0;p<3;p++) for(int q=0;q<3;q++) pack[p][q]=neginf;
		pack[0][0]=0;
		for(int e=head[u];e;e=nxt[e])
		{
			int v=to[e];
			if(parent[v]!=u) continue;
			long long val00=dp[v][2],val01=max(dp[v][0],dp[v][1]),val10=max(dp[v][4],dp[v][5]),val11=dp[v][3];
			long long vals[4]={val00,val01,val10,val11};
			int p2[4]={0,0,1,1}; int n2[4]={0,1,0,1};
			long long nextpack[3][3];
			for(int p=0;p<3;p++) for(int q=0;q<3;q++) nextpack[p][q]=neginf;
			for(int p1=0;p1<3;p1++) for(int q1=0;q1<3;q1++)
			{
				if(pack[p1][q1]==neginf) continue;
				for(int k=0;k<4;k++)
				{
					if(vals[k]==neginf) continue;
					int np=p1+p2[k];
					int nq=q1+n2[k];
					if(np<=2&&nq<=2)
					{
						long long cand=pack[p1][q1]+vals[k];
						nextpack[np][nq]=max(cand,nextpack[np][nq]);
					}
				}
			}
			memcpy(pack,nextpack,sizeof pack );
		}
		for(int k=0;k<6;k++) dp[u][k]=neginf;
		for(int y=-1;y<=1;y++)
		{
			int maxpos=1-y,maxneg=y+1;
			if(maxpos<0||maxneg<0) continue;
			for(int pos=0;pos<=2&&pos<=maxpos;pos++)
			{
				for(int neg=0;neg<=2&&neg<=maxneg;neg++)
				{
					if(pack[pos][neg]==neginf) continue;
					int M=y+pos,m=y-neg;
					int state=getidx(M,m);
					if(state==-1) continue;
					dp[u][state]=max(dp[u][state],pack[pos][neg]+(long long)a[u]*y);
				}
			}
		}
	}
	long long ans=neginf;
	for(int k=0;k<6;k++) ans=max(ans,dp[1][k]);
	cout<<ans<<"\n";
}
int main()
{int T; cin>>T; while(T--) solve();}
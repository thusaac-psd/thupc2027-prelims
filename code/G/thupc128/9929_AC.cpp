#include<bits/stdc++.h>
using namespace std;
#define N 300010
#define ll long long
int n,m,s,l;
bool flag[N];
struct EDGE{
    int x,y,w;
	bool hv=0;
}e[N];
struct bian{
	int to,lt,id;
}b[N];
int top,head[N];
int fl[N];
void add(int l,int r,int id)
{
	b[++top]={r,head[l],id};
	head[l]=top;
}
int fa[N];
int get(int x){
    return fa[x]==x?x:fa[x]=get(fa[x]);
}
bool cmp(EDGE x,EDGE y){
    return x.w>y.w;
}
int vis[N];
int q[N],hd,tl;
void bfs(int S)
{
	hd=1;tl=0;
	q[++tl]=S;
	memset(vis,0,sizeof(vis));
	vis[S]=1;
	while(hd<=tl)
	{
		int x=q[hd];
		hd++;
		for(int t=head[x];t;t=b[t].lt)
		{
			int y=b[t].to;
			fl[b[t].id]++;
			if(!vis[y])
			{
				vis[y]=1;
				q[++tl]=y;
			}
		}
	}
}
ll ans;
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=m;++i){
        scanf("%d%d%d",&e[i].x,&e[i].y,&e[i].w);
		add(e[i].x,e[i].y,i);
    }
    for(int i=1;i<=n;++i)fa[i]=i;
    scanf("%d%d",&s,&l);
	bfs(s);
    for(int i=1;i<=l;i++){
        int x;scanf("%d",&x);flag[x]=1;
    }
	memset(head,0,sizeof(head));
	top=0;
    for(int i=1;i<=m;++i){
        if(flag[e[i].x])e[i].x=0;
        if(flag[e[i].y])e[i].y=0;
		add(e[i].y,e[i].x,i);
    }
	bfs(0);
    for(int i=1;i<=m;++i){
		if(fl[i]==2)
		{
			ans+=e[i].w;
			e[i].hv=1;
		}
    }
    sort(e+1,e+m+1,cmp);
    for(int i=1;i<=m;++i){
		if(!e[i].hv)
		continue;
        int x=e[i].x,y=e[i].y;
        x=get(x);y=get(y);
        if(x==y)continue;ans-=e[i].w;
        fa[x]=y;
    }
    printf("%lld\n",ans);
}
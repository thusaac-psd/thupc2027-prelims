#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN=2000005;
const int MAXM=4000005;
int head[MAXN],to[MAXM],nxt[MAXM];
ll a[MAXN];
int ecnt;
bool vis[MAXN];

void init(int n){
    ecnt=0;
    for(int i=1;i<=n;++i){
        head[i]=0;
        vis[i]=false;
    }
}

void add_edge(int u,int v){
    to[++ecnt]=v;
    nxt[ecnt]=head[u];
    head[u]=ecnt;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int T;
    if(!(cin>>T))return 0;
    while(T--){
        int n;
        cin>>n;
        init(n);
        for(int i=1;i<=n;++i){
            cin>>a[i];
        }
        for(int i=0;i<n-1;++i){
            int u,v;
            cin>>u>>v;
            add_edge(u,v);
            add_edge(v,u);
        }
        ll sum_diff=0;
        queue<int>q;
        q.push(1);
        vis[1]=true;
        while(!q.empty()){
            int u=q.front();
            q.pop();
            for(int e=head[u];e;e=nxt[e]){
                int v=to[e];
                if(!vis[v]){
                    vis[v]=true;
                    sum_diff+=llabs(a[u]-a[v]);
                    q.push(v);
                }
            }
        }
        ll ans=sum_diff/2+llabs(a[1]);
        cout<<ans<<"\n";
    }
    return 0;
}

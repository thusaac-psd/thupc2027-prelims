#include<bits/stdc++.h>
#define LL long long
using namespace std;
const int N=2e6+5;
int n;
LL A[N],C[N],F[N];
vector<int>E[N];
inline LL Abs(LL x)
{
    return max({x,-x});
}
void Dfs(int u,int f)
{
    vector<int>V;
    LL Sum=0;
    int Cnt=0;
    for(int v:E[u])
    {
        if(v==f)continue;
        Cnt++;
        Dfs(v,u);
        if(A[v]>0)
        {
            V.push_back(A[v]+C[v]);
            V.push_back(C[v]);
        }
        else
        {
            V.push_back(C[v]);
            V.push_back(C[v]-A[v]);            
        }
        Sum+=F[v];
    }
    int t=0;
    F[u]=Sum+Abs(A[u]);
    LL S=0;
    sort(V.begin(),V.end());
    while(t<2*Cnt)
    {
        LL K=Abs(A[u])+Sum-S-1ll*(2*Cnt-t)*V[t]+2ll*V[t];
     //   cout<<"When Delta="<<V[t]<<' '<<K<<endl;
        if(K<=F[u])
        {
            C[u]=V[t];
            F[u]=K;
        }
        S+=V[t];
        t++;
    }
  //  cout<<u<<' '<<F[u]<<' '<<C[u]<<endl;
}
void Work()
{
    cin>>n;
    for(int i=1;i<=n;i++)cin>>A[i];
    for(int i=1;i<=n;i++)C[i]=0,F[i]=1e17;
    for(int i=1;i<=n;i++)E[i].clear();
    for(int i=1,u,v;i<n;i++)
    {
        cin>>u>>v;
        E[u].push_back(v);
        E[v].push_back(u);
    }
    Dfs(1,0);
    cout<<F[1]<<endl;
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;cin>>T;
    while(T--)Work();
  //  system("pause");
}
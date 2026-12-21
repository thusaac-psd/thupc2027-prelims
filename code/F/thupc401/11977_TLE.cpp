#include<bits/stdc++.h>
#define ll long long
#define pi pair
#define fi first
#define se second
using namespace std;

const ll mod=998244353;
const ll N=1000005;

struct answer{
    int n;
    int a[4];
};
vector<answer>v;
ll n,a[N],sum=0;
map<ll,ll>mp;

ll c[105][105],g[105][105];
ll mxc2,mxc3;
map<ll,bool>qwq[105][105];
bool dfs(ll x,ll y){
    //if(g[x][y]>-2000)cout<<x<<" "<<y<<" "<<g[x][y]<<" "<<c[x][y]<<endl;
    if(g[x][y]<c[x][y])return 0;
    if(x==0&&y==0)
        return g[x][y]==c[x][y];
    g[x][y]-=c[x][y];
    if(qwq[x][y].count(g[x][y]))return qwq[x][y][g[x][y]];
    if(x==0){
        g[x][y-1]+=g[x][y]*3;
        if(dfs(mxc2,y-1)) return (qwq[x][y][g[x][y]]=1);
        g[x][y-1]-=g[x][y]*3;
        g[x][y]+=c[x][y];
        return 0;
    }
    if(y==0){
        g[x-1][y]+=g[x][y]*2;
        if(dfs(x-1,y))return qwq[x][y][g[x][y]]=1;
        g[x-1][y]-=g[x][y]*2;
        g[x][y]+=c[x][y];
        return 0;
    }
    for(int i=0;i<=g[x][y];i++){
        g[x-1][y]+=(g[x][y]-i)*2;
        g[x][y-1]+=i*3;
        if(dfs(x-1,y))return qwq[x][y][g[x][y]]=1;
        g[x-1][y]-=(g[x][y]-i)*2;
        g[x][y-1]-=i*3;
    }
    g[x][y]+=c[x][y];
    return qwq[x][y][g[x][y]-c[x][y]]=0;
        
}
void sol(){
    v.clear();
    sum=0;
    mp.clear();
    for(int i=0;i<=70;i++)
        for(int j=0;j<=70;j++){
            c[i][j]=g[i][j]=0;
            qwq[i][j].clear();
        }
            
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        sum+=a[i];
        mp[a[i]]++;
    }
    ll x=sum;
    mxc2=0,mxc3=0;
    while(x%2==0)mxc2++,x/=2;
    while(x%3==0)mxc3++,x/=3;
    g[mxc2][mxc3]=1;
    sort(a+1,a+n+1);
    for(int i=1;i<=n;i++){
        if(a[i]!=a[i-1]){
            x=a[i];
            ll c2=0,c3=0;
            while(x%2==0)c2++,x/=2;
            while(x%3==0)c3++,x/=3;
            c[c2][c3]=mp[a[i]];
            x=sum/a[i];
            while(x%2==0)x/=2;
            while(x%3==0)x/=3;
            if(x!=1){
                cout<<"No\n";
                return ;
            }
        }
        
    }
    
    if(dfs(mxc2,mxc3))cout<<"Yes\n";
    else cout<<"No\n";
}
int main(){
    int ttt=1;
    cin>>ttt;
    while(ttt--)sol();
    return 0;
}
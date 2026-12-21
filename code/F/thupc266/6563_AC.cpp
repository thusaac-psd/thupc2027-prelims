#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e5+10,M=65;
int a[N],f[N];
vector<int> b[M][M];
int n,ln;
struct node
{
    int x,y,z;
}ans[N];
int bk(vector<int> &v)
{
    int x=v.back();
    v.pop_back();
    return x;
}
void work(int i,int j,int k)
{
    vector<int> &v=b[i][j];
    if(k==2)
    {
        int x=bk(v),y=bk(v);
        ans[++ln]={x,y,0};
        b[i-1][j].push_back(min(x,y));
    }
    else 
    {
        int x=bk(v),y=bk(v),z=bk(v);
        ans[++ln]={x,y,z};
        b[i][j-1].push_back(min({x,y,z}));
    }
}
bool solve()
{
    ln=0;
    int s=0,X=1,Y=1,ok=0;
    for(int i=1;i<=n;i++)
        s+=a[i];
    for(int i=0;i<M;i++)
        for(int j=0;j<M;j++)
            b[i][j].clear();
    for(int i=n;i>=1;i--)
    {
        if(s%a[i]) return 0;
        int t=s/a[i],x=1,y=1;
        while(t%2==0) t/=2,x++;
        while(t%3==0) t/=3,y++;
        if(t!=1) return 0;
        X=max(X,x),Y=max(Y,y),b[x][y].push_back(i);
    }
    for(int j=Y;j>=2;j--)
    {
        f[0]=0;
        for(int i=1;i<=X;i++)
        {
            int c=b[i][j].size(),t=2*f[i-1];
            f[i]=max(0ll,t-c);
            while((c+f[i]-t)%3) f[i]++;
        }
        if(f[X]) return 0;
        for(int i=X;i>=1;i--)
        {
            for(int k=1;k<=f[i-1];k++)
                work(i,j,2);
            while(!b[i][j].empty()) work(i,j,3);
        }
    }
    for(int i=X;i>=2;i--)
    {
        if(b[i][1].size()%2) return 0;
        while(!b[i][1].empty()) work(i,1,2);
    }
    if(b[1][1].size()==1) ok=1;
    return ok;
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T;
    cin>>T;
    while(T--)
    {
        cin>>n;
        for(int i=1;i<=n;i++)
            cin>>a[i];
        if(!solve())
        {
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
        cout<<ln<<'\n';
        for(int i=1;i<=ln;i++)
        {
            if(ans[i].z) cout<<3<<" "<<ans[i].x<<" "<<ans[i].y<<" "<<ans[i].z<<'\n';
            else cout<<2<<" "<<ans[i].x<<" "<<ans[i].y<<'\n';
        }
    }
    return 0;
}
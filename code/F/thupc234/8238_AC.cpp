#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;
const int mod=998244353;
inline int read()
{
    int x=0,f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
    while(c>='0'&&c<='9'){x=(x<<3)+(x<<1)+(c^48),c=getchar();}
    return x*f;
}

const int N=2e5+10,M=100;
int a[N],f[M][M],f2[M][M],f3[M][M];
pii c[N];
vector<int> v[M][M];
void solve()
{
    int n=read(),sum=0;
    for(int i=1;i<=n;i++)a[i]=read(),sum+=a[i];
    set<int>s;
    for(int i=1;i<=n;i++)
    {
        int x=a[i],c1=0,c2=0;
        while(x%2==0)x/=2,c1++;
        while(x%3==0)x/=3,c2++;
        c[i]={c1,c2};s.insert(x);
    }
    
    if(s.size()!=1){cout<<"No"<<endl;return;}

    int k=*s.begin();
    int mx2=0,mx3=0;sum/=k;
    while(sum%2==0)sum/=2,mx2++;
    while(sum%3==0)sum/=3,mx3++;
    for(int i=0;i<=mx2;i++)for(int j=0;j<=mx3;j++)f[i][j]=0,f2[i][j]=0,f3[i][j]=0,v[i][j].clear();
    for(int i=1;i<=n;i++)f[c[i].first][c[i].second]++,v[c[i].first][c[i].second].push_back(i);

    vector<vector<int> >ans;
    bool flag=1;
    for(int i=0;i<mx2;i++)
    {
        for(int j=mx3;j>=1;j--)
        {
            if(f[i][j]<0)
            {
                int x=-f[i][j];
                if(x>n)flag=0;
                f[i][j]+=x,f[i][j-1]-=3*x,f3[i][j-1]+=x;
            }
            else
            {
                int x=f[i][j]%2;
                f[i][j]+=x,f[i][j-1]-=3*x,f3[i][j-1]+=x;
            }
        }
        if(f[i][0]<0||f[i][0]&1)flag=0;
        for(int j=0;j<=mx3;j++)
        {
            if(f[i][j]&1)flag=0;
            f[i+1][j]+=f[i][j]/2,f2[i][j]+=f[i][j]/2;
        }
        if(!flag){cout<<"No"<<endl;return;}
    }
    for(int j=0;j<mx3;j++)
    {
        if(f[mx2][j]%3!=0)flag=0;
        f[mx2][j+1]+=f[mx2][j]/3,f3[mx2][j]+=f[mx2][j]/3;
    }
    if(f[mx2][mx3]!=1)flag=0;
    if(!flag){cout<<"No"<<endl;return;}
    for(int i=0;i<=mx2;i++)
    {
        for(int j=0;j<=mx3;j++)
        {
            while(f3[i][j])
            {
                int mn=1e9;
                if(v[i][j].size()<3){cout<<"No"<<endl;return;}
                vector<int>res;res.push_back(3);
                res.push_back(v[i][j].back());
                mn=min(mn,v[i][j].back()),v[i][j].pop_back();
                res.push_back(v[i][j].back());
                mn=min(mn,v[i][j].back()),v[i][j].pop_back();
                res.push_back(v[i][j].back());
                mn=min(mn,v[i][j].back()),v[i][j].pop_back();
                v[i][j+1].push_back(mn);f3[i][j]--;
                ans.push_back(res);
            }
            while(f2[i][j])
            {
                int mn=1e9;
                if(v[i][j].size()<2){cout<<"No"<<endl;return;}
                vector<int>res;res.push_back(2);
                res.push_back(v[i][j].back());
                mn=min(mn,v[i][j].back()),v[i][j].pop_back();
                res.push_back(v[i][j].back());
                mn=min(mn,v[i][j].back()),v[i][j].pop_back();
                v[i+1][j].push_back(mn);f2[i][j]--;
                ans.push_back(res);
            }
        }
    }
    cout<<"Yes"<<endl;
    cout<<ans.size()<<endl;
    for(auto v:ans)
    {
        for(auto x:v)cout<<x<<" ";
        cout<<endl;
    }
}

signed main()
{
    int T=read();
    while(T--)solve();
    return 0;
}
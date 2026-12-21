#include<bits/stdc++.h>
#define int long long
#define For(i,a,b) for(int i=(a);i<=(b);++i)
#define Rof(i,a,b) for(int i=(a);i>=(b);--i)
using namespace std;
const int Maxn=2e5;

int n,a[Maxn+5],sum;
int f[80][80],m2,m3;
vector<int> v[80][80];
vector<vector<int>> ans;

inline void Push(int i,int j,int k)
{
    vector<int> vx;
    For(_,1,k) vx.push_back(v[i][j].back()),v[i][j].pop_back();
    f[i][j]-=k;
    sort(vx.begin(),vx.end()),ans.push_back(vx);
    if(k==2) f[i+1][j]++,v[i+1][j].push_back(vx.front());
    else f[i][j+1]++,v[i][j+1].push_back(vx.front());
}
inline int Need(int i,int j)
{
    if(j==-1) return 0;
    while(f[i][j-1]<3) {if(!Need(i,j-1)) return 0;}
    Push(i,j-1,3); return 1;
}
inline void Solve()
{
    cin>>n; sum=0;
    vector<vector<int>>().swap(ans);
    For(i,1,n) cin>>a[i],sum+=a[i];
    memset(f,0,sizeof(f));
    m2=0,m3=0;
    while(sum%2==0) sum/=2,m2++;
    while(sum%3==0) sum/=3,m3++;
    For(i,0,m2) For(j,0,m3) vector<int>().swap(v[i][j]);
    For(i,1,n)
    {
        if(a[i]%sum) {cout<<"No\n"; return;}
        a[i]/=sum; int c2=0,c3=0;
        while(a[i]%2==0) a[i]/=2,c2++;
        while(a[i]%3==0) a[i]/=3,c3++;
        if(a[i]!=1) {cout<<"No\n"; return;}
        v[c2][c3].push_back(i);
        f[c2][c3]++;
    }
    For(i,0,m2-1)
    {
        int mn=-1;
        Rof(j,m3,0) if(f[i][j]) mn=j;
        if(mn==-1) continue;
        Rof(j,m3,mn)
        {
            while(f[i][j]>=2) Push(i,j,2);
            if(f[i][j])
            {
                if(!Need(i,j)) {cout<<"No\n"; return;}
                Push(i,j,2);
            }
        }
    }
    if(!f[m2][m3]) {if(!Need(m2,m3)) {cout<<"No\n"; return;}}
    cout<<"Yes\n";
    cout<<ans.size()<<'\n';
    for(auto vx:ans)
    {
        cout<<vx.size()<<' ';
        for(auto i:vx) cout<<i<<' ';
        cout<<'\n';
    }
}

signed main()
{
    // freopen("1.in","r",stdin);

    int T; cin>>T;
    while(T--) Solve();
    return 0;
}
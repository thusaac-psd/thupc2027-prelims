#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=1e5+5,inf=1e18;
int n,t;
int a[maxn];
vector<vector<int>> vec[60];
int need[40];
struct node
{
    int t,x,y,z;
};
vector<node> oper;
void work(int i,int j,int u)
{
    // cerr<<"work:"<<i<<' '<<j<<' '<<u<<endl;
    assert(vec[i][j].size()>=u);
    static node p;
    p.t=u;
    int mn=inf;
    for(int k=1;k<=u;k++)
    {
        mn=min(mn,vec[i][j].back());
        if(k==1) p.x=vec[i][j].back();
        if(k==2) p.y=vec[i][j].back();
        if(k==3) p.z=vec[i][j].back();
        vec[i][j].pop_back();
    }
    vec[i+(u==2)][j+(u==3)].push_back(mn),oper.push_back(p);
}

// 821 个 1, 1 个 27, 1 个 16
void solve()
{
    int g=0; oper.clear();
    for(int i=0;i<60;i++) for(int j=0;j<vec[i].size();j++) vec[i][j].clear();
    scanf("%lld",&n);
    for(int i=1;i<=n;i++) scanf("%lld",&a[i]),g=__gcd(g,a[i]);
    for(int i=1;i<=n;i++)
    {
        int u=a[i]/g,x=0,y=0;
        while(u%2==0) u/=2,x++;
        while(u%3==0) u/=3,y++;
        if(u!=1) return printf("No\n"),void();
        vec[x][y].push_back(i);
    }
    for(int i=0;i<60;i++)
    {
        int cnt=0;
        for(int j=0;j<vec[i].size();j++) cnt+=vec[i][j].size();
        // cerr<<i<<' '<<cnt<<endl;
        // for(int j=0;j<5;j++) cerr<<vec[i][j].size()<<' ';cerr<<endl;
        if(cnt%2==0) // 贪心配对, 交给下一层
        {
            memset(need,0,sizeof(need));
            int cur=0;
            for(int j=vec[i].size()-1;j>=0;j--,cur*=3)
            {
                need[j]=cur;
                // 填坑
                if(vec[i][j].size()<=cur) cur-=vec[i][j].size();
                // 出新坑
                else cur=(vec[i][j].size()-cur)&1;
            }
            for(int j=0;j<vec[i].size();j++)
            {
                if(vec[i][j].size()<need[j]) return printf("No\n"),void();
                assert(need[j]%3==0);
                for(int k=1;k<=need[j]/3;k++) work(i,j,3);
                if(vec[i][j].size()==1) return printf("No\n"),void();
                if(vec[i][j].size()&1) work(i,j,3);
                while(vec[i][j].size()>=2) work(i,j,2);
                assert(vec[i][j].empty());
            }
        }
        else // 当前层合并成 3 的幂结束
        {
            for(int j=0;j<vec[i].size();j++)
                while(vec[i][j].size()>=3) work(i,j,3);
            cnt=0;
            for(int j=0;j<vec[i].size();j++) cnt+=vec[i][j].size();
            if(cnt!=1) return printf("No\n"),void();
            printf("Yes\n%u\n",oper.size());
            for(auto p:oper)
            {
                printf("%lld %lld %lld",p.t,p.x,p.y);
                if(p.t==3) printf(" %lld",p.z);
                putchar('\n');
            }
            return ;
        }
    }
    return assert(0),void();
}
signed main()
{
    for(int i=0;i<60;i++)
    {
        int x=1ll<<i,y=0;
        while(x<=inf) x*=3,y++;
        vec[i].resize(y);
    }
    for(scanf("%lld",&t);t--;) solve();
    return 0;
}
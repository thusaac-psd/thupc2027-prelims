#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
struct node{
    int l,r;
};
int cf[N];
char x[N];
vector<node> ans;
signed main()
{
    int n;
    scanf("%lld",&n);
    if(n<=3)
    {
        n--;
        printf("%lld\n",n);
        fflush(stdout);
        for(int i=1;i<=n;i++)
        {
            ans.push_back({i,i});
        }
    }
    else
    {
        n--;
        printf("%lld\n",n/2+1);
        fflush(stdout);
        ans.push_back({1,2});
        for(int i=2;i<=n;i+=2)
        {
            ans.push_back({i,min(n,i+2)});
        }
    }
    for(auto v:ans)
    {
        printf("%lld %lld\n",v.l,v.r);
        fflush(stdout);
    }
    scanf("%s",x+1);
    for(int i=1;i<=(int)ans.size();i++)
    {
        if(x[i]=='0')
        {
            cf[ans[i-1].l]++;
            cf[ans[i-1].r+1]--;
        }
    }
    for(int i=1;i<=n+1;i++)
    {
        cf[i]+=cf[i-1];
        if(!cf[i])
        {
            printf("%lld",i);
            fflush(stdout);
            return 0;
        }
    }
    return 0;
}
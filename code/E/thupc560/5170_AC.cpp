#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
struct node{
    int l,r;
};
int cf[N],cf2[N];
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
    int cnts=0;
    for(int i=1;i<=(int)ans.size();i++)
    {
        if(x[i]=='1')
        {
            cf[ans[i-1].l]++;
            cf[ans[i-1].r+1]--;
            cnts++;
        }
        else
        {
            cf2[ans[i-1].l]++;
            cf2[ans[i-1].r+1]--;
        }
    }
    for(int i=1;i<=n;i++)
    {
        cf[i]+=cf[i-1];
        cf2[i]+=cf2[i-1];
        if(cf[i]==cnts&&cf2[i]==0)
        {
            printf("%lld",i);
            fflush(stdout);
            return 0;
        }
    }
    printf("%lld",n+1);
    fflush(stdout);
    return 0;
}
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
char s[100010];
ll n,m,cnt,l[100010],r[100010];
int main()
{
    ll i,L,R;
    scanf("%lld",&n);
    if(n==1);
    else
    {
        if(n%2==1)
        {
            m=(n+1)/2;
            ++cnt,l[cnt]=1,r[cnt]=(n+1)/2;
            for(i=2;i<=(n+1)/2-1;++i)
                ++cnt,l[cnt]=i,r[cnt]=n-i+1;
            ++cnt,l[cnt]=(n+1)/2,r[cnt]=(n+1)/2;
        }
        else
        {
            m=n/2;
            ++cnt,l[cnt]=1,r[cnt]=n/2;
            for(i=2;i<=n/2;++i)
                ++cnt,l[cnt]=i,r[cnt]=n-i+1;
        }
    }
    printf("%lld\n",m);
    for(i=1;i<=m;++i)
        printf("%lld %lld\n",l[i],r[i]);
    fflush(stdout);
    L=1,R=n;
    scanf("%s",s+1);
    for(i=1;i<=m;++i)
    {
        if(s[i]=='1')
            L=max(L,l[i]),R=min(R,r[i]);
        else
        {
            if(max(L,1ll)<=min(R,l[i]-1))
                L=max(L,1ll),R=min(R,l[i]-1);
            else
                L=max(L,r[i]+1),R=min(R,n);
        }
    }
    printf("%lld",L);
    fflush(stdout);
    return 0;
}
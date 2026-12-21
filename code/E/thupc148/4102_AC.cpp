#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
const int N=2e5+5,P=1e9+7,inf=2e9;
mt19937_64 rnd(random_device{}());

int n,m,a[N];
ull id[N],v[N];
pii p[N];
char s[N];

signed main()
{
    scanf("%d",&n);
    m=(n+1)/2;
    printf("%d\n",m);
    for(int i=1;i<=m;i++)
    {
        p[i]={i,i+m-1};
        id[i]=rnd();
        v[p[i].first]^=id[i];
        v[p[i].second+1]^=id[i];
        printf("%d %d\n",p[i].first,p[i].second);
    }
    for(int i=1;i<=n;i++)
        v[i]^=v[i-1];
    fflush(stdout);
    scanf("%s",s+1);
    ull ans=0;
    for(int i=1;i<=m;i++)
        if(s[i]=='1')
            ans^=id[i];
    for(int i=1;i<=n;i++)
        if(ans==v[i])
        {
            printf("%d\n",i);
            fflush(stdout);
            return 0;
        }
    return 0;
}
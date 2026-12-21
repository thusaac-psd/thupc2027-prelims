#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;scanf("%d",&n);
    int m=(n+1)>>1,d=n>>1;
    printf("%d\n",m);
    for (int i=1;i<=m;i++) printf("%d %d\n",i,i+d-1);
    fflush(stdout);
    int mi=m+1,mx=-1;
    static char s[100010];
    scanf("%s",s+1);
    for (int i=1;i<=m;i++) if (s[i]=='1') mi=min(mi,i),mx=max(mx,i);
    if (mx==-1) printf("%d\n",n);
    else printf("%d\n",mi!=1?mi+d-1:mx);
    return 0;
}

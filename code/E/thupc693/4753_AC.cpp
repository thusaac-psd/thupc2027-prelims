#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;
const int N=1e6+5;
int T,n,m,len,ans;
int p[N];
pii pos[N];
char a[N];
signed main(){
    scanf("%lld",&n);
    len=(n+1)/2;
    printf("%lld\n",len);
    fflush(stdout);
    for(int i=1;i<=len;i++){
        int l=i+1,r=min(i+len,n);
        pos[i]={l,r};
        printf("%lld %lld\n",pos[i].first,pos[i].second);
        fflush(stdout);
    }
    scanf("%s",a+1);
    int cnt=0;
    for(int i=1;i<=len;i++){
        p[i]=a[i]-'0';
        cnt+=p[i];
    }
    if(cnt==0) ans=1;
    else if(p[1]) ans=cnt+1;
    else ans=2*len+1-cnt;
    printf("%lld\n",ans);
    fflush(stdout);
    return 0;
}
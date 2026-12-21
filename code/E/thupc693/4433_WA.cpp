#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;
const int N=1e6+5;
int T,n,m,len;
int p[N];
pii pos[N];
char a[N];
signed main(){
    scanf("%lld",&n);
    int wz;
    for(wz=1;wz<=n;wz+=2) pos[++len]={wz,min(wz+2,n)};
    printf("%lld\n",len);
    fflush(stdout);
    for(int i=1;i<=len;i++) printf("%lld %lld\n",pos[i].first,pos[i].second),fflush(stdout);
    scanf("%s",a+1);
    for(int i=1;i<=len;i++) p[i]=a[i]-'0';
    for(int i=1;i<=len;i++){
        if(p[i]){
            if(!p[i-1]&&!p[i+1]) printf("%lld\n",(pos[i].first+pos[i].second)/2);
            else if(p[i-1]) printf("%lld\n",pos[i].first);
            else if(p[i+1]) printf("%lld\n",pos[i].second);
            break;
        }
    }
    fflush(stdout);
    return 0;
}
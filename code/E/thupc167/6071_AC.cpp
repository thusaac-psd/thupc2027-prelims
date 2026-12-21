#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <vector>
#define FOR(i,a,b) for(int i = (a);i <= (b);++i)
#define REP(i,a,b) for(int i = (a);i >= (b);--i)
#define ve std::vector
#define pb push_back
static char stkk[200];
template<typename T>inline void output(T x){
    if(!x)return putchar('0'),void();
    if(x<0)x = ~x+1,putchar('-');
    int top = 0;
    for(;x;stkk[++top]=x%10^48,x/=10);
    for(;top;putchar(stkk[top--]));
}
template<typename T>inline void readx(T &x){
    x = 0;int y = 1;char c = getchar();
    for(;c<48||c>57;c = getchar())if(c=='-')y = -1;
    for(;c>=48&&c<=57;c = getchar())x = (x<<1)+(x<<3)+(c^48);
    x*=y;
}
const int N = 1e6+10,nf = 1e9+10;
static int n,m,d[N],k[N];
static char s[N];
struct node{
    int l,r;
};
static ve<node> ans;
signed main(){
    readx(n);
    FOR(i,1,(n+1)/2)ans.pb((node){i,i+(n+1)/2-1});
    printf("%d\n",(int)ans.size());
    for(auto &x:ans)printf("%d %d\n",x.l,x.r);
    std::fflush(stdout);
    scanf("%s",s+1);
    std::fflush(stdout);
    int ct = 1,tot = 0;
    for(auto &x:ans){
        if(s[ct++]=='1'){
            ++d[x.l],--d[x.r+1];
            ++tot;
        }
        else{
            ++k[x.l],--k[x.r+1];
        }
    }
    FOR(i,1,n)d[i]+=d[i-1],k[i]+=k[i-1];
    FOR(i,1,n)if(d[i]==tot&&!k[i]){
        printf("%d\n",i);
        std::fflush(stdout);
        // exit(0);
        break;
    }
    // fprintf(stderr,"err\n"),exit(0);
    return 0;
}
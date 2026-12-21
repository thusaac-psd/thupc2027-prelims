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
const int N = 1e6+10;
static int n,d[N],k[N];
static char s[N];
struct node{
    int l,r;
};
static ve<node> p[N],ans;
#define mid ((l+r)>>1)
void bd(int l,int r,int dep,bool right,bool flg){
    if(flg)p[dep].pb((node){l,r});
    // fprintf(stderr,"dep:%d right:%d flg:%d l:%d r:%d\n",dep,(int)right,(int)flg,l,r),
    if(l==r)return;
    bd(l,mid,dep+1,0,right);
    bd(mid+1,r,dep+1,1,!right);
}
#undef mid
signed main(){
    readx(n);
    bd(1,n,0,1,0);
    FOR(i,1,n)if(p[i].size()){
        node pre = (node){-1,-1};
        for(auto &x:p[i]){
            if(pre.r+1==x.l)pre.r = x.r;
            else{
                if(pre.r!=-1)ans.pb(pre);
                pre = x;
            }
        }
        if(pre.r!=-1)ans.pb(pre);
    }
    printf("%d\n",(int)ans.size());
    for(auto &x:ans){
        printf("%d %d\n",x.l,x.r);
    }
    std::fflush(stdout);
    scanf("%s ",s+1);
    std::fflush(stdout);
    int ct = 1,tot;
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
        // fprintf(stderr,"Yes\n");
        exit(0);
    }
    fprintf(stderr,"err\n"),exit(0);
    return 0;
}
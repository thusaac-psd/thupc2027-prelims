#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <set>
#define FOR(i,a,b) for(int i = (a);i <= (b);++i)
#define REP(i,a,b) for(int i = (a);i >= (b);--i)
#define ll long long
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
const int N = 2e5+10,M = 100;
static int n,m,pct[M][M],ct[M][M],stktp,up[M][M];
static ll x,s,to;
static std::set<int> id[M][M];
struct node{
    int op,x,y,z;
}stk[N];
inline ll cal(ll x,int &p0,int &p1){
    p0 = p1 = 0;
    for(;x&1^1;x>>=1,++p0);
    for(;!(x%3);x/=3,++p1);
    return x;
}
inline void move2(int i,int j){
    // fprintf(stderr,"move2:%d %d\n",i,j);
    auto &tid = id[i][j];
    if(tid.size()<2)puts("err2"),exit(0);
    int x = *tid.begin(),y = *(next(tid.begin()));
    tid.erase(x),tid.erase(y);
    id[i+1][j].insert(x);
    stk[++stktp] = (node){2,x,y};
}
inline void move3(int i,int j){
    // fprintf(stderr,"move3:%d %d\n",i,j);
    auto &tid = id[i][j];
    if(tid.size()<3)puts("err3"),exit(0);
    int x = *tid.begin(),y = *(next(tid.begin())),z = *(next(next(tid.begin())));
    tid.erase(x),tid.erase(y),tid.erase(z);
    id[i][j+1].insert(x);
    stk[++stktp] = (node){3,x,y,z};
}
inline void solve(){
    int p0,p1;
    s = stktp = 0;
    FOR(i,0,80)FOR(j,0,80)ct[i][j] = up[i][j] = 0,id[i][j].clear();
    readx(n);
    to = -1;
    FOR(i,1,n){
        readx(x);
        s+=x;
        ll tmp = cal(x,p0,p1);
        ++ct[p0][p1];
        if(to==-1)to = tmp;
        else if(to!=tmp)to = -2;
        id[p0][p1].insert(i);
    }
    if(to==-2)return puts("NO"),void();
    cal(s,p0,p1);
    n = p0,m = p1;
    FOR(i,0,n-1){
        ll re = 0;
        FOR(j,0,m)pct[i][j] = ct[i][j];
        REP(j,m,0){
            up[i][j] = re/3;
            if(re>=ct[i][j])re-=ct[i][j],ct[i][j] = 0;
            else ct[i][j]-=re,re = 0;
            if(ct[i][j]&1^1)ct[i+1][j]+=ct[i][j]/2;
            else ct[i+1][j]+=(ct[i][j]+1)/2,re|=1;
            re*=3;
        }
        if(re){
            return puts("NO"),void();
        }
    }
    // REP(j,m,0){
    //     FOR(i,0,n)printf("%d ",pct[i][j]);printf("\n");
    // }
    // REP(j,m,0){
    //     FOR(i,0,n)printf("%d ",up[i][j]);printf("\n");
    // }
    FOR(i,0,n-1){
        FOR(j,0,m){
            while(up[i][j]--){
                move3(i,j);
                pct[i][j]-=3;
                pct[i][j+1]+=1;
            }
            FOR(k,1,pct[i][j]/2)move2(i,j);
        }
    }
    FOR(j,0,m-1){
        if(ct[n][j]%3)return puts("NO"),void();
        else{
            FOR(k,1,ct[n][j]/3)move3(n,j);
            ct[n][j+1]+=ct[n][j]/3;
        }
    }
        
    puts("YES");
    output(stktp),putchar(10);
    FOR(i,1,stktp){
        node t = stk[i];
        if(t.op==2)printf("%d %d %d\n",t.op,t.x,t.y);
        else printf("%d %d %d %d\n",t.op,t.x,t.y,t.z);
    }
}
signed main(){
    puts("Yes");
    int T;for(readx(T);T--;solve());
    return 0;
}
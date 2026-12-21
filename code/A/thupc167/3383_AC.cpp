#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <algorithm>
#define FOR(i,a,b) for(int i = (a);i <= (b);++i)
#define REP(i,a,b) for(int i = (a);i >= (b);--i)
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
static int n;
static char s[N];
static bool ct[N];
inline void solve(){
    FOR(i,0,25)ct[i] = 0;
    scanf("%s ",s+1);
    n = std::strlen(s+1);
    FOR(i,1,n)ct[s[i]-'a']^=1;
    scanf("%s ",s+1);
    n = std::strlen(s+1);
    FOR(i,1,n)ct[s[i]-'a']^=1;
    bool flg = 1;
    FOR(i,0,25)flg&=!ct[i];
    putchar(flg^48);
}
signed main(){
    int T;
    for(readx(T);T--;solve());
    return 0;
}
#include<bits/stdc++.h>
// #define int long long
// #pragma GCC optimize(3,"Ofast","inline")
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define ll long long
#define bint __int128
#define ull unsigned long long
#define uint unsigned int
#define ld double
#define PII pair<int,int>
#define chkmax(a,b) a=max(a,b)
#define chkmin(a,b) a=min(a,b)
#define umap unordered_map
#define rep(k,l,r) for(int k=l;k<=r;++k)
#define per(k,r,l) for(int k=r;k>=l;--k)
#define cl(f,x) memset(f,x,sizeof(f))
#define pcnt(x) __builtin_popcount(x)
#define lg(x) (31-__builtin_clz(x))
using namespace std;
void file_IO() {
    freopen("test.in","r",stdin);
    freopen("test.out","w",stdout);
}
bool M1;
const int INF=0x3f3f3f3f;
const ll INFLL=0x3f3f3f3f3f3f3f3f;
const ld eps=1e-9;
const int N=1e5+5;
char s[N];
void solve() {
    int n;
    scanf("%d",&n);
    int m=(n+1)>>1;
    printf("%d\n",m); fflush(stdout);
    rep(i,1,m)
        printf("%d %d\n",i,i+m-1),fflush(stdout);
    scanf("%s",s+1);
    if(s[1]==49) {
        rep(i,1,m) {
            if(s[i]==48) {
                printf("%d\n",i-1);
                fflush(stdout);
                return;
            }
        }
        printf("%d\n",m);
        fflush(stdout);
    } else {
        rep(i,1,m) {
            if(s[i]==49) {
                printf("%d\n",i+m-1);
                fflush(stdout);
                return;
            }
        }
        printf("%d\n",n);
        fflush(stdout);
    }
}
bool M2;
// g++ E.cpp -std=c++14 -Wall -O2 -o E
signed main() {
    // file_IO();
    int testcase=1;
    // scanf("%d",&testcase);
    while(testcase--)
        solve();
    debug("used time = %dms\n",(signed)(1000*clock()/CLOCKS_PER_SEC));
    debug("used memory = %dMB\n",(signed)((&M1-&M2)/1024/1024));
    return 0;
}
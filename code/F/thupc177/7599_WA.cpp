#include<bits/stdc++.h>
#define int long long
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
const int N=2e5+5,M=65;
int cnt[M][M],f[M],g[M];
vector<int> vec[M][M],vecc[M],veccc[M];
int a[N];
vector<vector<int>> ans;
int calc(int x,int y,vector<vector<int>> &ans) {
    ans.push_back({2,min(x,y),max(x,y)});
    return min(x,y);
}
int calc(int x,int y,int z,vector<vector<int>> &ans) {
    vector<int> vec={x,y,z};
    sort(vec.begin(),vec.end());
    ans.push_back({3,vec[0],vec[1],vec[2]});
    return vec[0];
}
void solve() {
    cl(cnt,0); cl(f,0); cl(g,0);
    rep(i,0,60) {
        rep(j,0,60)
            vec[i][j].clear();
        vecc[i].clear();
    }
    ans.clear();
    int n;
    scanf("%lld",&n);
    int x=-1,mx=0;
    bool flag=true;
    rep(i,1,n) {
        scanf("%lld",&a[i]);
        int c2=0,c3=0;
        while(a[i]%2==0)
            ++c2,a[i]/=2;
        while(a[i]%3==0)
            ++c3,a[i]/=3;
        if(x==-1)
            x=a[i];
        else if(x!=a[i])
            flag=false;
        chkmax(mx,c3);
        ++cnt[c3][c2];
        vec[c3][c2].push_back(i);
    }
    if(!flag) {
        puts("No");
        return;
    }
    rep(i,0,60) {
        rep(j,0,60) {
            f[j]+=cnt[i][j];
            for(auto x:vec[i][j])
                vecc[j].push_back(x);
        }
        if(i>=mx) {
            rep(j,0,60)
                g[j]=f[j],veccc[j]=vecc[j];
            vector<vector<int>> tans;
            rep(j,0,59) {
                g[j+1]+=g[j]>>1;
                int len=g[j];
                rep(i,0,(len>>1)-1)
                    veccc[j+1].push_back(calc(veccc[j][i<<1],veccc[j][i<<1|1],tans));
                g[j]&=1;
            }
            int c=0;
            rep(j,0,60)
                c+=g[j];
            if(c==1) {
                puts("Yes");
                // printf("%lld\n",(int)(ans.size()+tans.size()));
                // for(auto x:ans) {
                //     for(auto y:x)
                //         printf("%lld ",y);
                //     puts("");
                // }
                // for(auto x:tans) {
                //     for(auto y:x)
                //         printf("%lld ",y);
                //     puts("");
                // }
                return;
            }
        }
        per(j,60,0) {
            while(f[j]%3) {
                int k=j-1,tot=0;
                while(k!=-1&&tot<(1ll<<j))
                    tot+=f[k]<<k,--k;
                if(tot<(1ll<<j)) {
                    puts("No");
                    return;
                }
                ++k; tot-=f[k]<<k;
                rep(i,k,j-1) {
                    int c=i==k? ((1ll<<j)-tot)>>k:f[i];
                    vector<int> vec;
                    while(c--)
                        vec.push_back(vecc[i].back()),vecc[i].pop_back();
                    int len=vec.size();
                    assert((len+1)&1);
                    rep(j,0,(len>>1)-1)
                        vecc[i+1].push_back(calc(vec[j<<1],vec[j<<1|1],ans));
                    f[i+1]+=len>>1;
                    f[i]-=len;
                }
            }
        }
        rep(i,0,60) {
            vector<int> vec;
            rep(j,0,f[i]/3-1)
                vec.push_back(calc(vecc[i][j*3],vecc[i][j*3+1],vecc[i][j*3+2],ans));
            swap(vecc[i],vec);
            f[i]/=3;
        }
    }
    puts("No");
}
bool M2;
// g++ F.cpp -std=c++14 -Wall -O2 -o F
signed main() {
    // file_IO();
    int testcase=1;
    scanf("%lld",&testcase);
    while(testcase--)
        solve();
    debug("used time = %dms\n",(signed)(1000*clock()/CLOCKS_PER_SEC));
    debug("used memory = %dMB\n",(signed)((&M1-&M2)/1024/1024));
    return 0;
}
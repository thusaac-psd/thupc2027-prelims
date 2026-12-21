#include<cmath>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<ctime>
#include<vector>
#define mp make_pair
#define chkmax(a , b) a = max(a , b)
#define chkmin(a , b) a = min(a , b)
#define fo(i , x , y) for(int i = (x) ; i <= (y) ; i++)
#define go(i , x , y) for(int i = (x) ; i >= (y) ; i--)
#define local
#ifdef local
#define debug(x) cerr << #x" : " << x << ", "
#define debugn(x) cerr << #x" : " << x << "\n"
#define debugarr(a , n) cerr << #a" :\n"; fo(i , 1 , n) cerr << a[i] << " "; cerr << "\n"
#define debugs(s) cerr << s
#else
#define debug(x) "n-buna bless me."
#define debugn(x) "Nayutan bless me."
#define debugarr(a , n) "wowaka bless me."
#define debugs(s) "Deco*27 bless me."
#endif
using namespace std;
#include<ctime>
#include<random>
mt19937 rd(time(0));
const int maxn = 2e6;
const long long inf = 1e18;
int n;
vector<int> e[maxn + 5];
long long a[maxn + 5];
long long cnt1[maxn + 5] , cnt2[maxn + 5] , sum[maxn + 5];
void dfs(int u , int fa){
    cnt1[u] = cnt2[u] = sum[u] = 0;
    long long max1 = 0 , cmax1 = 0 , max2 = 0 , cmax2 = 0;
    for(int v : e[u]){
        if(v == fa) continue;
        dfs(v , u);
        sum[u] += sum[v];
        if(max1 <= cnt1[v]){
            cmax1 = max1 , max1 = cnt1[v];
        }
        else if(cmax1 < cnt1[v])
            cmax1 = cnt1[v];
        if(max2 <= cnt2[v]){
            cmax2 = max2 , max2 = cnt2[v];
        }
        else if(cmax2 < cnt2[v])
            cmax2 = cnt2[v];
    }
    cnt1[u] = cmax1 , a[u] += cmax1;
    cnt2[u] = cmax2 , a[u] -= cmax2;
    long long left1 = max1 - cmax1 , left2 = max2 - cmax2;
    if(a[u] >= 0){
        if(a[u] - left2 >= 0){
            sum[u] += left1;
            cnt2[u] += a[u];
        }
        else{
            cnt2[u] += a[u];
            left2 -= a[u];
            int d = min(left1 , left2);
            cnt1[u] += d , cnt2[u] += d;
            sum[u] += max(cnt1[u] , cnt2[u]) - d;
        }
    }
    else{
        if(a[u] + left1 <= 0){
            sum[u] += left2;
            cnt1[u] += -a[u];
        }
        else{
            cnt1[u] += -a[u];
            left1 -= -a[u];
            int d = min(left1 , left2);
            cnt1[u] += d , cnt2[u] += d;
            sum[u] += max(cnt1[u] , cnt2[u]) - d;
        }
    }
    // debugn(u);
    // debug(max1) , debug(cmax1) , debug(max2) , debugn(cmax2);
    // debug(cnt1[u]) , debug(cnt2[u]) , debugn(sum[u]);
}
void solve(){
    cin >> n;
    fo(i , 1 , n) cin >> a[i];
    fo(i , 1 , n - 1){
        int u , v;
        cin >> u >> v;
        e[u].push_back(v) , e[v].push_back(u);
    }
    long long ans = inf;
    fo(i , 1 , 1000){
        int rt = rd() % n + 1;
        dfs(rt , 0);
        chkmin(ans , sum[rt] + cnt1[rt] + cnt2[rt]);
    }
    cout << ans << "\n";
    fo(u , 1 , n) e[u].clear();
}
int main(){
    ios :: sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    // freopen(".in" , "r" , stdin);
    // freopen(".out" , "w" , stdout);
    #ifdef local
    clock_t starttime = clock();
    #endif
    int T = 1;
    cin >> T;
    while(T--) solve();
    #ifdef local
    clock_t endtime = clock();
    double elapsed = (double)(endtime - starttime) / CLOCKS_PER_SEC;
    debugn(elapsed);
    #endif
}
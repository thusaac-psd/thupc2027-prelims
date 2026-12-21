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
const int maxn = 1.5e5;
const int maxl = 1.5e6;
const int maxv = 26;
int n;
string s[maxn + 5];
#include<queue>
int cnt = 1;
struct node{
    int fail , dep;
    vector<pair<int , int> > son;
    vector<int> id;
}trie[maxl + 1];
inline int nxt(int u , int c){
    for(auto x : trie[u].son){
        if(x.first == c) return x.second;
    }
    return 0;
}
void insert(string s , int id){
    int u = 1 , len = s.size() - 1;
    fo(i , 1 , len){
        int c = s[i] - 'a' + 1;
        int to = nxt(u , c);
        if(to == 0){
            to = ++cnt;
            trie[to].dep = trie[u].dep + 1;
            trie[u].son.push_back({c , to});
        }
        u = to;
    }
    trie[u].id.push_back(id);
}
int dfncnt , dfnl1[maxl + 5] , dfnr1[maxl + 5] , rk1[maxl + 5];
void dfs1(int u){
    dfnl1[u] = dfncnt + 1;
    for(int id : trie[u].id){
        dfncnt++;
        rk1[dfncnt] = id;
    }
    for(auto x : trie[u].son){
        int v = x.second;
        dfs1(v);
    }
    dfnr1[u] = dfncnt;
}
vector<int> failtree[maxl + 5];
void getfail(){
    fo(i , 1 , 26) trie[0].son.push_back(mp(i , 1));
    queue<int> q;
    q.push(1);
    while(q.size()){
        int u = q.front();
        q.pop();
        for(auto x : trie[u].son){
            int c = x.first;
            int v = x.second;
            int fail = trie[u].fail;
            int ans = nxt(fail , c);
            while(ans == 0){
                fail = trie[fail].fail;
                ans = nxt(fail , c);
            }
            trie[v].fail = ans;
            failtree[ans].push_back(v);
            q.push(v);
        }
    }
}
int dfnl2[maxl + 5] , dfnr2[maxl + 5] , rk2[maxl + 5];
void dfs2(int u){
    dfnl2[u] = dfncnt + 1;
    for(int id : trie[u].id){
        dfncnt++;
        rk2[dfncnt] = id;
    }
    for(int v : failtree[u]){
        dfs2(v);
    }
    dfnr2[u] = dfncnt;
}
vector<int> depbel[maxl + 5];
const int maxp = 2 * maxn;
vector<int> e[maxp + 5];
int curp;
namespace Tarjan{
int dfncnt , dfn[maxp + 5] , low[maxp + 5];
bool in_stack[maxp + 5];
int tp , st[maxp + 5];
int sc;
void tarjan(int u){
    dfn[u] = low[u] = ++dfncnt;
    st[++tp] = u , in_stack[u] = true;
    for(int v : e[u]){
        if(dfn[v] == 0){
            tarjan(v);
            low[u] = min(low[u] , low[v]);
        }
        else if(in_stack[v]){
            low[u] = min(low[u] , dfn[v]);
        }
    }
    if(low[u] != dfn[u]) return;
    sc++;
    while(true){
        int v = st[tp];
        in_stack[v] = false;
        tp--;
        if(v == u) break;
    }
}
bool work(){
    fo(u , 1 , curp){
        if(dfn[u] == 0) tarjan(u);
    }
    bool ans = (sc == 1);
    dfncnt = sc = tp = 0;
    #define init(a) memset(a , 0 , sizeof(a))
    init(dfn) , init(low) , init(in_stack) , init(st);
    return ans;
}
}
bool check(int curdep){
    curp = n;
    for(int u : depbel[curdep]){
        curp++;
        fo(i , dfnl2[u] , dfnr2[u]){
            e[rk2[i]].push_back(curp);
        }
        fo(i , dfnl1[u] , dfnr1[u]){
            e[curp].push_back(rk1[i]);
        }
    }
    bool flag = Tarjan :: work();
    fo(u , 1 , curp) e[u].clear();
    return flag;
}
int main(){
    ios :: sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    // freopen(".in" , "r" , stdin);
    // freopen(".out" , "w" , stdout);
    #ifdef local
    clock_t starttime = clock();
    #endif
    cin >> n;
    fo(i , 1 , n) cin >> s[i];
    fo(i , 1 , n){
        s[i] = " " + s[i];
        insert(s[i] , i);
    }
    dfs1(1);
    getfail();
    dfncnt = 0 , dfs2(1);
    fo(u , 1 , cnt){
        depbel[trie[u].dep].push_back(u);
    }
    int l = 0 , r = cnt - 1;
    while(l < r){
        int mid = (l + r + 1) / 2;
        if(check(mid)) l = mid;
        else r = mid - 1;
    }
    cout << l << "\n";
    #ifdef local
    clock_t endtime = clock();
    double elapsed = (double)(endtime - starttime) / CLOCKS_PER_SEC;
    debugn(elapsed);
    #endif
}
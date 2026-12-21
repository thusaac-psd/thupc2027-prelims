#include<bits/stdc++.h>
using namespace std;
#define ffor(i,j,k) for(int i=(j);i<=(k);i++)
#define rfor(i,j,k) for(int i=(k);i>=(j);i--)
#define ll long long
#define ull unsigned ll
#define pii pair<int,int>
#define pll pair<ll,ll>
#define umap unordered_map 
#define pq priority_queue
#define pb push_back
#define pf push_front
#define pob pop_back 
#define pof pop_front
#define vec vector 
#define sta stack 
#define que queue 
#define deq deque
#define fi first 
#define se second
#define fr front 
#define ba back
#define __ " "
#define gc getchar
#define file(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)

template<typename T>
void read(T &x){
    x=0;ll f=1;char c=gc();
    while(!isdigit(c)){
        if(c == '-'){
            f = -f;
        }
        c=gc();
    }while(isdigit(c)){
        x = x*10 + c - '0';
        c=gc();
    }
    x*=f;
}
template<typename T,typename ...A>
void read(T &x,A &...t){
    read(x);read(t...);
}

const int N = 2e3+5;
const int Mod = 1e9+7;
ll i2[N];

ll power(ll a,ll b){
    ll ans = 1;
    while(b){
        if(b&1){
            ans *= a;
            ans%=Mod;
        }
        a*=a;
        a%=Mod;
        b>>=1;
    }
    return ans;
}

int dis[N][N],q[N],n;
ll a[N],k;
vec<int>G[N];

int bfs(int x){
    int hd = 0, tl = 0;
    q[tl++] = x;
    dis[x][x] = 0;
    while(hd < tl){
        int u = q[hd++];
        for(auto i:G[u]){
            if(dis[x][i] == -1){
                dis[x][i] = dis[x][u]+1;
                q[tl++] = i;
            }
        }
    }
    int cnt = 0;
    ffor(i,1,n){
        if(i==x)continue;
        if(llabs(a[i] - a[x]) == dis[x][i]+k){
            cnt++;
        }
    }
    return cnt;
}

ll dep[N],chks,cnts = 0,mids;
ll dfs(int u,int fa){
    ll ans = 0;
    for(int v:G[u]){
        if(v == fa)continue;
        dep[v] = dep[u]+1;
        ans += dfs(v,u);
        ans%=Mod;
    }
    if(u == chks) return ans;
    if(a[u]-dep[u] == a[chks]){
        cnts+=1;
        return (ans*2+1)%Mod;
    }
    return ans;
}

int aid[N];
vec<int>chk;
void dfs2(int u,int fa,int d,int cnt){
    if(d == mids){
        chk.pb((aid[u]<<12)|cnt);
        return;
    }
    for(auto v:G[u]){
        if(v!=fa){
            dfs2(v,u,d+1,cnt);
        }
    }
}

struct S{
    ll x1,x2,x3;
};
int par[N];
vec<ll>stk,vals;
vec<S>chkss;
vec<vec<S>>k1(N+1),k2(N+1);

void dfs3(int u,int fa){
    par[u] = fa;
    dep[u] = (int)stk.size();
    stk.pb(u);
    if(dep[u] >= mids){
        ll val = a[u] - dep[stk[dep[u] - mids]];
        chkss.pb({stk[dep[u] - mids],stk[dep[u] - mids+1],val});
        vals.pb(val);
    }
    for(auto x : G[u]){
        if(x!=fa){
            dfs3(x,u);
        }
    }
    stk.pob();
}

vec<ll>dp(N+1,0),c1(N+1,0),p1(N+1,0),p2(N+1,0);
vec<S>chkssss;

void dfs4(int u,int fa,int rt,ll &ans){
    if(u == rt){
        for(auto v:G[rt]){
            int siz = chkssss.size();
            for(auto x:k2[v]){
                int chk = x.x1;
                ll x2 = x.x2;
                chkssss.pb({chk,dp[chk],c1[chk]});
                dp[chk] = (p1[chk]*i2[1+x2]%Mod - 1+Mod)%Mod;
                c1[chk] = (p2[chk]-x2+Mod)%Mod;
            }
            dfs4(v,rt,rt,ans);
            while((int)chkssss.size()>siz){
                dp[chkssss.ba().x1] = chkssss.ba().x2;
                c1[chkssss.ba().x1] = chkssss.ba().x3;
                chkssss.pob();
            }
        }
        return ;
    }
    for(auto &x : k1[u]){
        int chk = x.x1;
        ll p = x.x2,p2 = x.x3;
        ans = (ans + (dp[chk]*(p-1)%Mod - c1[chk]*p2%Mod)%Mod + Mod)%Mod;
    }
    int siz = chkssss.size();
    for(auto &x:k1[u]){
        int chk = x.x1;
        ll p = x.x2;
        chkssss.pb({chk,dp[chk],0});
        dp[chk] *= p;
        dp[chk]%=Mod;
    }
    for(auto v:G[u]){
        if(v == fa)continue;
        int siz2 = chkssss.size();
        for(auto &x:k2[v]){
            int chk = x.x1;
            ll p = x.x2;
            chkssss.pb({chk,dp[chk],0});
            dp[chk] *= i2[1+p];
            dp[chk]%=Mod;
        }
        dfs4(v,u,rt,ans);
        while((int)chkssss.size()>siz2){
            dp[chkssss.ba().x1] = chkssss.ba().x2;
            chkssss.pob();
        }
    }
    while((int)chkssss.size()>siz){
        dp[chkssss.ba().x1] = chkssss.ba().x2;
        chkssss.pob();
    }
}

void solve(){
    cnts = 0;
    cin>>n>>k;
    ffor(i,1,n)G[i].clear();
    ffor(i,2,n){
        int u,v;
        cin>>u>>v;
        G[u].pb(v),G[v].pb(u);
    }
    ffor(i,1,n){
        ffor(j,1,n){
            dis[i][j] = -1;
        }
    }
    ll ans = n % Mod;
    ffor(i,1,n)cin>>a[i];
    ffor(i,1,n){
        cnts += bfs(i);
    }
    cnts /=2;
    ans = (ans + cnts)%Mod;
    if(k>0||k&1){
        cout<<ans<<'\n';
        return ;
    }else if(k == 0){
        ffor(u,1,n){
            dep[u] = 0;
            cnts = 0;
            chks = u;
            ll cnt = dfs(u,-1);
            ans = (ans + cnt%Mod - cnts%Mod + Mod)%Mod;
        }
        cout<<ans<<'\n';
        return ;
    }
    ll mid = -k;
    if((mid&1)||mid/2 >= n){
        cout<<ans<<'\n';
        return ;
    }
    mids = mid/2;

    vec<ll>va(a+1,a+n+1);
    sort(va.begin(),va.end());
    va.erase(unique(va.begin(),va.end()),va.end());
    ffor(i,1,n) aid[i] = lower_bound(va.begin(),va.end(),a[i]) - va.begin();

    vec<ll>cnts;
    ffor(i,1,n){
        chk.clear();
        for(auto u:G[i]){
            dfs2(u,i,1,u);
        }
        sort(chk.begin(),chk.end());
        ffor(j,0,(int)chk.size()-1){
            int f = j;
            cnts.clear();
            while(f<(int)chk.size() && (chk[f]>>12) == (chk[j]>>12)){
                int t = f;
                while(t < (int)chk.size() && chk[t] == chk[f])t++;
                cnts.pb(t-f);
                f = t;
            }
            if(cnts.size() >= 3){
                ll s1=0,s2=0,s3=1;
                for(auto x:cnts){
                    s2 = (s2+s1*x)%Mod;
                    s1 = (s1+x)%Mod;
                    s3 = s3*(1+x)%Mod;
                }
                ans = (ans + (s3-1-s1-s2)%Mod + Mod)%Mod;
            }
            j = f-1;
        }
    }
    
    static vec<int> bkt[N];
    vec<ll>chk1(n+1,1),chk2(n+1,0);
    vec<int>cnt;
    ffor(u,1,n){
        stk.clear(),vals.clear(),chkss.clear();
        ffor(i,1,n){
            k1[i].clear(),k2[i].clear();
        }
        dfs3(u,-1);
        if(chkss.empty())continue;
        sort(vals.begin(),vals.end());
        vals.erase(unique(vals.begin(),vals.end()),vals.end());
        int m = vals.size();
        for(auto &i:chkss){
            int id = lower_bound(vals.begin(),vals.end(),i.x3) - vals.begin();
            bkt[i.x2].pb(id);
        }
        ffor(e,1,n){
            if(bkt[e].empty()) continue;
            cnt.clear();
            for(int id : bkt[e]){
                if(!chk2[id]) cnt.pb(id);
                chk2[id]++;
            }
            for(int id : cnt){
                k2[e].pb({id,chk2[id],0});
                chk2[id] = 0;
            }
            bkt[e].clear();
        }
        ffor(x,1,n){
            cnt.clear();
            for(int e : G[x]){
                if(e == par[x]) continue;
                for(auto &it : k2[e]){
                    int id = it.x1;
                    ll c = it.x2;
                    if(!chk2[id]) cnt.pb(id);
                    chk1[id] = chk1[id]*(1+c)%Mod;
                    chk2[id] = (chk2[id]+c)%Mod;
                }
            }
            for(int y : cnt){
                k1[x].pb({y,chk1[y],chk2[y]});
                chk1[y] = 1;
                chk2[y] = 0;
            }
        }
        if(k1[u].empty()) continue;
        ffor(i,0,m){
            dp[i] = c1[i] = p1[i] = p2[i] = 0;
        }
        for(auto &x:k1[u]){
            int chk = x.x1;
            p1[chk] = x.x2;p2[chk] = x.x3;
            dp[chk] = (x.x2 - 1+Mod)%Mod;
            c1[chk] = x.x3;
        }
        chkssss.clear();
        dfs4(u,-1,u,ans);
    }
    cout<<ans<<'\n';
}

int main(){
    ffor(i,1,N-1){
        i2[i] = power(i,Mod-2);
    }
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}

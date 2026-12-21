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
ll dis[N][N],a[N],n,k;
vec<int>G[N];
int bfs(int x){
    queue<int>q;
    q.push(x);
    dis[x][x] = 0;
    while(!q.empty()){
        int u = q.front();q.pop();
        for(auto i:G[u]){
            if(dis[x][i] == -1){
                dis[x][i] = dis[x][u]+1;
                q.push(i);
            }
        }
    }
    ll cnt = 0;
    ffor(i,1,n){
        if(i==x)continue;
        if(abs(a[i] - a[x]) == dis[x][i]+k){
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
vec<pll>chk;
void dfs2(int u,int fa,int d,int cnt){
    if(d == mids){
        chk.pb({a[u],cnt});return;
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
vec<ll>stk,vals;
vec<S>chkss;vec<vec<S>>k1(N+1),k2(N+1);
void dfs3(int u,int fa){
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
    }stk.pob();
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
            while(chkssss.size()>siz){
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
        ans += (dp[chk]*(p-1)%Mod - c1[chk]*p2 %Mod)%Mod+Mod;
        ans %=Mod;
    }
    int siz = chkssss.size();
    for(auto &x:k1[u]){
        int chk = x.x1;
        ll p = x.x2,p2 = x.x3;
        chkssss.pb({chk,dp[chk],0});
        dp[chk] *= p;
        dp[chk]%=Mod;
    }
    for(auto v:G[u]){
        if(v == fa)continue;
        int siz2 = chkssss.size();
        for(auto &x:k2[v]){
            int chk = x.x1;
            ll p = x.x2,p2 = x.x3;
            chkssss.pb({chk,dp[chk]});
            dp[chk] *= i2[1+p];
            dp[chk]%=Mod;
        }
        dfs4(v,u,rt,ans);
        while(chkssss.size()>siz2){
            dp[chkssss.ba().x1] = chkssss.ba().x2;
            chkssss.pob();
        }
    }
    while(chkssss.size()>siz){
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
    ll ans = n;
    ffor(i,1,n)cin>>a[i];
    ffor(i,1,n){
        cnts += bfs(i);
    }
    cnts /=2;
    ans+= cnts;
    if(k>0||k&1){
        cout<<ans<<endl;
        return ;
    }else if(k == 0){
        ffor(u,1,n){
            dep[u] = 0;
            cnts = 0;
            chks = u;
            ll cnt = dfs(u,-1);
            ans += cnt%Mod - cnts%Mod + Mod;
            ans%=Mod;
        }
        cout<<ans<<endl;
        
        return ;
    }
    ll mid = -k;
    if((mid&1)||mid/2 >= n){
        cout<<ans<<endl;
        return ;
    }
    mids = mid/2;
    vec<ll>cnts;
    ffor(i,1,n){
        chk.clear();
        for(auto u:G[i]){
            dfs2(u,i,1,u);
        }
        sort(chk.begin(),chk.end());
        ffor(j,0,(int)chk.size()-1){
            ll f = j;
            cnts.clear();
            while(f<chk.size() && chk[f].fi == chk[j].fi){
                int t = f;
                while(t < chk.size() && chk[t] == chk[f])t++;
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
                ans += s3-1-s1%Mod+Mod-s2%Mod + Mod;
                ans%=Mod;
            }
            j = f-1;
        }

    }
    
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
            i.x3 = lower_bound(vals.begin(),vals.end(),i.x3) - vals.begin();
        }
        sort(chkss.begin(),chkss.end(),[](S &s1,S &s2){
            if(s1.x1!=s2.x1)return s1.x1<s2.x1;
            if(s1.x2!=s2.x2)return s1.x2<s2.x2;
            return s1.x3<s2.x3;
        });
        vec<ll>chk1(m+1,1),chk2(m+1,0),cnt;
        ffor(i,0,(int)chkss.size()-1){
            int x = chkss[i].x1,j=i;
            cnt.clear();
            while(j < chkss.size() && chkss[j].x1 == x){
                int t=j,x2 = chkss[j].x2,x3 = chkss[j].x3;
                while(t<chkss.size() && chkss[t].x1 == x && chkss[t].x2 == x2 && chkss[t].x3 == x3)t++;
                ll cntss = t-j;
                k2[x2].pb({x3,cntss,0});
                if(!chk2[x3]) cnt.pb(x3);
                chk1[x3]*=(1+cntss)%Mod;chk1[x3]%=Mod;
                chk2[x3] += cntss;chk2[x3]%=Mod;
                j = t;
            }
            for(auto y:cnt){
                k1[x].pb({y,chk1[y],chk2[y]});
                chk1[y] = 1;
                chk2[y] = 0;
            }
            i=j-1;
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
    cout<<ans<<endl;

}

int main(){
    ffor(i,1,N){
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
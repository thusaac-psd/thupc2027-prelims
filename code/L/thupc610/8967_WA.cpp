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
    ffor(i,1,n){
        chk.clear();
        for(auto u:G[i]){
            dfs2(u,i,1,u);
        }
        sort(chk.begin(),chk.end());
        ffor(j,0,(int)chk.size()-1){
            ll f = j;
            vec<ll>cnts;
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
                ans += s3-1-s1-s2 + Mod;
                ans%=Mod;
            }
            j = f-1;
        }

    }

    cout<<ans<<endl;

}

int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
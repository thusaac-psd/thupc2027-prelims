#include<bits/stdc++.h>
bool Mbg;
using namespace std;
#define vec vector
#define pb push_back
#define eb emplace_back
#define SZ(vec) (int)((vec).size())
#define all(vec) (vec).begin(),(vec).end()
#define pii pair<int,int>
#define x first
#define y second
#define mp make_pair
#define exc(expr) if(expr)continue;
#define stop(expr) if(expr)break;
#define ret(expr) if(expr)return;
#define deb(var) std::cerr<<#var<<'='<<(var)<<"; "
#define debl(var) std::cerr<<#var<<'='<<(var)<<";\n"
#define debs(...) std::cerr << "(" << #__VA_ARGS__ << ")=(", deb_out(__VA_ARGS__)
void deb_out() { cerr<<");\n"; }
template <typename H>void deb_out(H h) { std::cerr << h << ");\n"; }
template <typename H, typename...T>void deb_out(H h, T... t){ std::cerr << h << ","; deb_out(t...); }
template<typename T>std::ostream& operator <<(std::ostream& os,const vector<T>& arr){
    if(arr.empty())return os;
    os<<arr[0];
    for(int i=1;i<arr.size();i++)os<<' '<<arr[i];
    return os;
}
#define ins insert
#define era erase
#define lb lower_bound
#define ub upper_bound
#define int long long
#define INF (long long)(1.1004e18)
template<typename T>bool Min(T &x,const T &y){return x>y?x=y,1:0;}
template<typename T>bool Max(T &x,const T &y){return x<y?x=y,1:0;}
const int mod=998244353;
void Add(int &x,const int &y){x=x+y<mod?x+y:x+y-mod;}
void Dec(int &x,const int &y){x=x>=y?x-y:x-y+mod;}
int fpm(int x,int y){
    int ans=1;for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)ans=1ll*x*ans%mod;return ans;
}
int Inv(int x){ return fpm(x,mod-2); }

int n,q,c[100010],t[100010],qx[100010],qc[100010],qt[100010];
vec<int> lsh;
const int S=6e7;
signed w[S],ls[S],rs[S],tag[S];
int tot;
// cnt[<x] - x >=0  1<=x<=n
void pu(int u,int l,int r){
    int mid=(l+r)>>1;
    w[u]=min(ls[u]?w[ls[u]]:-mid,rs[u]?w[rs[u]]:-r)+tag[u];
}
void mk(int u,int x){
    tag[u]+=x;
    w[u]+=x;
}
int newnode(int l,int r){
    ++tot;
    assert(tot<S);
    w[tot]=-r;
    return tot;
}
void upd(signed &u,int l,int r,int L,int R,int x){
    if(R<l||r<L)return;
    if(!u)u=newnode(l,r);
    if(L<=l&&R>=r)mk(u,x);
    else{
        int mid=(l+r)>>1;
        upd(ls[u],l,mid,L,R,x);
        upd(rs[u],mid+1,r,L,R,x);
        pu(u,l,r);
    }
}
int qry(int u,int l,int r,int L,int R){
    if(r<L||R<l)return INF;
    if(!u)return -min(r,R);
    if(L<=l&&R>=r)return w[u];
    int mid=(l+r)>>1;
    return min(qry(ls[u],l,mid,L,R),qry(rs[u],mid+1,r,L,R))+tag[u];
}
int fd(int t){
    return lower_bound(all(lsh),t)-lsh.begin()+1;
}
int N;
signed rt[200010];
int bit[200010];
void add(int t,int c,int x){
    t=N+1-t;
    for(int i=t;i<=N;i+=i&-i){
        bit[i]+=x;
        upd(rt[i],1,n,c+1,n,x);
    }
}
int get(){
    int i=0,cnt=n,mn=INF;
    for(int k=20;~k;k--){
        if(i+(1<<k)<=N){
            int cnt2=cnt-bit[i+(1<<k)];
            int mn2=min(mn,rt[i+(1<<k)]?(int)w[rt[i+(1<<k)]]:-n);
            if(mn2+cnt2>=0){
                i+=1<<k;
                mn=mn2,cnt=cnt2;
            }
        }
    }
    i=N-i;
    int ans=!i?0:lsh[i-1];
    if(ans==INF)ans=-1;
    return ans;
}
void work(){
    w[0]=INF;
    cin>>n>>q;
    lsh.pb(INF);
    for(int i=1;i<=n;i++){
        cin>>c[i]>>t[i];
        if(t[i]==-1)t[i]=INF;
        lsh.pb(t[i]);
        c[i]=min(c[i],n);
    }
    for(int i=1;i<=q;i++){
        cin>>qx[i]>>qc[i]>>qt[i];
        if(qt[i]==-1)qt[i]=INF;
        lsh.pb(qt[i]);
        qc[i]=min(qc[i],n);
    }
    sort(all(lsh));
    lsh.erase(unique(all(lsh)),lsh.end());
    N=lsh.size();

    for(int i=1;i<=n;i++){
        t[i]=fd(t[i]);
        add(t[i],c[i],1);
    }
    cout<<get()<<"\n";
    for(int i=1;i<=q;i++){
        int x=qx[i];
        add(t[x],c[x],-1);
        t[x]=fd(qt[i]);c[x]=qc[i];
        add(t[x],c[x],1);
        cout<<get()<<"\n";
    }
}
bool Med;
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T=1;while(T--)work();
    // cerr<<"Time: "<<clock()<<" ms;\n";
    cerr<<"Memory: "<<abs(&Med-&Mbg)/1024.0/1024.0<<" MiB.\n";
}
/*
- CONTINUE, NON-STOPPING, FOR THE FAITH
- START TYPING IF YOU DON'T KNOW WHAT TO DO
- STOP TYPING IF YOU DON'T KNOW WHAT YOU'RE DOING
*/
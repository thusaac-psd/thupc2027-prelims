#include<bits/stdc++.h>
// #pragma GCC optimize("Ofast,no-stack-protector,fast-math",3)
#define cln cerr<<"Line:   "<<__LINE__<<"    "
#define pct __builtin_popcountll
#define ctz __builtin_ctzll
#define mkp make_pair
#define MST(x) memset(x,0,sizeof(x))
#define all(x) x.begin(),x.end()
using namespace std;
constexpr int N=(1<<21)+100,_g=3,M1=1e9+7,M2=1e9+9,M=998244353;
using ll=long long;
namespace fast_io{
    char buf[N+10],*p1,*p2,c;
#define gc (p1==p2&&(p2=(p1=buf)+fread(buf,1,N,stdin),p1==p2))?EOF:*p1++
template<typename _Tp>
    void read(_Tp &x){
        int f=0;for(c=gc;c<48;c=gc)f^=c=='-';
        for(x=0;c>47;x=(x<<1)+(x<<3)+(48^c),c=gc);
        if(f)x=-x;
    }
template<typename _Tp,typename..._tps>
    void read(_Tp &x,_tps&...y){read(x),read(y...);}
    char ob[N+100],stk[505];int tp,ot;
    void fls(){fwrite(ob,1,ot,stdout),ot=0;}
    int cntt;
template<typename _Tp>
    static inline void write(_Tp x,char c){
        if(!cntt)atexit(fls),cntt=1;
        while(x>9)stk[++tp]=48^(x%10),x/=10;
        for(ob[ot++]=48^x;tp;ob[ot++]=stk[tp--]);
        ob[ot++]=c;if(ot>N)fls();
    }
    void gst(string &s){
        char c=gc;
        while(c<'a'||c>'z')c=gc;
        s.clear();
        while(c>='a'&&c<='z')s+=c,c=gc;
    }
}
using fast_io::read;
using fast_io::write;
#define pli pair<ll,int>
#define pii pair<int,int>
#define pll pair<ll,ll>
using ul=unsigned long long;
mt19937_64 rg(random_device{}());
const ll INF=3e18;
template<typename tp1,typename tp2>
    void ckmx(tp1 &x,const tp2 &y){x<y?x=y:0;}
template<typename tp1,typename tp2>
    void ckmn(tp1 &x,const tp2 &y){x>y?x=y:0;}
void add(int &x,int y){(x+=y)>=M?x-=M:0;}
void del(int &x,int y){(x-=y)<0?x+=M:0;}
void add(int &x,ul y,int z){x=(y*z+x)%M;}
void del(int &x,ul y,int z){(x-=y*z%M)<0&&(x+=M);}
int qp(ll a,ll x=M-2){
    int res=1;for(;x;x>>=1,a=a*a%M)
        (x&1)&&(res=a*res%M);return res;
}
int qp(ll a,ll x,int M){
    int res=1;for(;x;x>>=1,a=a*a%M)
        (x&1)&&(res=a*res%M);return res;
}
namespace MATH{
    vector<int>jc,nv,_nv;
    int dv2(int x){return x&1?x+M>>1:x>>1;}
    int C(int n,int m){
        assert(m<=n);
        return 1ll*jc[n]*nv[m]%M*nv[n-m]%M;
    }
    int P(int n,int m){
        return 1ll*jc[n]*nv[n-m]%M;
    }
    int D(int n,int m){
        if(n<0||m<0)return 0;
        if(!n)return 1;
        if(!m)return 0;
        return C(n+m-1,m-1);
    }
    void init(int n){
        int x;
        jc.resize(n+2);
        jc[0]=jc[1]=1;
        nv=_nv=jc;
        for(x=2;x<=n;++x){
            jc[x]=1ll*x*jc[x-1]%M;
            _nv[x]=ll(M-M/x)*_nv[M%x]%M;
            nv[x]=1ll*nv[x-1]*_nv[x]%M;
        }
    }
}
struct DET{
    int a[3005][3005],n;
    int run(){
        if(!n)return 1;
        int x,y,z,k,res=1;
        for(x=1;x<=n;++x){
            for(y=x;y<=n&&!a[y][x];++y);
            if(y>n)return 0;
            if(y>x){
                for(k=1;k<=n;++k)swap(a[x][k],a[y][k]);
                res&&(res=M-res); 
            }
            k=qp(a[x][x]);
            res=1ll*res*a[x][x]%M;
            for(z=1;z<=n;++z)
                a[x][z]=1ll*a[x][z]*k%M;
            for(y=1;y<=n;++y)
                if(x!=y){
                    k=a[y][x];
                    for(z=1;z<=n;++z)
                        del(a[y][z],a[x][z],k);
                }
        }
        for(x=1;x<=n;++x)
            res=1ll*res*a[x][x]%M;
        return res;
    }
};
ll Gcd(ll x,ll y){
    if(!x||!y)return x|y;
    int k=min(ctz(x),ctz(y));
    ll d;y>>=ctz(y);
    while(x){
        x>>=ctz(x),d=x-y;
        if(x<y)y=x;
        if(d<0)x=-d;
        else x=d;
    }return y<<k;
}
using vt=vector<int>;
using ll=long long;
using ul=unsigned long long;
constexpr int bceil(int n){return 1<<(std::__lg(n-1)+1);}
template<int mod>struct NTT{
    constexpr int dil(int x){return x>>31?x+mod:x;}
    constexpr int mul(ul x,int y){return x*y%mod;}
    constexpr int qpow(int a,int b,int r=1){for(;b;a=mul(a,a),b>>=1){r=b&1?mul(r,a):r;}return r;}
    int w[N>>1],wI[N>>1],F[N],G[N];
    void init(int n){
        int l=bceil(n)>>1;w[0]=wI[0]=1;
        for(int i=1;i<l;i<<=1){w[i]=qpow(_g,((mod-1)>>2)/i),wI[i]=qpow(_g,mod-1-((mod-1)>>2)/i);}
        for(int i=1;i<l;++i){w[i]=mul(w[i&(i-1)],w[i&-i]),wI[i]=mul(wI[i&(i-1)],wI[i&-i]);}
    }
    void dif(int *f,int lim){
        for(int l=lim>>1,r=lim;l;l>>=1,r>>=1)
            for(int*j=f,*o=w;j!=f+lim;j+=r,++o)
                for(int*k=j,x,y;k!=j+l;++k)
                    (x=*k)>=mod&&(x-=mod),y=mul(k[l],*o),*k=x+y,k[l]=x-y+mod;
    }
    void dit(int *f,int lim){
        for(int l=1,r=2;l<lim;l<<=1,r<<=1)
            for(int*j=f,*o=wI;j!=f+lim;j+=r,++o)
                for(int*k=j,x,y;k!=j+l;++k)
                    x=*k,y=mod-k[l],(*k=x-y)<0&&(*k+=mod),k[l]=mul(x+y,*o);
        for(int i=0,p=mod-(mod-1)/lim;i<lim;++i)f[i]=1ll*f[i]*p%mod;
    }
    void mul(int *f,int *g,int n){
        dif(f,n),dif(g,n);
        for(int i=0;i<n;++i)f[i]=1ll*f[i]*g[i]%M;
        dit(f,n);
    }
    void mul(int *f,int n){
        dif(f,n);int i;
        for(i=0;i<n;++i)f[i]=1ll*f[i]*f[i]%M;
        dit(f,n);
    }
    vt mg(vt f,vt g){
        if(f.empty()||g.empty())return{};
        int r=bceil(f.size()+g.size()+1),i;
        for(i=0;i<r;++i)F[i]=G[i]=0;
        for(i=0;i<f.size();++i)F[i]=f[i];
        for(i=0;i<g.size();++i)G[i]=g[i];
        mul(F,G,r);
        vt h(F,F+f.size()+g.size()-1);
        return h;
    }
};
// NTT<M>ntt;
struct NTP{};
template<typename tp1,int N>
struct Htb{
    static constexpr int M=1e7+19;
    int hd[M+3],to[N],ct;
    tp1 ed[N];
    static int hc(ul v){
        v^=v<<13,v^=v>>7;
        return (v^(v<<17))%M;
    }
    int operator[](tp1 x){
        int &p=hd[hc(x)];
        for(int i=p;i;i=to[i])
            if(ed[i]==x)return i;
        ed[++ct]=x,to[ct]=p;
        return p=ct;
    }
    void clear(){while(ct)hd[hc(ed[ct--])]=0;}
};
// using namespace MATH;
using LL=__int128_t;
using ld=double;
const int RP=1.6e7+100;
bitset<N>vs;
int to[RP],ed[RP],cnt;
int T,n,m,K,X,Y,Q,mst,md,ans,F[N],f[N],cntt,a[N],p[N];
string s;
vt f1[300005];
struct Htbb{
    static constexpr int M=1e7+19;
    int hd[M+3],to[N],ct,v[N];
    ul ed[N];
    static int hc(ul v){
        v^=v<<13,v^=v>>7;
        return (v^(v<<17))%M;
    }
    int operator[](ul x){
        int &p=hd[hc(x)];
        for(int i=p;i;i=to[i])
            if(ed[i]==x)return i;
        ed[++ct]=x,to[ct]=p;
        return p=ct;
    }
    int fd(ul x){
        int &p=hd[hc(x)];
        for(int i=p;i;i=to[i])
            if(ed[i]==x)return i;
        return 0;
    }
    void clear(){while(ct)hd[hc(ed[ct--])]=0;}
}ht;
struct bdh{
    vector<ul>a;
    void init(){
        int n=s.size(),v1,v2;
        a.resize(n+1);
        v1=v2=0;
        for(int i=1;i<=n;++i){
            v1=(141719ll*v1+s[i-1])%M1;
            v2=(417191ll*v2+s[i-1])%M2;
            a[i]=ul(v1)<<31|v2;
        }
    }
    void initr(){
        int n=s.size(),v1,v2,s1,s2;
        a.resize(n+1);
        v1=v2=0;
        s1=s2=1;
        for(int i=1;i<=n;++i){
            v1=(1ll*s1*s[i-1]+v1)%M1;
            v2=(1ll*s2*s[i-1]+v2)%M2;
            a[i]=ul(v1)<<31|v2;
            s1=141719ll*s1%M1;
            s2=417191ll*s2%M2;
        }
    }
}H1[300005],H2[300005];
int gf(int x){return x==f[x]?x:f[x]=gf(f[x]);}
void dec(int);
void ref(int p){
    // cln<<p<<endl;
    if(ed[p]){
        int st=p;
        // cln<<cnt<<" "<<ed[p]<<" "<<to[p]<<" "<<ed[to[p]]<<endl;
        while(p)dec(ed[p]),p=to[p];
        ed[st]=0;
    }
}
void dec(int x){
    // cln<<x<<endl;
    if(!vs[x]){
        vs[x]=1,++K;
        // cln<<x<<" "<<m<<" "<<f1[x].size()<<" "<<a[x]<<endl;
        for(int i=m;i<=a[x];++i)
            ref(f1[x][i]);
    }
}
int cc[RP];
void sol(int k1){
    int i,j,k,l,r,x,y,z;
    // for(i=1;i<=cc[m];++i)assert(!ht.v[i]);
    for(i=1;i<=k1;++i){
        int q=ht[H1[p[i]].a[m]];
        H1[p[i]].a[m]=q;
        // if(ht.v[q])assert(ed[ht.v[q]]);
        ed[++cnt]=i,to[cnt]=ht.v[q],ht.v[q]=cnt;
    }
    for(i=1;i<=k1;++i){
        r=H2[p[i]].a[m]=ht.fd(H2[p[i]].a[m]);
        if(r){
            f1[i][m]=ht.v[r];
        }else f1[i][m]=0;
    }
    for(i=1;i<=k1;++i)if(vs[i]&&f1[i][m])ref(f1[i][m]);
    cc[m]=ht.ct;
    for(i=1;i<=cc[m];++i)ht.v[i]=0;
    ht.clear();
}
void sol2(int k1){
    // sol(k1);return;
    int i,j,k,l,r,x,y,z;
    // for(i=1;i<=cc[k1];++i)assert(ht.v[i]==0);
    for(i=1;i<=k1;++i){
        int q=H1[p[i]].a[m];
        // cln<<m<<" "<<q<<" "<<cc[m]<<endl;
        // assert(q>=0&&q<=cc[m]);
        ed[++cnt]=i,to[cnt]=ht.v[q],ht.v[q]=cnt;
    }
    for(i=1;i<=k1;++i){
        r=H2[p[i]].a[m];
        if(r){
            f1[i][m]=ht.v[r];
        }else f1[i][m]=0;
    }
    for(i=1;i<=k1;++i)if(vs[i]&&f1[i][m])ref(f1[i][m]);
    for(i=1;i<=cc[m];++i)ht.v[i]=0;
}
int main(){
    ios::sync_with_stdio(false),cin.tie(0);
    int i,j,k,l,r,x,y,z,tt=0;
    // ht[0]=1;
    // cln<<ht.ct<<" "<<ht[0]<<endl;
    read(n),m=M;
    for(x=1;x<=n;++x){
        fast_io::gst(s);
        a[x]=s.size();
        ckmn(m,s.size());
        H1[x].init();
        reverse(all(s));
        H2[x].initr();
        p[x]=x;
    }
    sort(p+1,p+n+1,[&](int x,int y){
        return a[x]>a[y];
    });
    for(x=1;x<=n;++x){
        a[x]=H1[p[x]].a.size()-1;
        f1[x].resize(a[x]+1);
    }
    for(x=1;x<=n;++x)vs[x]=x==1;
    for(i=2;i<=n;++i)
        for(m=a[i-1];m>a[i];--m)
            sol(i-1);
    m=a[n],sol(n);
    while(K<n-1)--m,sol(n);
    swap(ans,m),K=cnt=0;
    for(x=1;x<=n;++x)swap(H1[x],H2[x]);
    for(x=1;x<=n;++x)vs[x]=x==1;
    for(i=2;i<=n;++i)
        for(m=a[i-1];m>a[i];--m)
            sol2(i-1);
    m=a[n],sol2(n);
    while(K<n-1){
        --m;
        // cln<<m<<" "<<ans<<endl;
        if(m<ans)sol(n);
        else sol2(n);
    }
    ckmn(ans,m);
    printf("%d\n",ans);
    return 0;
}
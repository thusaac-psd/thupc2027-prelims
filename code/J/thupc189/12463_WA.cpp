#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define inf INT_MAX
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
template<typename T>inline void read(T &n){
    T w=1; n=0; char ch=getchar();
    while (!isdigit(ch) && ch!=EOF){ if (ch=='-') w=-1; ch=getchar(); }
    while (isdigit(ch) && ch!=EOF){ n=(n<<3)+(n<<1)+(ch&15); ch=getchar(); }
    n*=w;
}
template<typename T>inline void write(T x){
    if (x==0){ putchar('0'); return ; }
    T tmp;
    if (x>0) tmp=x;
    else tmp=-x;
    if (x<0) putchar('-');
    char F[105];
    long long cnt=0;
    while (tmp){
        F[++cnt]=tmp%10+48;
        tmp/=10;
    }
    while (cnt) putchar(F[cnt--]);
}
#define Min(x,y) x = min(x,y)
#define Max(x,y) x = max(x,y)
struct Suiji{
    #define R ((ll)rand())
    Suiji(){
        srand(1);
        // srand((unsigned)time(NULL));
        return ;
    }
    ll rrr(){
        return R*R*R*R+R*R*R+R*R+R;
    }
    ll M(ll l,ll r){
        ll ans,mod;
        ans=rrr();
        mod=r-l+1;
        ans=(ans%mod+mod)%mod;
        return ans+l;
    }
}suiji;
#define M(l,r) (suiji.M(l,r))
//基础配置=================================================================================
const ll N = 300005, Len = 10;
struct Gen{
    ll n,m;
    char ch[N];
    ll a[N], b[N];
    /*
    void init(){
        ll i;
        n = M(1,Len); m = M(0,2*n);
        fr(i,1,n) a[i] = 0;
        while (m--){
            ll x = M(1,n), c = a[x];
            a[x] ^= 1;
            rfr(i,x-1,1){
                if (a[i]==c){
                    a[i] ^= 1;
                    break;
                }
            }
            fr(i,x+1,n){
                if (a[i]==c){
                    a[i] ^= 1;
                    break;
                }
            }
        }
    }
    void solve(vector<ll> opt){
        ll i,j;
        fr(i,1,n) b[i] = 0;
        for (auto x:opt){
            ll c = b[x];
            // printf("x = %lld\n",x);
            b[x] ^= 1;
            rfr(i,x-1,1){
                if (b[i]==c){
                    b[i] ^= 1;
                    break;
                }
            }
            fr(i,x+1,n){
                if (b[i]==c){
                    b[i] ^= 1;
                    break;
                }
            }
            // fr(i,1,n) printf("%lld",b[i]); putchar('\n');
        }
        fr(i,1,n){
            if (a[i]!=b[i]){
                printf("not same\n");
                fr(i,1,n) printf("%lld",a[i]); putchar('\n');
                fr(i,1,n) printf("%lld",b[i]); putchar('\n');
                exit(0);
            }
        }
        if (opt.size()>=n){
            printf("too many operations\n");
            fr(i,1,n) printf("%lld",a[i]); putchar('\n');
            fr(i,1,n) printf("%lld",b[i]); putchar('\n');
            exit(0);
        }
        printf("ok\n");
    }
    */
    // /*
    void init(){
        ll i;
        read(n);
        scanf("%s",ch+1);
        fr(i,1,n) a[i] = ch[i]-'0';
    }
    void solve(vector<ll> opt){
        printf("%lld\n",(ll)opt.size());
        for (auto x:opt) printf("%lld ",x);
        putchar('\n');
    }
    // */
    ll get_n(){ return n; }
    ll get_a(ll x){ return a[x]; }
}gen;
ll n,m;
char ch[N];
ll a[N];
bool rev_flag;
vector<ll> opt;
bool check(){
    ll i,j;
    if (a[1]==a[2]) return true;
    if (a[n-1]==a[n]) return true;
    fr(i,1,n-2){
        if (a[i]==a[i+1] && a[i+1]==a[i+2]) return true;
    }
    return false;
}
void clr_work(){
    ll i,j;
    fr(i,1,n-2){
        if (a[i] && a[i+1] && a[i+2]){
            opt.push_back(i+1);
            a[i] = a[i+1] = a[i+2] = 0;
        }
    }
    if (a[1] && a[2]){
        opt.push_back(1);
        a[1] = a[2] = 0;
    }
    if (a[n-1] && a[n]){
        opt.push_back(n);
        a[n-1] = a[n] = 0;
    }
}
void solve(){
    ll i,j,pos;
    fr(pos,1,n-2)
        if (a[pos]==a[pos+1] && a[pos+1]==a[pos+2]) break;
    // assert(pos<=n-2);
    ll lf=pos,rh=pos+2;
    while (rh<=n && !a[rh]) rh++;
    while (lf>=1 && !a[lf]) lf--;
    // assert(rh<=n), assert(lf>=1);
    // printf("lf = %lld, optsize = %lld\n",lf,(ll)opt.size());
    while (lf>2){
        opt.push_back(lf+2);
        a[lf+1] = a[lf+2] = a[rh-1] = 1;
        opt.push_back(lf+1);
        a[lf] = a[lf+1] = a[lf+2] = 0;
        while (rh>=1 && a[rh-1]) rh--;
        while (lf>=1 && !a[lf]) lf--;
        while (a[rh] && a[rh+1] && a[rh+2]){
            opt.push_back(rh+1);
            a[rh] = a[rh+1] = a[rh+2] = 0;
            while (rh<=n && !a[rh]) rh++;
        }
    }
    if (a[1] && a[2]){
        opt.push_back(1);
        a[1] = a[2] = 0;
    }
}
void work(){
    ll i,j;
    gen.init();
    n = gen.get_n();
    fr(i,1,n) a[i] = gen.get_a(i);
    a[0] = a[n+1] = a[n+2] = a[n+3] = 0;
    // fr(i,1,n) printf("%lld",a[i]); putchar('\n');
    // read(n);
    // scanf("%s",ch+1);
    // fr(i,1,n) a[i] = ch[i]-'0';
    if (!check()){ printf("-1\n"); return ; }
    rev_flag = false, opt.clear();
    if (a[n]==a[n-1]){
        rev_flag = true;
        fr(i,1,n/2) swap(a[i],a[n-i+1]);
    }
    clr_work();
    if (a[1]==a[2]){
        if (a[1]==1){
            opt.push_back(1);
            a[1] = a[2] = 0;
        }
    }
    else {
        solve();
    }
    clr_work();
    if (a[3]==1){
        opt.push_back(1);
        a[1] = a[2] = 1;
        opt.push_back(2);
        a[1] = a[2] = a[3] = 0;
    }
    // fr(i,1,n) printf("%lld ",a[i]); putchar('\n');
    fr(i,4,n){
        if (!a[i]) continue;
        if (!a[i+1]){
            opt.push_back(i-2);
            a[i-2] = a[i-1] = 1;
            opt.push_back(i-1);
            a[i-2] = a[i-1] = a[i] = 0;
        }
        if (a[i] && a[i+1]){
            opt.push_back(2);
            a[1] = a[2] = a[i-1] = 1;
            opt.push_back(i);
            a[i-1] = a[i] = a[i+1] = 0;
            opt.push_back(1);
            a[1] = a[2] = 0;
        }
    }
    // fr(i,1,n) assert(!a[i]);
    reverse(opt.begin(),opt.end());
    for (auto &x:opt)
        if (rev_flag) x = n-x+1;
    gen.solve(opt);
}
int main(){
	// freopen("a.in","r",stdin);
//	freopen(".out","w",stdout);
    ll qt; read(qt);
    // ll qt = 10000;
    while (qt--) work();
    return 0;
}
//g++ chk.cpp -o c -Wall -Wl,--stack=512000000 -std=c++11 -O2
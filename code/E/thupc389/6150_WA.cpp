#include <bits/stdc++.h>
#define ll long long
#define PII std::array<ll,3>

static std::mt19937_64 gen(std::random_device{}());
std::uniform_real_distribution<> dis(0, 1);

ll rd(ll x,ll y){
    ll tmp=x+(y-x)*dis(gen);
    return tmp;
};

template<class T>
void chmax(T &a, T b) {
    if (a < b) {
        a = b;
    }
}

template<class T>
void chmin(T &a, T b) {
    if (a > b) {
        a = b;
    }
}

template<class T>
constexpr T power(T a, ll b) {
    T res = 1;
    for (; b; b /= 2, a *= a) {
        if (b % 2) {
            res *= a;
        }
    }
    return res;
}

template<int MOD>
struct ModInt {
    int x;
    ModInt(long long v = 0) {
        x = int(v % MOD);
        if (x < 0) x += MOD;
    }

    static int mod() { return MOD; }
    int val() const { return x; }

    ModInt inv() const {
        return power(*this, MOD - 2);
    }

    ModInt& operator+=(const ModInt& o) {
        x += o.x;
        if (x >= MOD) x -= MOD;
        return *this;
    }
    ModInt& operator-=(const ModInt& o) {
        x -= o.x;
        if (x < 0) x += MOD;
        return *this;
    }
    ModInt& operator*=(const ModInt& o) {
        x = 1LL * x * o.x % MOD;
        return *this;
    }
    ModInt& operator/=(const ModInt& o) {
        return *this *= o.inv();
    }

    friend ModInt operator+(ModInt a, const ModInt& b) { return a += b; }
    friend ModInt operator-(ModInt a, const ModInt& b) { return a -= b; }
    friend ModInt operator*(ModInt a, const ModInt& b) { return a *= b; }
    friend ModInt operator/(ModInt a, const ModInt& b) { return a /= b; }

    friend std::istream& operator>>(std::istream& is, ModInt& a) {
        long long v;
        is >> v;
        a = ModInt(v);
        return is;
    }
    friend std::ostream& operator<<(std::ostream& os, const ModInt& a) {
        return os << a.x;
    }
};

using Z = ModInt<998244353>;

void ctt(){
    int n;
    std::cin>>n;
    std::vector<PII> emp;
    std::vector<std::vector<PII>> rem(n+1);
    auto D=[&](auto self,int u)->std::vector<PII>{
        if(u<=2) return emp;
        if(rem[u].size()) return rem[u];
        std::vector<PII> t;
        int tl,tr;
        tl=(u/2)/2;
        tr=u/2+(u-u/2)/2;
        t.push_back({tl+1,tr});
        std::vector<PII> l,r;
        l=self(self,u/2);
        r=self(self,u-u/2);
        for(auto p:l) t.push_back(p);
        for(auto p:r){
            t.push_back({p[0]+u/2,p[1]+u/2});
        }
        rem[u]=t;
        return t;
    };  
    std::vector<PII> ans=D(D,n);
    ans.push_back({1,n/2});
    std::cout<<(int)ans.size()<<"\n";
    for(auto p:ans) std::cout<<p[0]<<" "<<p[1]<<"\n";
    std::fflush(stdout);
    std::string s;
    std::cin>>s;
    int sz=(int)s.size();
    std::vector<int> no(n+1,1);
    for(int i=0;i<sz;i++){
        if(s[i]=='1'){
            for(int j=1;j<ans[i][0];j++) no[j]=0;
            for(int j=ans[i][1]+1;j<=n;j++) no[j]=0;  
        }else{
            for(int j=ans[i][0];j<=ans[i][1];j++) no[j]=0;
        }
    }
    for(int i=1;i<=n;i++){
        if(no[i]==1) std::cout<<i<<"\n";
    }
    std::fflush(stdout);
}

int main(){
    //std::ios::sync_with_stdio(false);
    //std::cin.tie(0);
    int t=1;
    //std::cin>>t;
    while(t--){
        ctt();
    }
    return 0;
}
 

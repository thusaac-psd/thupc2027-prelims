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
    std::string s;
    std::vector<int> c1(26,0),c2(26,0);
    std::cin>>s;
    for(auto x:s){
        c1[x-'a']++;
    }
    std::cin>>s;
    for(auto x:s){
        c2[x-'a']++;
    }
    for(int i=0;i<26;i++){
        c1[i]=c1[i]&1;
        c2[i]=c2[i]&1;
        if(c1[i]!=c2[i]){
            std::cout<<0;
            return;
        }
    }
    std::cout<<1;
}

/*
10
a
aaa
ab
ba
abc
ac
aa
bb
a
b
abc
bca
abac
cbbb
aabb
ccdd
ac
df
aaaa
a
*/

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    int t=1;
    std::cin>>t;
    while(t--){
        ctt();
    }
    std::cout<<"\n";
    return 0;
}
 


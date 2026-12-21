#include<iostream>
#include<vector>
#include<array>
#include<algorithm>
using namespace std;
using ll = long long;
const ll mod = (1ll<<61) - 1;

using i128 = __int128_t;
struct Z{
    ll x;
    Z():x(0){}
    Z(ll x1):x(x1){}
    void read(){cin>>x;}
};
Z operator+(Z a,Z b){return a.x + b.x >= mod ? a.x + b.x - mod : a.x + b.x;}
Z operator-(Z a,Z b){return a.x >= b.x ? a.x - b.x : a.x + mod - b.x;}
Z operator-(Z a){return Z(0) - a;}
Z operator*(Z a,Z b){return (i128)a.x * b.x % mod;}
Z qpow(Z x,ll y){
    Z ans = 1;
    for(;y;y>>=1,x = x * x)if(y&1)ans = ans * x;
    return ans;
}
Z inv(Z x){return qpow(x,mod-2);}

array<Z,6> func(array<Z,6> pt){
    auto [a,b,c,d,e,f] = pt;
    c = c - a,d = d-b,e = e- a,f = f-b;
    auto p = c * f - d * e;
    auto cof = inv(p);
    return {f * cof,-e * cof,-a,-d * cof,c * cof,-b};
}
void no(){cout<<"No\n";}
void yes(){cout<<"Yes\n";}
ll norm(Z x){
    return x.x>=mod/2 ? x.x-mod:x.x;
}
void solve(){
    array<Z,6> p,q;
    for(int i=0;i<6;++i)p[i].read();
    auto [a,b,c,d,e,f] = func(p);
    for(int i=0;i<6;++i)q[i].read();
    for(int i=0;i<6;i+=2){
        auto x=p[i],y=p[i+1];
        x = x + c,y = y + f;
        p[i] = a * x + b * y,p[i+1] = d * x + e * y;
        // if(!chk(q[i]))return no();
        // if(!chk(q[i+1]))return no();
    }
    vector<ll> tmp;
    for(int i=0;i<6;i+=2){
        auto x=q[i],y=q[i+1];
        x = x + c,y = y + f;
        q[i] = a * x + b * y,q[i+1] = d * x + e * y;
        auto x1 = norm(q[i]),x2=norm(q[i+1]);
        if(abs(x1) >= 2e9 + 7)return no();
        if(abs(x2) >= 2e9 + 7)return no();
        auto x3 = norm(p[i]),x4=norm(p[i+1]);
        if((x1-x2-(x3-x4)%3))return no();
        tmp.push_back(x1-x2);
    }
    if(*max_element(tmp.begin(),tmp.end()) - *min_element(tmp.begin(),tmp.end()) != 2)return no();
    return yes();
    // for(int i=0;i<6;i++)cout<<q[i].x<<' ';
    // cout<<"\n";
}

int main(){
    cin.tie(0)->sync_with_stdio(0);
    int t;cin>>t;while(t--)
    solve();
}
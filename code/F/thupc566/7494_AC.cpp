#include<bits/stdc++.h>
#define rep(i,a,b) for(auto i=a;i<b;++i)
using namespace std;
using lint=long long;
constexpr auto valid(lint x){
    while(!(x%3)) x/=3;
    while(!(x&1)) x>>=1;
    return x==1;
}
constexpr auto split(lint x){
    auto px=0,py=0;
    while(!(x%3)) x/=3,++px;
    while(!(x&1)) x>>=1,++py;
    return pair(px,py);
}
int main(){
    ios::sync_with_stdio(false),cin.tie(nullptr);
    int T;cin>>T;
    while(T--) []{
        int n;cin>>n;
        vector<lint> a(n);
        for(auto&x:a) cin>>x;
        auto s=0ll;
        for(auto&x:a) s+=x;
        auto g=0ll;
        for(auto&x:a) g=gcd(g,x);
        rep(i,0,n) if(!valid(a[i]/g)) return cout<<"No"<<'\n',void();
        vector grid(62,vector<int>(62));
        vector<int> ys;
        const auto[sx,sy]=split(s/g);
        ys.emplace_back(sy);
        for(auto&x:a){
            const auto[cx,cy]=split(x/g);
            ++grid[cx][cy];
        }
        vector ops(62,vector<array<int,2>>(62));
        auto opc=0;
        for(auto i=sx;~i;--i){
            if(ys.size()>n) return cout<<"No"<<'\n',void();
            vector<int> nys;
            for(auto&z:ys){
                auto simulate=[&](auto __self,int y){
                    auto ok=true;
                    rep(p,0,y+1) ok&=(!grid[i][p]);
                    if(ok){
                        nys.emplace_back(y);
                        nys.emplace_back(y);
                        nys.emplace_back(y);
                        if(i) ++ops[i-1][y][0],++opc;
                        return;
                    }
                    if(grid[i][y]){
                        --grid[i][y];
                        return;
                    }
                    ++opc;
                    ++ops[i][y-1][1];
                    rep(i,0,2) __self(__self,y-1);
                };
                simulate(simulate,z);
            }
            ys=nys;
            sort(ys.begin(),ys.end());
        }
        if(ys.empty()){
            cout<<"Yes"<<'\n';
            cout<<opc<<'\n';
            vector vac(62,vector<vector<int>>(62));
            for(auto p=-1;auto&x:a){
                ++p;
                const auto[cx,cy]=split(x/g);
                vac[cx][cy].emplace_back(p);
            }
            rep(i,0,sx+1) rep(j,0,sy+1){
                auto p=0;
                sort(vac[i][j].begin(),vac[i][j].end());
                // cerr<<i<<' '<<j<<": "<<vac[i][j].size()<<' '<<ops[i][j][0]<<' '<<ops[i][j][1]<<'\n';
                rep(c,0,ops[i][j][0]){
                    vac[i+1][j].emplace_back(vac[i][j][p]);
                    cout<<3<<' ';
                    rep(z,p,p+3) cout<<vac[i][j][z]+1<<' ';
                    cout<<'\n';
                    p+=3;
                }
                rep(c,0,ops[i][j][1]){
                    vac[i][j+1].emplace_back(vac[i][j][p]);
                    cout<<2<<' ';
                    rep(z,p,p+2) cout<<vac[i][j][z]+1<<' ';
                    cout<<'\n';
                    p+=2;
                }
            }
        }else{
            cout<<"No"<<'\n';
        }
    }();
    return 0;
}

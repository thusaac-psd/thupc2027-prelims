#include<iostream>
#include<vector>
#include<array>
#include<algorithm>
using namespace std;
using ll = long long;

struct pt{
    ll x,y;
};
void no(){cout<<"No\n";}
void yes(){cout<<"Yes\n";}
void solve(){
    array<pt,3> p,q;
    for(auto&[x,y]:p){
        
        cin>>x>>y;
    }
    for(auto&[x,y]:q)cin>>x>>y;
    auto [a,b] = p[0];
    for(auto&[x,y]:p)x-=a,y-=b;
    for(auto&[x,y]:q)x-=a,y-=b;
    auto [c,d] = p[1];
    auto [e,f] = p[2];
    auto cof = c * f - d * e;
    for(auto&[x,y]:q){
        auto x1=x,y1=y;
        x = x1 * f - y1 * e;
        y = y1 * c - x1 * d;
        if(x%cof)return no();
        if(y%cof)return no();
        x/=cof,y/=cof;
    }

    for(int i=0;i<3;++i){
        auto [x,y] = q[i];
        if((x-y-i)%3)return no();
    }
    
    int ok = 0;
    for(int i=0;i<3;++i){
        int tag = 1;
        for(int j=0;j<3;++j){
            if(abs(q[i].x-q[j].x) + abs(q[i].y - q[j].y)>1)tag=0;
            if(abs(q[i].x-q[j].x)>=2)return no();
            if(abs(q[i].y-q[j].y)>=2)return no();
            

        }
        ok|=tag;
    }


    if(!ok)return no();
    yes();
}

int main(){
    cin.tie(0)->sync_with_stdio(0);
    int t;cin>>t;while(t--)
    solve();
}
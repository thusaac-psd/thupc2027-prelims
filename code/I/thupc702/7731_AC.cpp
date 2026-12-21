#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int t;

ll x[3],y[3];
ll tx[3],ty[3];

ll diso2(int a,int b){
    return (x[a]-x[b])*(x[a]-x[b])+(y[a]-y[b])*(y[a]-y[b]);
}

ll dist2(int a,int b){
    return (tx[a]-tx[b])*(tx[a]-tx[b])+(ty[a]-ty[b])*(ty[a]-ty[b]);
}

bool is_online(ll x0,ll y0,ll x1,ll y1,ll x,ll y){
    return (y-y0)*(x1-x0)==(x-x0)*(y1-y0);
}

vector<pair<ll,ll>> vec1,vec2;

pair<ll,ll> dc(ll x0,ll y0,ll x1,ll y1,ll x,ll y){
    return {x0+x1-x,y0+y1-y};
}

pair<ll,ll> xl1,xl2,tg;

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    cin >> t;
    while(t-->0){
        cin >> x[0] >> y[0] >> x[1] >> y[1] >> x[2] >> y[2];
        cin >> tx[0] >> ty[0] >> tx[1] >> ty[1] >> tx[2] >> ty[2];
        bool f=1;
        vec1.clear();
        vec2.clear();
        for(int i=0;i<3;++i){
            int ni=(i+1)%3;
            vec1.push_back({x[ni]-x[i],y[ni]-y[i]});
            vec2.push_back({tx[ni]-tx[i],ty[ni]-ty[i]});
        }
        sort(vec1.begin(),vec1.end());
        sort(vec2.begin(),vec2.end());
        if(vec1!=vec2){
            f=0;
        }
        ll nx0,ny0;
        nx0=x[1]+x[2]-x[0];
        ny0=y[1]+y[2]-y[0];
        xl1={nx0-x[0],ny0-y[0]};
        // if(!is_online(x[0],y[0],nx0,ny0,tx[0],ty[0])){
        //     f=0;
        // }
        pair<ll,ll> n1=dc(x[0],y[0],x[2],y[2],x[1],y[1]);
        pair<ll,ll> tmp=dc(n1.first,n1.second,x[2],y[2],x[0],y[0]);
        nx0=tmp.first;
        ny0=tmp.second;
        xl2={nx0-x[0],ny0-y[0]};
        // if(!is_online(x[0],y[0],nx0,ny0,tx[0],ty[0])){
        //     f=0;
        // }
        tg={tx[0]-x[0],ty[0]-y[0]};
        __int128 tmp1=__int128(xl1.first)*xl2.second-__int128(xl1.second)*xl2.first;
        __int128 dx=__int128(tg.first)*xl2.second-__int128(tg.second)*xl2.first;
        __int128 dy=__int128(xl1.first)*tg.second-__int128(xl1.second)*tg.first;
        if(dx%tmp1!=0){
            f=0;
        }
        if(dy%tmp1!=0){
            f=0;
        }
        if(f) cout << "Yes\n";
        else cout << "No\n";
    }

    return 0;
}
#include <bits/stdc++.h>
#define ll long long
#define PII std::array<ll,2>

using i128=__int128;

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

void ctt(){
    PII a,b,c;
    std::cin>>a[0]>>a[1];
    std::cin>>b[0]>>b[1];
    std::cin>>c[0]>>c[1];
    PII aa,bb,cc;
    std::cin>>aa[0]>>aa[1];
    std::cin>>bb[0]>>bb[1];
    std::cin>>cc[0]>>cc[1];
    using tr=std::array<PII,3>;
    tr end={aa,bb,cc};
    PII d1,d2;
    d1={a[0]-b[0],a[1]-b[1]};
    d2={c[0]-b[0],c[1]-b[1]};
    const ll inf=LLONG_MAX/2;
    auto get=[&](PII d)->ll{
        i128 k1,k2;
        i128 x1,x2,x3;
        i128 y1,y2,y3;
        x1=d1[0];
        x2=d2[0];
        y1=d1[1];
        y2=d2[1];
        x3=d[0];
        y3=d[1];
        i128 M,N;
        M=x3*y1-y3*x1;
        N=x2*y1-y2*x1;
        if(M!=0&&N==0) return inf;
        if(M%N!=0) return inf;
        k2=(M==0?0:M/N);
        M=x3*y2-y3*x2;
        N=x1*y2-y1*x2;
        if(M!=0&&N==0) return inf;
        if(M%N!=0) return inf;
        k1=(M==0?0:M/N);
        if(k1<0) k1*=-1;
        if(k2<0) k2*=-1;
        i128 tmp=k1+k2;
        tmp%=3;
        ll res=tmp;
        return res;
    };
    auto ck=[&](tr x,tr y){
        tr m;
        for(int i=0;i<3;i++){
            for(int j=0;j<2;j++){
                m[i][j]=x[i][j]-y[i][j];
            }
        }
        //for(int i=0;i<3;i++){
            //std::cerr<<"m"<<i<<"=  {"<<m[i][0]<<","<<m[i][1]<<"}\n";
        //}
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(m[i]!=m[j]) return 0;
            }
        }
        ll r=get(m[0]);
        //std::cerr<<"r= {"<<r[0]<<","<<r[1]<<"}\n";
        if(r==inf)  return 0;
        if(r!=0) return 0;
        return 1;
    };
    auto up1=[&](){
        for(int i=0;i<2;i++){
            c[i]=a[i]+b[i]-c[i];
        }
    };
    auto up2=[&](){
        for(int i=0;i<2;i++){
            b[i]=a[i]+c[i]-b[i];
        }
    };
    auto up3=[&](){
        for(int i=0;i<2;i++){
            a[i]=b[i]+c[i]-a[i];
        }
    };
    if(ck({a,b,c},{aa,bb,cc})==1){
        std::cout<<"Yes\n";
        return;
    }
    up1();
    if(ck({a,b,c},{aa,bb,cc})==1){
        std::cout<<"Yes\n";
        return;
    }
    up2();
    if(ck({a,b,c},{aa,bb,cc})==1){
        std::cout<<"Yes\n";
        return;
    }
    up3();
    if(ck({a,b,c},{aa,bb,cc})==1){
        std::cout<<"Yes\n";
        return;
    }
    up1();
    if(ck({a,b,c},{aa,bb,cc})==1){
        std::cout<<"Yes\n";
        return;
    }
    up2();
    if(ck({a,b,c},{aa,bb,cc})==1){
        std::cout<<"Yes\n";
        return;
    }
    std::cout<<"No\n";
}

/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0
*/

/*
1
0 0 2 0 0 2
2 2 4 2 2 4
*/

/*
1
0 0 0 1 1 0
1000000000 1000000000 1000000000 1000000001 1000000001 1000000000
*/

/*
1
1000000000 1000000001 0 1 1 0
-1000000000 -1000000000 1000000000 1000000001 1000000001 1000000000
*/

int main(){
    //std::ios::sync_with_stdio(false);
    //std::cin.tie(0);
    //std::cerr<<LONG_MAX<<"\n";
    int t=1;
    std::cin>>t;
    while(t--){
        ctt();
    }
    return 0;
}
 

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INT_MAX (int)(1e18)

int n;

inline int read(){
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9')x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    return x*f;
}

const int N=2e5+10;

struct node{
    int val,id;
}a[N];

int gcd(int x,int y){
    if(!y) return x;
    return gcd(y,x%y);
}

const int M=91;

vector<int> g[M][M];

int maxn,maxm;
int pow2[M],pow3[M];
//n:pow2 m:pow3

vector<tuple<int,int,int>> ans;

void init(){
    for(int i=0;i<=maxn;i++) for(int j=0;j<=maxm;j++) g[i][j].clear();
    ans.clear();
}

void solve(){
    n=read(),maxn=0,maxm=0;
    for(int i=1;i<=n;i++) a[i].val=read(),a[i].id=i;
    int Gcd=a[1].val;
    for(int i=1;i<=n;i++) Gcd=gcd(Gcd,a[i].val);
    for(int i=1;i<=n;i++) a[i].val/=Gcd;
    bool flag=false;
    for(int i=1;i<=n;i++){
        int p2=0,p3=0;
        while(a[i].val%2==0) p2++,a[i].val>>=1;
        while(a[i].val%3==0) p3++,a[i].val/=3;
        if(a[i].val!=1) flag=true;
        g[p2][p3].push_back(i);
        maxn=max(maxn,p2),maxm=max(maxm,p3);
    }
    if(flag){cout<<"No\n";return init();}
    pow2[0]=pow3[0]=1;
    for(int i=1;i<=maxn;i++) pow2[i]=pow2[i-1]*2;
    for(int i=1;i<=maxm;i++) pow3[i]=pow3[i-1]*3;
    // for(int i=0;i<=maxn;i++)
    //     for(int j=0;j<=maxm;j++)
    //         if(!g[i][j].empty()&&pow2[maxn-i]*pow3[maxm-j]-g[i][j].size()>n) flag=true;
    if(flag){cout<<"No\n";return init();}
    auto merge3=[&](int h,int l){
        int x=g[h][l].back();g[h][l].pop_back();
        int y=g[h][l].back();g[h][l].pop_back();
        int z=g[h][l].back();g[h][l].pop_back();
        ans.push_back(make_tuple(x,y,z));
        g[h][l+1].push_back(min({x,y,z}));
    };
    auto merge2=[&](int h,int l){
        int x=g[h][l].back();g[h][l].pop_back();
        int y=g[h][l].back();g[h][l].pop_back();
        ans.push_back(make_tuple(x,y,-1));
        g[h+1][l].push_back(min(x,y));
    };
    auto calc=[&](int h,int st,int ned,int las){
        for(int i=1;i<=ned/3;i++) merge3(h,st);
        for(int i=st+1;i<las;i++)
            while(!g[h][i].empty()) merge3(h,i);
        while(!g[h][las].empty()) merge2(h,las);
    };
    for(int i=0;i<maxn;i++){
        int ned=0,las=0;
        for(int j=maxm;j>=0;j--){
            ned*=3;
            if(ned){
                if(g[i][j].size()<ned){ned-=g[i][j].size();continue;}
                calc(i,j,ned,las),ned=0;
            }
            while(g[i][j].size()>=2) merge2(i,j);
            if(g[i][j].size()==1) ned=1,las=j;
        }
        if(ned){cout<<"No\n";return init();}
    }
    for(int j=0;j<maxm;j++){
        while(g[maxn][j].size()>=3) merge3(maxn,j);
        if(!g[maxn][j].empty()){cout<<"No\n";return init();}
    }
    int x=maxn,y=maxm;
    while(g[x][y].size()!=1){
        if(g[x][y].size()%2==0){
            while(g[x][y].size()>=2) merge2(x,y);
            x++,maxn++;
        }else if(g[x][y].size()%3==0){
            while(g[x][y].size()>=3) merge3(x,y);
            y++,maxm++;
        }else{cout<<"No\n";return init();}
    }
    cout<<"Yes\n";
    cout<<ans.size()<<"\n";
    for(auto i:ans){
        if(get<2>(i)==-1){
            cout<<2<<" "<<get<0>(i)<<" "<<get<1>(i)<<"\n";
        }else{
            cout<<3<<" "<<get<0>(i)<<" "<<get<1>(i)<<" "<<get<2>(i)<<"\n";
        }
    }
    init();
}

signed main(){
    int T=read();
    while(T--) solve();
    return 0;
}
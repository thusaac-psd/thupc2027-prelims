#include <bits/stdc++.h>
/*
#include<atcoder/all>
using namespace atcoder;
*/
using namespace std;
namespace __LYC__
{
    template<typename T>
    T exgcd(T a, T b, T &x, T &y){
        if (b == 0) return x=1,y=0,a;
        T g = exgcd(b, a % b, x, y);
        T tmpx = x;x = y;y = tmpx - y * (a / b);
        return g;
    }
    template<typename T>
    T finv(T a, T m){
        T x, y;
        if (exgcd(a, m, x, y) != 1) return 0;
        x %= m;
        if (x < 0) x += m;
        return x;
    }
};
#define lowbit(x) ((x)&(1+(~(x))))
using __LYC__::finv, __LYC__::exgcd;
// #define int long long
using ll=long long;
using uint=unsigned int;
using ushort=unsigned short;
using ull=unsigned long long;
using LLL=__int128;
using uLLL=unsigned __int128;
const int N = 1e6, INF = 1e9,P=998244353;
int n,m;
LLL a[3][2];
LLL b[3][2];
ll A[2][2];
void print(vector<int> &A){
    cout<<A.size()<<"\n";for(int i=0;i<A.size();++i) cout<<A[i]<<" \n"[i==A.size()-1];}
#define debug(x) cout<<#x<<": "<<x<<"\n";
LLL abss(LLL x){
    return x<0?-x:x;
}
void solve(int idT){
    for(int i=0;i<3;++i){
        int x,y;
        cin>>x>>y;
        a[i][0]=x;
        a[i][1]=y;
    }
    for(int i=0;i<3;++i){
        int x,y;
        cin>>x>>y;
        b[i][0]=x;
        b[i][1]=y;
    }
    for(int i=2;i>=0;--i){
        b[i][0]-=a[0][0];
        b[i][1]-=a[0][1];
        a[i][0]-=a[0][0];
        a[i][1]-=a[0][1];
    }
    for(int i=0;i<2;++i){
        for(int j=0;j<2;++j){
            A[i][j]=(i==j?a[(i^1)+1][j^1]:-a[(i^1)+1][j^1]);
            // cout<<A[i][j]<<" \n"[j==1];
        }
    }
    LLL D=a[1][0]*a[2][1]-a[1][1]*a[2][0];
    // cout<<D<<"\n";
    for(int i=0;i<3;++i){
        for(int j=0;j<2;++j){
            a[i][j]=0;
            for(int k=0;k<2;++k){
                a[i][j]+=b[i][k]*A[k][j];
            }
        }
    }
    for(int i=0;i<3;++i){
        for(int j=0;j<2;++j){
            if(a[i][j]%D!=0){
                cout<<"No\n";
                return;
            }
            a[i][j]/=D;
        }
    }
    if(abss(a[1][0]-a[0][0])+abss(a[1][1]-a[0][1])!=1||abss(a[2][0]-a[0][0])+abss(a[2][1]-a[0][1])!=1){
        cout<<"No\n";
        return;
    }
    if((a[1][0]-a[0][0])*(a[2][1]-a[0][1])==(a[1][1]-a[0][1])*(a[2][0]-a[0][0])){
        cout<<"No\n";
        return;
    }
    LLL x=a[0][0]-a[0][1];
    LLL y=a[1][0]-a[1][1];
    LLL z=a[2][0]-a[2][1];
    // cout<<x%3<<" "<<(y%3+3)%3<<" "<<((z%3+3)%3)<<"\n";
    if(x%3!=0||(y%3+3)%3!=1||(z%3+3)%3!=2){
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0);
    int Tcases = 1;
    cin >> Tcases;
    for(int i=1;i<=Tcases;i++) solve(i);
    return 0;
}
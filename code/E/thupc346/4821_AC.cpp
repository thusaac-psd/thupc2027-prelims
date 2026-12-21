#include <cstdint>
#include <cassert>
#include <cstring>

#include <iostream>
#include <string>

#define RNG(V_, A_, B_, ...) for (int V_ = (A_), V_##_END = (B_) __VA_OPT__(, ) __VA_ARGS__; V_ <= V_##_END; V_++)
#define IRNG(V_, A_, B_, ...) for (int V_ = (A_), V_##_END = (B_) __VA_OPT__(, ) __VA_ARGS__; V_ >= V_##_END; V_--)

using namespace std;
using i64 = int64_t;

constexpr int MAXN=2e6+10;

int A[MAXN];

void case_main(){
    int n; cin>>n;
    int m=(n+1)/2;
    cout<<m<<"\n";
    RNG(i,1,m) cout<<i<<" "<<(i+(n-1)/2)<<"\n";
    cout.flush();
    string S; cin>>S;
    RNG(i,1,m){
        if(S[i-1]=='1') A[i]++,A[i+(n-1)/2+1]--;
        else A[1]++,A[i]--,A[i+(n-1)/2+1]++;
    }
    RNG(i,1,n){
        A[i]+=A[i-1];
        if(A[i]==m){ cout<<i<<"\n"; return; }
    }
}

int main(){
#ifdef _LOCAL_
//  freopen("in","r",stdin);
//  freopen("out","r",stdout);
#endif
    ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
    int cas;
//  cin>>cas;
    cas=1;
    RNG(_,1,cas) case_main();
}

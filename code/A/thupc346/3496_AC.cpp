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

unsigned cnt[26];

void case_main(){
    memset(cnt,0,sizeof(cnt));
    string S; cin>>S;
    for(int c:S) cnt[c-'a']++;
    cin>>S;
    for(int c:S) cnt[c-'a']--;
    RNG(i,0,25){
        if(cnt[i]%2){ cout<<"0"; return; }
    }
    cout<<"1";
}

int main(){
#ifdef _LOCAL_
    freopen("in","r",stdin);
//  freopen("out","r",stdout);
#endif
    ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
    int cas; cin>>cas;
    RNG(_,1,cas) case_main();
}

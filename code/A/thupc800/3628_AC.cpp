#include<bits/stdc++.h>
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;
using uint=unsigned int;
using ll=long long;
using ull=unsigned long long;
using i128=__int128;
void File(string s){freopen((s+".in").c_str(),"r",stdin),freopen((s+".out").c_str(),"w",stdout);}
template<typename T> inline void cmax(T &a, const T b){if(a<b)a=b;}
template<typename T> inline void cmin(T &a, const T b){if(a>b)a=b;}
inline void iofast(){cin.tie(0),cout.tie(0),ios::sync_with_stdio(0);}
const int inf=0x3f3f3f3f,P=998244353;

signed main(){
    int t;cin>>t;
    while(t--){
        string a,b;
        cin>>a>>b;
        int cnt1[256]={},cnt2[256]={};
        for(auto c:a)cnt1[c]^=1;
        for(auto c:b)cnt2[c]^=1;
        bool f=0;
        for(int i=0;i<256;i++)if(cnt1[i]!=cnt2[i]){
            cout<<"0";
            f=1;
            break;
        }
        if(!f)cout<<"1";
    }
    return 0;
}
#include <bits/stdc++.h>
using namespace std;
//#define endl '\n'
#define int long long
#define ull unsigned long long
//#define double long double
#define PII pair<int, int>
#define pb push_back
#define lowbit(x) ((x) & (-(x)))
#define i128 __int128
#define popcount(x) __builtin_popcountll(x)
#define debug(x) std::cerr<<#x<<"="<<(x)<<"\n"
#define hzx ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
constexpr int INF=0x3f3f3f3f3f3f3f3f;
constexpr int inf=0x3f3f3f3f;
constexpr int mod=998244353;
const double PI=acos(-1.0);
void solve() {
    int n;
    cin >> n;
    int m=(n+1)/2;
    cout << m << endl;
    cout << 1 << ' ' << m << endl;
    //cout << n/2+1 << ' ' << n << endl;
    int t=m-1;
    int l=2,r=n-1;
    while(t--){
        cout << l << ' ' << r << endl;
        l++,r--;
    }
    string s;
    cin >> s;
    bool inL=1;
    if(s[0]=='0') inL=0;
    int cnt=0;
    for(int i=1;i<m;i++){
        if(s[i]=='1'){
            cnt++;
        }
    }
    int ans=0;
    if(inL){
        ans=cnt+1;
    }
    else{
        ans=cnt+1;
        int z=0;
        if(n&1){
            z=(n/2)+1;
            z*=2;
        }
        else{
            z=n+1;
        }
        ans=z-ans;
    }
    cout << ans << endl;
}
signed main() {
	hzx;
    int _=1;
    //cin>>_;
    while(_--) {
        solve();
    }
    return 0;
}
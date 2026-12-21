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
    int x1,y1,x2,y2,x3,y3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    int x4,y4,x5,y5,x6,y6;
    cin >> x4 >> y4 >> x5 >> y5 >> x6 >> y6;
    vector<int>a,b;
    a.pb((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
    a.pb((x3-x2)*(x3-x2)+(y3-y2)*(y3-y2));
    a.pb((x1-x3)*(x1-x3)+(y1-y3)*(y1-y3));
    sort(a.begin(),a.end());
    b.pb((x4-x5)*(x4-x5)+(y4-y5)*(y4-y5));
    b.pb((x6-x5)*(x6-x5)+(y6-y5)*(y6-y5));
    b.pb((x4-x6)*(x4-x6)+(y4-y6)*(y4-y6));
    sort(b.begin(),b.end());
    for(int i=0;i<3;i++){
        if(a[i]!=b[i]){
            cout << "No" << endl;
            return;
        }
    }
    int zi,mu;
    zi=(y6-y3)*(x1+x3-2*x2)-(x6-x3)*(y1+y3-2*y2);
    mu=(y3-y2)*(x1+x3-2*x2)-(x3-x2)*(y1+y3-2*y2);
    if(mu==0){
        cout << "Yes" << endl;
        return;
    }
    mu*=3;
    if(zi%mu!=0){
        cout << "No" << endl;
        return;
    }
    int m=zi/mu;
    if((x1+x3-2*x2)!=0){
    if(((x6-x3)-3*m*(x3-x2))%(x1+x3-2*x2)!=0){
        cout << "No" << endl;
        return;
    }
    }

    zi=(y5-y2)*(x1+x3-2*x2)-(x5-x2)*(y1+y3-2*y2);
    mu=(y3-y2)*(x1+x3-2*x2)-(x3-x2)*(y1+y3-2*y2);
    mu*=3;
    if(zi%mu!=0){
        cout << "No" << endl;
        return;
    }
    m=zi/mu;
    if((x1+x3-2*x2)!=0){
    if(((x5-x2)-3*m*(x3-x2))%(x1+x3-2*x2)!=0){
        cout << "No" << endl;
        return;
    }
}

    zi=(y4-y1)*(x1+x3-2*x2)-(x4-x1)*(y1+y3-2*y2);
    mu=(y3-y2)*(x1+x3-2*x2)-(x3-x2)*(y1+y3-2*y2);
    mu*=3;
    if(zi%mu!=0){
        cout << "No" << endl;
        return;
    }
    m=zi/mu;
    if((x1+x3-2*x2)!=0){
    if(((x4-x1)-3*m*(x3-x2))%(x1+x3-2*x2)!=0){
        cout << "No" << endl;
        return;
    }
}
    cout << "Yes" << endl;
}
signed main() {
	hzx;
    int _=1;
    cin>>_;
    while(_--) {
        solve();
    }
    return 0;
}
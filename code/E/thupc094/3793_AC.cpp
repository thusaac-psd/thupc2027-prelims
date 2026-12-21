#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
#define REP(i,a,b) for(int i=(a);i<=(b);i++)
#define DEP(i,a,b) for(int i=(a);i>=(b);i--)
#define MAX(a,b) (a)=max((a),(b))
#define MIN(a,b) (a)=min((a),(b))
#define ADD(a,b) (a)=((a)+(b))%mod
#define MUL(a,b) (a)=(((a)%mod)*((b)%mod))%mod
#define SZ(a)    ((int)a.size())
#define ALL(a)   (a).begin(),(a).end()
using namespace std;
typedef long long ll;
typedef pair<ll,int> pii;

namespace Yyydrasil {

    vector<pii> q;
    int n, d;
    char ch;
    
    void main() {
        cin >> n;
        int d = (n + 1) / 2;
        cout << d << '\n';
        REP(i, 1, d) {
            cout << i << ' ' << i + d - 1 << '\n';
        }
        cout << flush;
        int l = 1, r = n;
        REP(i, 1, d) {
            int sl = i, sr = i + d - 1;
            cin >> ch;
            if (ch == '1') {
                MAX(l, sl), MIN(r, sr);
            } else {
                if (l < sl) MIN(r, sl - 1);
                else        MAX(l, sr + 1);
            }
        }
        cout << l << '\n';
        cout << flush << '\n';
    }
}

signed main() {
    // freopen(".in", "r", stdin) ? void() : void();
    // freopen(".out", "w", stdout) ? void() : void();
    cin.tie(0) -> sync_with_stdio(false);
    int _T = 1;
    // cin >> _T;
    while (_T--) Yyydrasil::main();
    return 0;
}

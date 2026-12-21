#include <bits/extc++.h>
#define sfr return cerr << "safe\n", 0;
#define sfv return cerr << "safe\n", void();
using namespace std;
using namespace __gnu_pbds;
using ll = long long;
using i128 = __int128;
using pr = pair<int, int>;
using prt = tuple<int, int>;
using tpt = tuple<int, int, int>;
using rbT = tree<pr, null_type, less<pr>, rb_tree_tag, tree_order_statistics_node_update>;

int T;

auto main() -> signed {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    cin >> T; string a, b;
    while (T--) {
        cin >> a >> b;
        int m = b.size(), n = a.size();
        // if (abs((int) a.size() - (int) b.size()) % 2) cout << "0";
        bool A[26] = {}, B[26] = {};
        for (int i = 0; i < n; ++i) {
            A[a[i] - 'a'] ^= 1;
        }
        for (int i = 0; i < m; ++i) {
            B[b[i] - 'a'] ^= 1;
        }
        int i = 0;
        for ( ; i < 26; ++i) {
            if (A[i] != B[i]) {
                cout << "0";
                break;
            }
        }
        if (i >= 26) cout << "1";
    }
    cout << "\n";
}

/*
aa -> baba
abac -> bc -> cbcbcb -> cbbb
*/
#include<bits/stdc++.h>

#define int long long

#define vc vector
#define pb emplace_back
#define pii pair<int, int>
#define mkp make_pair
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define lep(i, a, b) for(int i = (a); i >= (b); --i)

using namespace std;

mt19937 gen(chrono::system_clock::now().time_since_epoch().count());

inline int read() {
        int x = 0, w = 0;
        char ch = getchar();
        while(!isdigit(ch)) w |= (ch == '-'), ch = getchar();
        while(isdigit(ch)) x = x * 10 + (ch ^ 48), ch = getchar();
        return w ? -x : x;
}

const int N = 2e5 + 5, M = 65;

int n, a[N];
int b[M][M], up[M][M], le[M][M];
vc <int> id[M][M];

inline void testcase () {
        int sum = 0;
        memset (b, 0, sizeof (b));
        memset (up, 0, sizeof (up));
        memset (le, 0, sizeof (le));
        rep (i, 0, M - 1) rep (j, 0, M - 1) id[i][j].clear ();

        cin >> n;
        for (int i = 1; i <= n; i ++) cin >> a[i], sum += a[i];
        for (int i = 1; i <= n; i ++)
                if (sum % a[i] != 0) return cout << "No\n", void ();
                else {
                        int mul = sum / a[i], x = 0, y = 0;
                        while (mul % 2 == 0) mul /= 2, ++ x;
                        while (mul % 3 == 0) mul /= 3, ++ y;
                        if (mul > 1) return cout << "No\n", void ();  
                        -- b[x][y]; id[x][y].pb (i);
                }
        ++ b[0][0];
        rep (i, 0, M - 2) {
                lep (j, M - 2, 0) 
                        le[i][j] = max (0ll, (le[i][j + 1] + 2) / 3 - b[i][j]);
                if (le[i][0]) return cout << "No\n", void ();
                rep (j, 0, M - 2) {
                        int c = (le[i][j + 1] + 2) / 3;
                        b[i][j] -= c;
                        le[i][j + 1] = 3 * c;
                        b[i][j + 1] += le[i][j + 1];
                        assert (b[i][j] >= 0);
                        up[i + 1][j] = 2 * b[i][j];
                        b[i + 1][j] += up[i + 1][j];
                }
        }

        cout << "Yes\n";
        vc <vc <int> > ar;
        lep (i, M - 2, 0) lep (j, M - 2, 0) if (! id[i][j].empty ()) {
                if (i == 0 && j == 0) continue;
                // cerr << i << " " << j << "  " << id[i][j].size () << endl;
                assert (id[i][j].size () == (le[i][j] + up[i][j]));
                sort (id[i][j].begin (), id[i][j].end ());
                int k = 0;
                for (; k < le[i][j]; k += 3) {
                        vc <int> op;
                        op.pb (id[i][j][k]); op.pb (id[i][j][k + 1]); op.pb (id[i][j][k + 2]);
                        id[i][j - 1].pb (id[i][j][k]);
                        ar.pb (op);
                }
                for (; k < (int) id[i][j].size (); k += 2) {
                        vc <int> op;
                        op.pb (id[i][j][k]); op.pb (id[i][j][k + 1]);
                        id[i - 1][j].pb (id[i][j][k]);
                        ar.pb (op);
                }
        }
        cout << (int) ar.size () << '\n';
        for (auto op : ar) {
                cout << (int) op.size () << " ";
                for (auto u : op) cout << u << " ";
                cout << '\n';
        }
}

signed main() {
        ios :: sync_with_stdio (0);
        cin.tie (0);
        int t; cin >> t; while (t --) testcase ();
        return 0;
}
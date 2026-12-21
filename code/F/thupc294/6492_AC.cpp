#include<bits/stdc++.h>
#include<cassert>
using namespace std;
using i64 = long long;
const int N = 2e5 + 7, M = 67;

int T, n;
i64 a[N];

void solve () {
    i64 g = 0, sum = 0;
    cin >> n;
    for (int i = 1; i <= n; i ++)
        cin >> a[i],
        sum += a[i];
    int P = 0, Q = 0;
    while (sum > 0) {
        if (sum % 2 == 0)
            sum /= 2, P ++;
        else if (sum % 3 == 0)
            sum /= 3, Q ++;
        else break;
    }

    vector<vector<vector<int>>> vec (P + 1, vector<vector<int>> (Q + 1));
    vector<vector<int>> ans;
    g = sum;
    for (int i = 1, p, q; i <= n; i ++) {
        p = 0, q = 0;
        while (a[i] > 0) {
            if (a[i] % 2 == 0)
                a[i] /= 2, p ++;
            else if (a[i] % 3 == 0)
                a[i] /= 3, q ++;
            else break;
        }

        if (a[i] != g)
            return cout << "NO\n", void ();
        if (p > P or q > Q)
            return cout << "NO\n", void ();
        vec[p][q].push_back (i);
    }

    auto cons =[&] (int x, int y, int op) {
        vector<int> trans;
        for (int i = 0; i <= op + 1; i ++) {
            trans.push_back (vec[x][y].back ());
            vec[x][y].pop_back ();
        }

        int mn = n + 1;
        sort (trans.begin (), trans.end ());
        for (auto x : trans)
            mn = min (mn, x);
        // cerr << mn << "???\n";
        (op ? y = y + 1 : x = x + 1);
        ans.push_back (trans);
        vec[x][y].push_back (mn);
    };

    // 3 1 0  
    // 3 1 0

    for (int i = 0; i < P; i ++) {
        vector<int> trans (Q + 1, 0);
        for (int j = Q; ~j; j --) {
            int c = (int) vec[i][j].size ();
            int rem = max (0, 3 * trans[j] - c);
            rem += (c + rem - 3 * trans[j]) & 1;
            // cerr << i << " " << j << " " << trans[j] << " " << rem << endl;
            if (rem > n) {
                return cout << "NO\n", void ();
            }
            
            if (! j) {
                if (rem)
                    return cout << "NO\n", void ();
            } else {
                trans[j - 1] = rem;
            }
        }

        for (int j = 0; j <= Q; j ++) {
            for (int t = 1; t <= trans[j]; t ++)
                cons (i, j, 1);
            
            assert ((int) vec[i][j].size () % 2 == 0);
            while (! vec[i][j].empty ())
                cons (i, j, 0);
        }
    }

    for (int j = 0; j < Q; j ++) {
        if (vec[P][j].size () % 3)
            return cout << "No\n", void ();
        
        while (! vec[P][j].empty ())
            cons (P, j, 1);    
    }

    assert ((int) vec[P][Q].size () == 1);
    cout << "Yes\n";
    cout << (int) ans.size () << "\n";
    for (auto t : ans) {
        cout << (int) t.size ();
        for (auto x : t)
            cout << " " << x;
        cout << "\n";
    }
}

int main () {
    cin >> T;
    while (T --)
        solve ();
}
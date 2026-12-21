#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
typedef long long ll;
const int N = 2e5 + 5;
ll a[N];
int n;
pair<int, int> b[N];
stack<int> hv[65][40];
struct node {
    int op;
    int x, y, z;
};
vector<node> ans;
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int T = 1; cin >> T;
    while (T--) {
        ans.clear();
        cin >> n;
        For(i, 1, n) cin >> a[i];
        ll sum = 0; For(i, 1, n) sum += a[i];
        ll G = a[1];
        For(i, 1, n) G = __gcd(G, a[i]);
        sum /= G; For(i, 1, n) a[i] /= G;
        bool f = 0;
        For(i, 1, n) {
            b[i] = mp(0, 0);
            while (a[i] % 2 == 0) {
                a[i] /= 2;
                b[i].x++;
            }
            while (a[i] % 3 == 0) {
                a[i] /= 3;
                b[i].y++;
            }
            if (a[i] > 1) {
                f = 1;
                break;
            }
        }
        if (f) cout << "No\n";
        else {
            pair<int, int> tar = mp(0, 0);
            while (sum % 2 == 0) sum /= 2, tar.x++;
            while (sum % 3 == 0) sum /= 3, tar.y++;
            For(i, 1, n) if (tar.x < b[i].x || tar.y < b[i].y) f = 1;
            if (f) cout << "No\n";
            else {
                For(i, 0, 64) For(j, 0, 39) while (hv[i][j].size()) hv[i][j].pop();
                For(i, 1, n) hv[b[i].x][b[i].y].push(i);
                For(i, 0, tar.x) {
                    For(j, 0, tar.y - 1) {
                        while (hv[i][j].size() >= 3) {
                            int x = hv[i][j].top(); hv[i][j].pop();
                            int y = hv[i][j].top(); hv[i][j].pop();
                            int z = hv[i][j].top(); hv[i][j].pop();
                            ans.push_back({3, x, y, z});
                            hv[i][j + 1].push(y), hv[i][j + 1].push(z), hv[i][j + 1].push(x);
                        }
                    }
                    For(j, 0, tar.y) {
                        if (hv[i][j].size() == 1) {
                            f = 1;
                            break;
                        }
                        if (hv[i][j].size() == 2) {
                            int y = hv[i][j].top(); hv[i][j].pop();
                            int z = hv[i][j].top(); hv[i][j].pop();
                            ans.push_back({2, y, z, 0});
                            hv[i + 1][j].push(y), hv[i + 1][j].push(z);
                        }
                    }
                    if (f) break;
                }
                if (f) cout << "No\n";
                else {
                    cout << "Yes\n";
                    cout << ans.size() << '\n';
                    for (auto i : ans){
                        if (i.op == 2) cout << 2 << ' ' << i.x << ' ' << i.y << '\n';
                        else cout << 3 << ' ' << i.x << ' ' << i.y << ' ' << i.z << '\n';
                    }
                }
            }
        }
    }
    return 0;
}
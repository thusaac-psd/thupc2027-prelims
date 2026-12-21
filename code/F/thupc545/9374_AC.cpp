#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, ll> pll;
typedef pair<int, int> pii;
typedef pair<double, double> pdd;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<double> vd;
typedef vector<string> vs;
typedef vector<vi> vvi;
typedef vector<vvi> vvvi;
typedef vector<vvvi> vvvvi;
typedef vector<vll> vvll;
typedef vector<vvll> vvvll;
typedef vector<pii> vpii;
typedef vector<vpii> vvpii;
typedef vector<pll> vpll;
typedef vector<vpll> vvpll;
typedef vector<pdd> vpdd;
typedef vector<vd> vvd;
#define yn(ans) printf("%s\n", (ans)?"Yes":"No")
#define YN(ans) printf("%s\n", (ans)?"YES":"NO")
template<class T> bool chmax(T &a, T b) {
	if (a >= b) return false;
	a = b; return true;
}
template<class T> bool chmin(T &a, T b) {
	if (a <= b) return false;
	a = b; return true;
}
#define FOR(i, s, e, t) for ((i) = (s); (i) < (e); (i) += (t)) 
#define REP(i, e) for (int i = 0; i < (e); ++i) 
#define REP1(i, s, e) for (int i = (s); i < (e); ++i)
#define RREP(i, e) for (int i = (e); i >= 0; --i)
#define RREP1(i, e, s) for (int i = (e); i >= (s); --i)
#define all(v) v.begin(), v.end()
#define pb push_back
#define qb pop_back
#define pf push_front
#define qf pop_front
#define maxe max_element
#define mine min_element
ll inf = 1e18;
#define DEBUG printf("%d\n", __LINE__); fflush(stdout);
template<class T> void print(vector<T> &v, bool withSize = false) {
	if (withSize) cout << v.size() << endl;
	REP(i, v.size()) cout << v[i] << " "; 
	cout << endl;
}
mt19937_64 rng((unsigned int) chrono::steady_clock::now().time_since_epoch().count());

int __FAST_IO__ = []() {
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	std::cout.tie(0);
	return 0;
}();


#define TESTS int t; cin >> t; while (t--)
#define TEST 
int main () {  
    TESTS {
        int N;
        cin >> N;
        vll v(N);
        REP(i, N) cin >> v[i];
        ll g = 0;
        REP(i, N) g = __gcd(v[i], g);
        REP(i, N) v[i] /= g;
        
        __int128_t sum = 0;
        REP(i, N) sum += v[i];
        int n2 = 0, n3 = 0;
        while (sum % 2 == 0) sum /= 2, n2++;
        while (sum % 3 == 0) sum /= 3, n3++;
        
        if (sum != 1) {
            yn(false);
            continue;
        }
        
        map<__int128_t, int> d;
        REP(i, N) d[v[i]]++;
        
        vvi M(n2 + 1, vi(n3 + 1, 0));
        map<__int128_t, pii> D;
        
        __int128_t b = 1;
        REP(i, n2 + 1) {
            __int128_t c = b;
            REP(j, n3 + 1) {
                M[i][j] = d[c];
                D[c] = {i, j};
                c *= 3;
            }
            b *= 2;
        }    
        
        bool flag = 1;
        vvvi md(n2 + 1, vvi(n3 + 1));
        
        REP(i, N) {
            if (!D.count(v[i])) {
                flag = 0;
                break;
            }
            auto [x, y] = D[v[i]];
            md[x][y].pb(i + 1);
        }

        if (!flag) {
            yn(false);
            continue;
        }
        
        vvi moves;
        
        auto right = [&](int i, int j) {
            //assert(md[i][j].size() >= 3);
            M[i][j] -= 3;
            M[i][j + 1] ++;
            int a1 = md[i][j].back();
            md[i][j].qb();
            int a2 = md[i][j].back();
            md[i][j].qb();
            int a3 = md[i][j].back();
            md[i][j].qb();
            int a = min({a1, a2, a3});
            md[i][j + 1].pb(a);
            moves.pb({3, a1, a2, a3});
        };
        
        auto down = [&](int i, int j) {
            //assert(md[i][j].size() >= 2);
            M[i][j] -= 2;
            M[i + 1][j] ++;
            int a1 = md[i][j].back();
            md[i][j].qb();
            int a2 = md[i][j].back();
            md[i][j].qb();
            int a = min({a1, a2});
            md[i + 1][j].pb(a);
            moves.pb({2, a1, a2});
        };
        
        REP(i, n2) {
            int need = 0;
            vi need_list(n3 + 1);
            RREP(j, n3) {
                need_list[j] = need;
                if (M[i][j] >= need) {
                    if ((M[i][j] - need) & 1) {
                        need = 3;
                    } else {
                        need = 0;
                    }
                } else {
                    need -= M[i][j];
                    need *= 3;
                }
                if (need > N) {
                    flag = 0;
                    break;
                }
            }
            if (need) {
                flag = 0;
                break;
            }
            REP(j, n3 + 1) {
                int x = need_list[j];
                REP(k, x / 3) right(i, j);
                int mij_ = M[i][j];
                REP(k, mij_ / 2) down(i, j);
            }
        }
        
        if (!flag) {
            yn(false);
            continue;
        }

        REP(j, n3) {
            if (M[n2][j] % 3) {
                flag = 0;
                break;
            }
            int mij_ = M[n2][j];
            REP(i, mij_ / 3) right(n2, j);
        }
        
        if (!flag) {
            yn(false);
        } else {
            yn(true);
            printf("%d\n", moves.size());
            REP(i, moves.size()) {
                REP(j, moves[i].size()) printf("%d ", moves[i][j]);
                printf("\n");
            }
        }
    }
    return 0;
}


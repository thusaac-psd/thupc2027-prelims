#pragma GCC optimize(2)
#pragma GCC optimize("Ofast")
#pragma GCC optimize("inline","fast-math","unroll-loops","no-stack-protector")
#pragma GCC diagnostic error "-fwhole-program"
#pragma GCC diagnostic error "-fcse-skip-blocks"
#pragma GCC diagnostic error "-funsafe-loop-optimizations"
// MagicDark
#include <bits/stdc++.h>
#define search sdfsd
#define debug cerr << "\33[32m[" << __LINE__ << "]\33[m "
#define SZ(x) ((int) x.size() - 1)
#define all(x) x.begin(), x.end()
#define ms(x, y) memset(x, y, sizeof x)
#define F(i, x, y) for (int i = (x); i <= (y); i++)
#define DF(i, x, y) for (int i = (x); i >= (y); i--)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
template <typename T> T& chkmax(T &x, T y) {return x = max(x, y);}
template <typename T> T& chkmin(T &x, T y) {return x = min(x, y);}
template <typename T> T& read(T &x) {
    x = 0; int f = 1; char c = getchar();
    for (; !isdigit(c); c = getchar()) if (c == '-') f = -f;
    for (; isdigit(c); c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
    return x *= f;
}
bool be;
mt19937 mrand(234234);
inline int rnd(int l, int r) {return mrand() % (r - l + 1) + l;}
vector <int> ans;
vector <vector <int>> ww;
int n;
string st, ss;
void work(int x) {
    char c = st[x];
    vector <int> t;
    t.push_back(x);
    st[x] ^= 1;
    DF(i, x - 1, 1) {
        if (st[i] == c) {
            t.push_back(i);
            st[i] ^= 1;
            break;
        }
    }
    F(i, x + 1, n)
        if (st[i] == c) {
            t.push_back(i);
            st[i] ^= 1;
            break;
        }
    ans.push_back(x);
    ww.push_back(t);
}
void ret() {
    ans.pop_back();
    auto t = ww.back(); ww.pop_back();
    for (int i: t) st[i] ^= 1;
}
const int O = 27, M = (1 << O) + 5;
bool vis[M];
char h1[M];
int h2[M];
bool search(int l, int r, bool t1, bool t2) {
    F(i, 0, (1 << (r - l + 1)) - 1) vis[i] = false;
    int m = r - l + 1;
    int x = 0, y = 0;
    queue <int> qq;
    // string sl = "";
    // set <string> s1;
    // s1.insert(sl);
    F(i, l, r) {
        if (st[i] == '1') x |= (1 << (i - l));
        if (ss[i] == '1') y |= (1 << (i - l));
    }
    vis[x] = true;
    qq.push(x);
    // debug << l << " " << r << " " << t1 << " " << t2 << " " << x << " " << y << endl;
    while (qq.size()) {
        int st = qq.front(); qq.pop();
        // debug << st << endl;
        F(i, 0, r - l) {
            int sw = st;
            sw ^= (1 << i);
            bool f1 = false, f2 = false;
            DF(j, i - 1, 0)
                if (((st >> j) & 1) == ((st >> i) & 1)) {
                    sw ^= (1 << j);
                    f1 = true;
                    break;
                }
            F(j, i + 1, r - l)
                if (((st >> j) & 1) == ((st >> i) & 1)) {
                    sw ^= (1 << j);
                    f2 = true;
                    break;
                }
            // debug << sw << endl;
            if (!vis[sw] && (f1 || !t1) && (f2 || !t2)) {
                vis[sw] = true;
                h1[sw] = i;
                h2[sw] = st;
                // mp[sw] = st;
                // s2.insert(sw);
                qq.push(sw);
            }
        }
    }
    vector <int> gg;
    if (!vis[y]) return false;
    // assert(vis[y]);
    // debug << vis[y] << endl;
    while (y != x) {
        // debug << y << endl;
        gg.push_back(h1[y]);
        y = h2[y];
    }
    reverse(all(gg));
    for (int j: gg) work(j + l);//, debug << j + l << " " << j << endl;
    return true;
}
void zhk() {
    ans.clear();
    ww.clear();
    cin >> n >> ss;
    // string sb = ss;
    // debug << ss << endl;
    ss = "+" + ss + "+";
    st = "+";
    F(i, 1, n) st += '0';
    st += '+';
    // string ork = st;
    string sk = st;
    bool flag = false;
    if (ss[1] == ss[2] && ss[n - 1] != ss[n]) {
        reverse(all(ss));
        flag = true;
    }
    // debug << ss << endl;
    if (ss[n - 1] == ss[n]) {
        int lim = 5;
        while (true) {
            // debug << ss[n] << " " << ss[n] << endl;
            F(i, 1, n - 2) {
                if (n - i + 1 <= lim) {
                    search(i, n, i != 1, 0);
                    break;
                }
                if (st[i] != ss[i]) {
                    int pos = -1;
                    F(j, i + 1, min(n, i + 10))
                        if (st[j] == st[i]) {
                            pos = j;
                            break;
                        }
                    if (pos == -1) {
                        // debug << st << endl;
                        work(i + 2);
                        // debug << st << endl;
                        if (st[n - 1] != st[n]) ret(), work(n), work(i + 2);
                        pos = i + 1;
                    }
                    // debug << pos << endl;
                    work(pos);
                    if (st[n - 1] != st[n]) ret(), work(n), work(pos);
                    // debug << st << endl;
                }
            }
            if (st[n - 1] != ss[n - 1]) work(n);
            // debug << st << endl;
            // assert(ans.size() < n);
            if (ans.size() < n) break;
            lim++;
            ans.clear();
            st = sk;
        }
    } else {
        int pos = -1;
        F(i, 2, n - 1)
            if (ss[i - 1] == ss[i] && ss[i] == ss[i + 1]) {
                pos = i;
                break;
            }
        if (pos == -1) {
            // assert(!search(1, n, 1, 1));
            cout << "-1\n";
            return;
        }
        // if (n <= L) search(1, n, 0, 0);
        // else {
            int cnt = 0;
            int lim = 5;
            while (true) {
                if (n <= lim) {
                    search(1, n, 0, 0);
                    break;
                }
                // debug << ss << endl;
                // debug << pos << endl;
                // if (cnt >= 100) {
                //     debug << ss << endl;
                // }
                // assert(++cnt <= 100);
                int s1 = count(all(ss), '1');
                if (s1 % 3 == 0) {
                    // work(2);
                    // work(n - 1);
                } else if (s1 % 3 == 1) {
                    work(1);
                    work(n);
                    if (ss[1] == '0') {
                        work(2);
                        // debug << st << endl;
                    } else if (ss[n] == '0') work(n - 1);
                    // if (ss[n - 1] == '0') work(n - 1);
                } else {
                    if (rnd(0, 1)) {
                        work(1);
                        // if (ss[1] == '0') work(2);
                    } else {
                        work(n);
                        // if (ss[n - 1] == '0') work(n - 1);
                    }
                    // work(n);
                }
                int l = 1, r = n;
                while (l < pos - 1 || pos + 1 < r) {
                    // debug << st << endl;
                    // debug << st << " " << l << " " << r << endl;
                    assert(lim <= O);
                    if (r - l + 1 <= lim) {
                        // debug << ss << endl;
                        // debug << st << " " << l << " " << r << endl;
                        // debug << ans.size() << endl;
                        search(l, r, 1, 1);
                        break;
                    }
                    if (l < pos - 1) {
                        if (st[l] == ss[l]) {
                            l++;
                            continue;
                        }
                    }
                    if (r > pos + 1) {
                        if (st[r] == ss[r]) {
                            r--;
                            continue;
                        }
                    }
                    if (l < pos - 1 && (pos + 1 == r || rnd(0, 1))) {
                        // debug << "!\n";
                        int pos = -1;
                        F(j, l + 1, min(r, l + 20))
                            if (st[j] == st[l]) {
                                pos = j;
                                break;
                            }
                        if (pos == -1) work(l + 2), pos = l + 1;
                        else {
                            int pp = -1;
                            F(j, pos + 1, min(r, pos + 20))
                                if (st[j] == st[l]) {
                                    pp = j;
                                    break;
                                }
                            if (pp == -1) {
                                // work(l + 3);
                                int tt = 0;
                                F(j, l + 1, r)
                                    if (st[j] != st[l]) {
                                        if (tt) {
                                            work(j);
                                            break;
                                        }
                                        tt = 1;
                                    }
                                F(j, l + 1, r)
                                    if (st[j] == st[l]) {
                                        pos = j;
                                        break;
                                    }
                            }
                        }
                        work(pos);
                    } else {
                        // debug << ss << endl;
                        // debug << "! " << r << " " << st[r] << " " << ss[r] << endl;;
                        int pos = -1;
                        DF(j, r - 1, max(l, r - 20))
                            if (st[j] == st[r]) {
                                pos = j;
                                break;
                            }
                        // debug << pos << endl;
                        if (pos == -1) work(r - 2), pos = r - 1;
                        else {
                            int pp = -1;
                            DF(j, pos - 1, max(l, pos - 20))
                                if (st[j] == st[r]) {
                                    pp = j;
                                    break;
                                }
                            if (pp == -1) {
                                // debug << st << endl;
                                int tt = 0;
                                DF(j, r - 1, l)
                                    if (st[j] != st[r]) {
                                        if (tt) {
                                            work(j);
                                            break;
                                        }
                                        tt = 1;
                                    }
                                // debug << st << endl;
                                DF(j, r - 1, l)
                                    if (st[j] == st[r]) {
                                        pos = j;
                                        break;
                                    }
                            }
                        }
                        work(pos);
                    }
                }
                if (st[pos] != ss[pos]) work(pos);
                if (ans.size() < n) break;
                lim++;
                ans.clear();
                st = sk;
            }
            // debug << ans.size() << endl;
            assert(ans.size() < n);
        // }
    }
    assert(st == ss);
    cout << ans.size() << '\n';
    assert(ans.size() < n);
    if (flag) {
        // reverse(all(ss));
        for (int& i: ans) i = n - i + 1;
    }
    for (int i: ans) cout << i << ' '; cout << '\n';
    // {
    //     vector <int> aa = ans;
    //     st = sk;
    //     for (int i: aa) {
    //         work(i);
    //     }
    //     assert(st == ss);
    // }
}
bool ed;
signed main() {
    // debug << abs(&ed - &be) / 1024 / 1024 << endl;
    ios::sync_with_stdio(0); // don't use puts
    cin.tie(0), cout.tie(0);
    int _ = 1;
    cin >> _;
    while (_--) zhk();
    return 0;
}
/* why?
*/
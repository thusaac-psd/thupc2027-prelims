// 12.03
#include<iostream>
#include<vector>
#include<cassert>
#include<array>
using namespace std;
typedef long long ll;
const int N1 = 2e5 + 10;
const int N = 70;

inline ll gcd(ll a, ll b) { if(b == 0) return a; return gcd(b, a % b); }

int T, n;
ll pw2[N], pw3[N];
ll a[N1], sum;
int p, q;
vector<int> b[N][N];
ll c[N];

vector<array<int, 3>> ans;

bool div(ll x, int &p, int &q) {
    p = q = 0;
    for(ll cur = x; cur % 3 == 0; cur /= 3, ++p);
    for(ll cur = x; cur % 2 == 0; cur /= 2, ++q);
    return pw3[p] * pw2[q] == x;
}

int pop(vector<int> &a) { int tmp = a.back(); a.pop_back(); return tmp; }

void clear() {
    ans.clear();
    sum = 0;
    for(int i = 0; i < N; i++) for(int j = 0; j < N; j++) b[i][j].clear();
}

int main() {

    pw2[0] = pw3[0] = 1;
    for(int i = 1; i < 63; i++) pw2[i] = pw2[i - 1] * 2;
    for(int i = 1; i < 38; i++) pw3[i] = pw3[i - 1] * 3;

    cin >> T;
    while(T--) {
        cin >> n; clear();
        ll d = 0;
        for(int i = 1; i <= n; i++) cin >> a[i], d = gcd(d, a[i]);
        for(int i = 1; i <= n; i++) a[i] /= d, sum += a[i];
        if(!div(sum, p, q)) { cout << "NO\n"; continue; }
        bool flag = true;
        for(int i = 1; i <= n; i++) {
            int x, y;
            if(!div(a[i], x, y)) { flag = false; break; }
            b[x][y].push_back(i);
        }
        if(!flag) { cout << "No\n"; continue; }
        for(int i = 0; i < p; i++) {
            for(int j = 0; j <= q; j++) c[j] = 0;
            for(int j = q; j >= 0; j--) {
                while((int)b[i][j].size() - c[j] >= 3) {
                    int x = pop(b[i][j]), y = pop(b[i][j]), z = pop(b[i][j]);
                    ans.push_back({x, y, z});
                    b[i + 1][j].push_back(min(min(x, y), z));
                }
                if(j == 0 && b[i][j].size() != c[j]) { flag = false; break; }
                if(b[i][j].size() < c[j]) {
                    c[j - 1] = (c[j] - (ll)b[i][j].size()) * 2;
                } else if(b[i][j].size() - c[j] == 2) {
                    c[j - 1] = 2;
                } else if(b[i][j].size() - c[j] == 1) {
                    c[j - 1] = 4;
                }
            }
            if(!flag) break;
            for(int j = 0; j <= q; j++) {
                if(c[j] > b[i][j].size()) { flag = false; break; }
                while((int)b[i][j].size() - c[j] >= 3) {
                    int x = pop(b[i][j]), y = pop(b[i][j]), z = pop(b[i][j]);
                    ans.push_back({x, y, z});
                    b[i + 1][j].push_back(min(min(x, y), z));
                }
                assert(b[i][j].size() % 2 == 0);
                while(!b[i][j].empty()) {
                    int x = pop(b[i][j]), y = pop(b[i][j]);
                    ans.push_back({x, y, -1});
                    b[i][j + 1].push_back(min(x, y));
                }
            }
            if(!flag) break;
        }
        if(!flag) { cout << "nO\n"; continue; }
        for(int j = 0; j < q; j++) {
            if(b[p][j].size() % 2 != 0) { flag = false; break; }
            while(!b[p][j].empty()) {
                int x = pop(b[p][j]), y = pop(b[p][j]);
                ans.push_back({x, y, -1});
                b[p][j + 1].push_back(min(x, y));
            }
        }
        if(!flag) { cout << "no\n"; continue; }
        cout << "Yes\n";
        cout << ans.size() << '\n';
        for(auto [x, y, z] : ans) {
            if(z == -1) cout << "2 " << x << ' ' << y << '\n';
            else cout << "3 " << x << ' ' << y << ' ' << z << '\n';
        }
    }
    
    return 0;
}
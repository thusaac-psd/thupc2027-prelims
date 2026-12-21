#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e5 + 5;
int n, a[MAXN];
struct node{ int x, y, o; }b[MAXN];
int cnt[65][65], now[65][65];
vector<int> ve[65][65];

void solve(){
    cin >> n; int g = 0; a[n + 1] = 0;
    for(int i = 1; i <= n; ++i) cin >> a[i], g = __gcd(g, a[i]);
    for(int i = 1; i <= n; ++i) a[n + 1] += (a[i] /= g);
    for(int i = 0; i <= 60; ++i) for(int j = 0; j <= 60; ++j){
        cnt[i][j] = now[i][j] = 0;
    }
    for(int i = 1; i <= n + 1; ++i){
        b[i] = {0, 0};
        while(!(a[i] % 2)) b[i].x++, a[i] /= 2;
        while(!(a[i] % 3)) b[i].y++, a[i] /= 3;
        if(a[i] != 1) return cout << "No\n", void();
        if(i <= n) cnt[b[i].x][b[i].y]++;
        else now[b[i].x][b[i].y]++;
    }
    vector<node> vec;
    for(int i = 60; i >= 0; --i){
        for(int j = 0; j <= 60; ++j) for(int T = cnt[j][i]; T; --T){
            // cout << j << ' ' << i << '\n';
            bool flag = false;
            for(int k = j; k <= 60; ++k) if(now[k][i]){
                for(int t = k; t > j; --t){
                    vec.push_back({t - 1, i, 2});
                    now[t][i]--, now[t - 1][i] += 2;
                }
                now[j][i]--; flag = true; break;
            }
            if(!flag) return cout << "No\n", void();
        }
        for(int j = 0; j <= 60; ++j) for(int T = now[j][i]; T; --T){
            vec.push_back({j, i - 1, 3});
            now[j][i - 1] += 3;
        }
    }
    reverse(vec.begin(), vec.end());
    for(int i = 1; i <= n; ++i){
        ve[b[i].x][b[i].y].push_back(i);
    }
    cout << "Yes\n";
    cout << (int)vec.size() << '\n';
    for(auto [x, y, o] : vec){
        if(o == 2){
            int X = ve[x][y].back(); ve[x][y].pop_back();
            int Y = ve[x][y].back(); ve[x][y].pop_back();
            if(X > Y) swap(X, Y);
            cout << "2 " << X << ' ' << Y << '\n';
            ve[x + 1][y].push_back(X);
        }else{
            int X = ve[x][y].back(); ve[x][y].pop_back();
            int Y = ve[x][y].back(); ve[x][y].pop_back();
            int Z = ve[x][y].back(); ve[x][y].pop_back();
            int X1 = min({X, Y, Z}), Z1 = max({X, Y, Z}), Y1 = X + Y + Z - X1 - Z1;
            cout << "3 " << X1 << ' ' << Y1 << ' ' << Z1 << '\n';
            ve[x][y + 1].push_back(X1);
        }
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int T; cin >> T; while(T--) solve();

    return 0;
}
// Computers Are Fast Nowadays
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pii pair<int, int>
#define fi first
#define se second
const int N = 5e5 + 5, M = 1e6 + 5;
const int inf = 1e9, mod = 998244353;
const ll INF = 1e18, RMX = 2324814;
mt19937 rd(time(0));
uniform_int_distribution <int> dist(0, RMX);

int n;
ll a[N], t2[N], t3[N];

void solve(){
    cin >> n;
    ll tmp = -1, sum = 0;
    for (int i = 1; i <= n; i ++ ){
        cin >> a[i]; sum += a[i];
        t2[i] = t3[i] = 0;
        ll x = a[i];
        while (x % 2 == 0) x /= 2;
        while (x % 3 == 0) x /= 3;
        if (tmp == -1) tmp = x;
        else if (x != tmp) tmp = -2;
    }

    if (tmp == -2){
        cout << "No\n";
        return ;
    }
    for (int i = 1; i <= n; i ++ ) a[i] /= tmp;
    sum /= tmp;

    int cnt2 = 0, cnt3 = 0;
    for (int i = 1; i <= n; i ++ ){
        if (sum % a[i]){
            cout << "No\n";
            return ;
        }
        ll qwq = sum / a[i];
        while (qwq % 2 == 0) t2[i] ++, cnt2 ++, qwq /= 2;
        while (qwq % 3 == 0) t3[i] ++, cnt3 ++, qwq /= 3;
    }

    map <ll, vector <int>> mp;
    for (int i = 1; i <= n; i ++ ) mp[a[i]].push_back(i);
    vector <vector <int>> arr;
    for (auto &i : mp){
        ll num = i.fi, c = i.se.size();
        bool f2 = (sum / num) % 2 == 0;
        bool f3 = (sum / num) % 3 == 0;
        // cout << num << " " << c << "\n";
        if (!f2 && !f3) break;
        if (!f2 && c % 3){
            cout << "No\n";
            return ;
        }
        if (!f3 && c % 2){
            cout << "No\n";
            return ;
        }
        if (!f2){
            for (int id = 0; id < i.se.size(); id += 3) mp[num * 3].push_back(min({i.se[id], i.se[id + 1], i.se[id + 2]})), arr.push_back({i.se[id], i.se[id + 1], i.se[id + 2]});
        }
        else if (!f3){
            for (int id = 0; id < i.se.size(); id += 2) mp[num * 2].push_back(min({i.se[id], i.se[id + 1]})), arr.push_back({i.se[id], i.se[id + 1]});
        }
        else{
            if (i.se.size() % 2 == 0){
                for (int id = 0; id < i.se.size(); id += 2) mp[num * 2].push_back(min({i.se[id], i.se[id + 1]})), arr.push_back({i.se[id], i.se[id + 1]});
            }
            else if (i.se.size() > 1){
                for (int id = 0; id < i.se.size() - 3; id += 2) mp[num * 2].push_back(min({i.se[id], i.se[id + 1]})), arr.push_back({i.se[id], i.se[id + 1]});
                int id = i.se.size() - 3;
                mp[num * 3].push_back(min({i.se[id], i.se[id + 1], i.se[id + 2]})), arr.push_back({i.se[id], i.se[id + 1], i.se[id + 2]});
            }
            else{
                cout << "No\n";
                return ;
            }
        }
    }
    cout << "Yes\n";
    for (auto i : arr){
        cout << i.size() << " ";
        for (auto j : i) cout << j << " ";
        cout << "\n";
    }
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while (T -- ) solve();
}
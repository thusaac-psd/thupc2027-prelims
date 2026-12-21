#include <bits/stdc++.h>
#define ll long long
using namespace std;
ll f(ll x) {
    while(x % 2 == 0)x /= 2;
    while(x % 3 == 0)x /= 3;
    return x;
}
int main() {
    
    auto solve = [&]{
        int n;
        cin >> n;
        vector<ll>a(n);
        for (int i = 0;i < n;i++)cin >> a[i];
        for (auto x : a) 
            if(f(x) != f(a[0])){
                cout << "No\n";
                return;
            }
        map<ll, vector<int>>mp{};
        for (int i = 0;i < n;i++) {
            mp[a[i]].push_back(i + 1);
        }
        vector<pair<int, vector<int>>>ans{};
        while(mp.size()){
            auto it = mp.begin();
            ll v = it -> first;
            auto tmp = it ->second;
            mp.erase(it);
            sort(tmp.begin(), tmp.end());
            if(tmp.size() == 1 && mp.empty())break;
            if(tmp.size() == 1){
                cout << "No\n";
                return;
            }
            int i = 0;
            if (tmp.size() % 2) {
                ans.push_back({3, {tmp[0], tmp[1], tmp[2]}});
                mp[v * 3].push_back(tmp[0]);
                i = 3;
            }
            for(;i < tmp.size();i += 2) {
                ans.push_back({2, {tmp[i], tmp[i + 1]}});
                mp[v * 2].push_back(tmp[1]);
            }
        }
        cout << "Yes\n";
        cout << ans.size() << '\n';
        for (auto p : ans) {
            cout << p.first;
            for (auto x : p.second)cout << ' ' << x;
            cout << '\n';
        }
    };
    cin.tie(0);cout.tie(0);
    ios::sync_with_stdio(0);
    int oT_To;
    cin >> oT_To;
    while(oT_To--)solve();
    return 0;
}
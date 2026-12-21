#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#include<ext/rope>

#define int ULL

using namespace std;
using namespace __gnu_cxx;
using namespace __gnu_pbds;

using LL = long long;
using ULL = unsigned long long;
using i128 = unsigned long long;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

void _main();

signed main(){
    ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
    int t; cin>>t;
    while(t --) _main();
    return 0;
}

int n;
ULL a[200010];
vector<vector<int>> ans;

int join(vector<int> p){
    sort(p.begin(), p.end());
    a[p[0]] *= p.size();
    ans.push_back(p);
    return p[0];
}

int get(vector<int> &b, ULL x){
    if(b.empty() || a[b.back()] > x) return 0;
    if(a[b.back()] == x) {
        int id = b.back();
        b.pop_back();
        return id;
    }
    if(x % 3 != 0) return 0;
    int a = get(b, x / 3);
    if(!a) return 0;
    int d = get(b, x / 3);
    if(!d) return 0;
    int c = get(b, x / 3);
    if(!c) return 0;
    return join({a, d, c});
}

int get2(__int128 x){
    int cnt = 0;
    while(x % 2 == 0) x /= 2, cnt ++;
    return cnt;
}

void _main(){
    vector<vector<int>>().swap(ans);
    cin>>n;
    i128 sum = 0;
    for(int i = 1; i <= n; i ++) cin>>a[i], sum += a[i];
    int m = get2(sum);
    vector<vector<int>> b(m + 1);
    for(int i = 1; i <= n; i ++) {
        if(get2(a[i]) > m) return cout<<"NO\n", void();
        b[get2(a[i])].push_back(i);
    }
    for(int i = 0; i <= m; i ++) {
        auto &v = b[i];
        sort(v.begin(), v.end(), [](const int &x, const int &y){
            if(a[x] != a[y]) return a[x] < a[y];
            return x > y;
        });
        if(i == m){
            if(!get(v, sum) || !v.empty()) return cout<<"NO\n", void();
            break;
        }
        while(!v.empty()){
            int x = v.back(); v.pop_back();
            int y = get(v, a[x]);
            if(!y) return cout<<"NO\n", void();
            b[i + 1].push_back(join({x, y}));
        }
    }
    cout<<"YES\n";
    cout<<ans.size()<<'\n';
    for(int i = 0; i < ans.size(); i ++){
        cout<<ans[i].size()<<' ';
        for(auto x : ans[i]) cout<<x<<' ';
        cout<<'\n';
    }
}
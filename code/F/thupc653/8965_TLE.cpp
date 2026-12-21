#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e5+5;
int T,n,a[N],sum;
map<int,vector<int>>mp;
vector<pair<int,vector<int>>>ans;
bool dfs(map<int,vector<int>> cur_mp, vector<pair<int,vector<int>>>& cur_ans) {
    if (cur_mp.empty()) return false;
    auto it = cur_mp.begin();
    int x = it->first;
    vector<int> val = it->second;
    int num = val.size();
    if (x == sum) return num == 1;
    if (sum % x != 0 || num == 1) return false;
    bool is2 = (sum % (x * 2) == 0);
    bool is3 = (sum % (x * 3) == 0);
    if (!is2 && !is3) return false;
    if (is2 && !is3) {
        if (num % 2 != 0) return false;
        int num2 = num / 2;
        cur_mp.erase(it);
        for (int i = 0; i < num2; ++i) {
            int u = val[2*i], v = val[2*i+1];
            if (u > v) swap(u, v);
            cur_ans.push_back({2, {u, v}});
            cur_mp[x * 2].push_back(u);
        }
        return dfs(cur_mp, cur_ans);
    }
    if (is3 && !is2) {
        if (num % 3 != 0) return false;
        int num3 = num / 3;
        cur_mp.erase(it);
        for (int i = 0; i < num3; ++i) {
            int u = val[3*i], v = val[3*i+1], w = val[3*i+2];
            if (u > v) swap(u, v);
            if (u > w) swap(u, w);
            if (v > w) swap(v, w);
            cur_ans.push_back({3, {u, v, w}});
            cur_mp[x * 3].push_back(u);
        }
        return dfs(cur_mp, cur_ans);
    }
    vector<int> try_num3;
    int max_t = num / 3;
    while (max_t >= 0 && (num - 3 * max_t) % 2 != 0) max_t--;
    if (max_t >= 0) try_num3.push_back(max_t);
    int min_t = 0;
    while (min_t <= num / 3 && (num - 3 * min_t) % 2 != 0) min_t++;
    if (min_t <= num / 3) try_num3.push_back(min_t);
    sort(try_num3.begin(), try_num3.end());
    try_num3.erase(unique(try_num3.begin(), try_num3.end()), try_num3.end());
    for (int num3 : try_num3) {
        int num2 = (num - 3 * num3) / 2;
        map<int, vector<int>> nxt_mp = cur_mp;
        vector<pair<int, vector<int>>> nxt_ans = cur_ans;
        nxt_mp.erase(x);
        int idx = 0;
        for (int i = 0; i < num3; ++i) {
            int u = val[idx++], v = val[idx++], w = val[idx++];
            if (u > v) swap(u, v);
            if (u > w) swap(u, w);
            if (v > w) swap(v, w);
            nxt_ans.push_back({3, {u, v, w}});
            nxt_mp[x * 3].push_back(u);
        }
        for (int i = 0; i < num2; ++i) {
            int u = val[idx++], v = val[idx++];
            if (u > v) swap(u, v);
            nxt_ans.push_back({2, {u, v}});
            nxt_mp[x * 2].push_back(u);
        }
        if (dfs(nxt_mp, nxt_ans)) {
            cur_ans = nxt_ans;
            return true;
        }
    }
    return false;
}
void sol(){
    cin>>n;
    mp.clear();
    ans.clear();
    sum=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        sum+=a[i];
        mp[a[i]].push_back(i);
    }
    if (dfs(mp, ans)) {
        cout<<"Yes\n"<<ans.size()<<'\n';
        for(auto op:ans){
            cout<<op.first;
            for(auto idx:op.second)cout<<' '<<idx;
            cout<<'\n';
        }
    } else {
        cout<<"No\n";
    }
}
signed main(){
    cin.tie(0);cout.tie(0);ios::sync_with_stdio(0);
    cin>>T;
    while(T--)sol();
    return 0;
}
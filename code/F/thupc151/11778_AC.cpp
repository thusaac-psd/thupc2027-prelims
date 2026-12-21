#include <bits/stdc++.h>
using namespace std;
using L = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vector<L> a(n);
        L s = 0;
        for(L& x : a){ 
            cin >> x; 
            s += x; 
        }
        L c = s;
        int h = 0, w = 0;
        while(c % 2 == 0){ c /= 2; ++h; }
        while(c % 3 == 0){ c /= 3; ++w; }
        
        vector<vector<vector<int>>> b(h + 1, vector<vector<int>>(w + 1));
        vector<array<int, 4>> r;
        bool f = true;
        
        for(int id = 0; id < n; ++id){
            L x = a[id];
            int i = 0, j = 0;
            while(x % 2 == 0){ x /= 2; ++i; }
            while(x % 3 == 0){ x /= 3; ++j; }
            if(x != c || i > h || j > w) f = false;
            else b[i][j].push_back(id + 1);
        }
        
        auto m = [&](int i, int j, int k){
            auto& v = b[i][j];
            // 【修复点】：这里圆括号改成了大括号
            array<int, 4> q{k, 0, 0, 0};
            for(int p = 1; p <= k; ++p){ 
                q[p] = v.back(); 
                v.pop_back(); 
            }
            int id = *min_element(q.begin() + 1, q.begin() + k + 1);
            r.push_back(q);
            b[i + (k == 2)][j + (k == 3)].push_back(id);
        };
        
        for(int i = 0; i < h && f; ++i){
            vector<int> e(w + 2), d(w + 2);
            for(int j = 0; j <= w; ++j)
                e[j + 1] = (e[j] + (int)b[i][j].size()) % 2;
            if(e[w + 1]){ f = false; break; }
            
            for(int j = w; j >= 0; --j){
                L u = max(0LL, 3LL * d[j + 1] - (L)b[i][j].size());
                u += (u % 2 != e[j]);
                if(u > n){ f = false; break; }
                d[j] = (int)u;
            }
            if(!f || d[0]){ f = false; break; }
            
            for(int j = 0; j <= w; ++j){
                for(int z = 0; z < d[j + 1]; ++z) m(i, j, 3);
                while(!b[i][j].empty()) m(i, j, 2);
            }
        }
        
        for(int j = 0; j < w && f; ++j){
            if(b[h][j].size() % 3) f = false;
            else while(!b[h][j].empty()) m(h, j, 3);
        }
        
        if(!f || b[h][w].size() != 1){ 
            cout << "No\n"; 
            continue; 
        }
        
        cout << "Yes\n" << r.size() << '\n';
        for(auto q : r){
            cout << q[0];
            for(int j = 1; j <= q[0]; ++j) cout << ' ' << q[j];
            cout << '\n';
        }
    }
    return 0;
}
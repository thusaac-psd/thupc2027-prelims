#include<bits/stdc++.h>
#define int long long
#define fo(i, l, r) for(int i = (l); i <= (r); ++i)
using namespace std;
const int N = 200005;
int T, n, a[N], pos[N];
struct Node{
    int c2, c3, id;
};
inline bool cmp(Node x, Node y){
    if(x.c2 != y.c2) return x.c2 > y.c2;
    return x.c3 > y.c3;
}
signed main(){
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> T; while(T--){
        cin >> n; fo(i, 1, n) cin >> a[i];
        int S = 0; fo(i, 1, n) S += a[i];
        int d = S; fo(i, 1, n) d = __gcd(d, a[i]);
        fo(i, 1, n) a[i] /= d;
        S /= d;
        bool flag = true;
        vector<Node> b;
        fo(i, 1, n){
            int cnt2 = 0, cnt3 = 0;
            while(a[i] % 2 == 0) cnt2++, a[i] /= 2;
            while(a[i] % 3 == 0) cnt3++, a[i] /= 3;
            if(a[i] != 1){
                cout << "No" << '\n';
                flag = false;
                break;
            }
            // cerr << cnt2 << ' ' << cnt3 << '\n';
            b.push_back({cnt2, cnt3, i});
        }
        if(!flag) continue;
        sort(b.begin(), b.end(), cmp);
        int cnt2 = 0, cnt3 = 0;
        while(S % 2 == 0) cnt2++, S /= 2;
        while(S % 3 == 0) cnt3++, S /= 3;
        if(S != 1){
            cout << "No" << '\n';
            continue;
        }
        int tot = 0;
        multiset<pair<int, int> > s;
        s.insert({cnt3, ++tot});
        int width = cnt2;
        vector<Node> ops;
        fo(i, 1, n){
            auto [c2, c3, id] = b[i - 1];
            // cerr << c2 << ' ' << c3 << '\n';
            while(c2 < width){
                if(2 * s.size() + i - 1 > n){
                    flag = false;
                    break;
                }
                auto ss = s;
                for(auto p : ss){
                    s.insert({p.first, ++tot});
                    ops.push_back({p.second, tot, 0});
                }
                width--;
            }
            if(!flag || c2 < width) break;
            auto it = s.lower_bound({c3, 0});
            if(it == s.end()){
                flag = false;
                break;
            }
            int height = (*it).first, u = (*it).second;
            s.erase(it);
            while(c3 < height){
                ops.push_back({u, tot + 1, tot + 2});
                height--;
                s.insert({height, ++tot}), s.insert({height, ++tot});
                if(s.size() + i > n){
                    flag = false;
                    break;
                }
            }
            // cerr << u << ' ' << id << '\n';
            pos[u] = id;
        }
        cout << (flag ? "Yes" : "No") << '\n';
        if(flag){
            reverse(ops.begin(), ops.end());
            cout << ops.size() << '\n';
            for(auto [p1, p2, p3] : ops){
                if(p3 == 0){
                    cout << 2 << ' ' << pos[p1] << ' ' << pos[p2] << '\n';
                    pos[p1] = min(pos[p1], pos[p2]);
                }else{
                    cout << 3 << ' ' << pos[p1] << ' ' << pos[p2] << ' ' << pos[p3] << '\n';
                    pos[p1] = min(pos[p1], pos[p2]);
                    pos[p1] = min(pos[p1], pos[p3]);
                }
            }
        }
    }
    return 0;
}
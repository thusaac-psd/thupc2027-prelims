#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair <int,int> pii;

bool solve(){
    vector <int> s[65][45];
    int n; cin >> n;
    set <ll> rem;
    for(int i = 1;i <= n;i ++){
        ll w; cin >> w;
        int c2 = 0,c3 = 0;
        while(w % 2 == 0){ w /= 2; c2 ++; }
        while(w % 3 == 0){ w /= 3; c3 ++; }
        s[c2][c3].push_back(i);
        rem.insert(w);
    }
    if(rem.size() > 1) return 0;
    vector <tuple <int,int,int> > ans;
    int num = 0;
    for(int x = 0;x < 64;x ++){
        for(int y = 0;y < 42;y ++){
            sort(s[x][y].begin(),s[x][y].end());
            while(s[x][y].size() >= 6){
                vector <int> tmp;
                for(int i = 0;i < 6;i ++){
                    tmp.push_back(s[x][y].back());
                    s[x][y].pop_back();
                }
                sort(tmp.begin(),tmp.end());
                ans.push_back({tmp[0],tmp[1],-1}); s[x + 1][y].push_back(tmp[0]);
                ans.push_back({tmp[2],tmp[3],-1}); s[x + 1][y].push_back(tmp[2]);
                ans.push_back({tmp[4],tmp[5],-1}); s[x + 1][y].push_back(tmp[4]);
            }
            int cur = s[x][y].size();
            if(cur == 1){
                num ++;
                continue;
            }
            if(cur == 0) continue;
            vector <int> tmp = s[x][y]; s[x][y].clear();
            sort(tmp.begin(),tmp.end());
            if(cur == 2){
                ans.push_back({tmp[0],tmp[1],-1}); s[x + 1][y].push_back(tmp[0]);
            }
            if(cur == 4){
                ans.push_back({tmp[0],tmp[1],-1}); s[x + 1][y].push_back(tmp[0]);
                ans.push_back({tmp[2],tmp[3],-1}); s[x + 1][y].push_back(tmp[2]);
            }
            if(cur == 3){
                ans.push_back({tmp[0],tmp[1],tmp[2]}); s[x][y + 1].push_back(tmp[0]);
            }
            if(cur == 5){
                ans.push_back({tmp[0],tmp[1],-1}); s[x + 1][y].push_back(tmp[0]);
                ans.push_back({tmp[2],tmp[3],tmp[4]}); s[x][y + 1].push_back(tmp[2]);
            }
        }
    }
    if(num > 1) return 0;
    cout << "Yes\n";
    cout << ans.size() << '\n';
    for(auto [x,y,z] : ans){
        if(z == -1) cout << 2 << ' ' << x << ' ' << y << '\n';
        else cout << 3 << ' ' << x << ' ' << y << ' ' << z << '\n';
    }
    return 1;
}

int main(){
    ios::sync_with_stdio(false);
    int T;
    cin >> T;
    while(T --){
        if(!solve()) cout << "No\n";
    }
    return 0;
}
#include<bits/stdc++.h>
using namespace std;
typedef __int128_t ll;
int T;
struct state{
    ll x1, y1, x2, y2;
    bool operator < (const state x)const{
        if(x1 != x.x1) return x1 < x.x1;
        if(y1 != x.y1) return y1 < x.y1;
        if(x2 != x.x2) return x2 < x.x2;
        if(y2 != x.y2) return y2 < x.y2;
        return false;
    }
};
map<state, set<pair<ll, ll> > >pos, d;
void dfs(ll x1, ll y1, ll x2, ll y2, ll x3, ll y3){
    // cout << x1 << " " << y1 << " " << x2 << " " << y2 << " " << x3 << " " << y3 << "\n";
    state S = {x2 - x1, y2 - y1, x3 - x1, y3 - y1};
    set<pair<ll, ll> > *ps = &pos[S];
    if (ps->find(make_pair(x1, y1)) != ps->end()) return ;
    bool fl = 0;
    set<pair<ll, ll> > *dis = &d[S];
    for (auto it = ps->begin(); it != ps->end(); ++it){
        pair<ll, ll> ds = make_pair(x1 - it->first, y1 - it->second);
        if (dis->find(ds) != dis->end()){
            fl = 1;
            break ;
        }
        ds.first = -ds.first, ds.second = -ds.second;
        if (dis->find(ds) != dis->end()){
            fl = 1;
            break ;
        }
    }
    if (fl) return;
    ps->insert(make_pair(x1, y1));
    for (auto it = ps->begin(); it != ps->end(); ++it){
        pair<ll, ll> ds = make_pair((x1 - it->first), (y1 - it->second));
        dis->insert(ds);
    }
    dfs(x2+x3-x1, y2+y3-y1, x2, y2, x3, y3);
    dfs(x1, y1, x1+x3-x2, y1+y3-y2, x3, y3);
    dfs(x1, y1, x2, y2, x1+x2-x3, y1+y2-y3);
}
ll gcd(ll x, ll y){
    return __gcd((x<0?-x:x), (y<0?-y:y));
}
int main(){
    ios::sync_with_stdio(false);
    cin >> T;
    while(T--){
        pos.clear(), d.clear();
        int x1,y1,x2,y2,x3,y3;
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
        dfs(x1, y1, x2, y2, x3, y3);
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
        state S = {x2 - x1, y2 - y1, x3 - x1, y3 - y1};
        // cout << "ok\n";
        if(!pos.count(S)) cout << "No\n";
        else{
            if(pos[S].find(make_pair(x1, y1)) != pos[S].end()) cout << "Yes\n";
            else{
                ll dx = x1 - pos[S].begin()->first, dy = y1 - pos[S].begin()->second;
                vector<pair<ll, ll> > ds;
                for(const auto &m: d){
                    for(auto e : m.second) ds.push_back(e);
                }
                bool fl = 0;
                ll gd = 0;
                for(int i = 0; i < ds.size(); ++i){
                    gd = gcd(gd, ds[i].first);
                    if(ds[i].first){ 
                        if(!fl){
                            swap(ds[i], ds[0]);
                            fl = 1;
                        }
                        else{
                            swap(ds[i], ds[1]);
                            while(ds[1].first){
                                if(llabs(ds[1].first) > llabs(ds[0].first)) swap(ds[0], ds[1]);
                                else{
                                    ll k = ds[0].first / ds[1].first;
                                    ds[0].first -= ds[1].first * k;
                                    ds[0].second -= ds[1].second * k;
                                }
                            }
                        }
                    }
                } 
                assert(llabs(ds[0].first) == gd);
                gd = 0;
                for(int i = 1; i < ds.size(); ++i) gd = gcd(gd, ds[i].second);
                if(ds[0].first == 0){
                    if(dx != 0) cout << "No\n";
                    else{
                        gd = gcd(gd, ds[0].second);
                        if (gd == 0){
                            if (dy == 0) cout << "Yes\n";
                            else cout << "No\n";
                        }
                        else if(dy % gd == 0) cout << "Yes\n";
                        else cout << "No\n";
                    }
                }
                else if(dx % ds[0].first == 0){
                    ll k = dx / ds[0].first;
                    dx -= ds[0].first * k;
                    dy -= ds[0].second * k;
                    if (gd == 0){
                        if (dy == 0) cout << "Yes\n";
                        else cout << "No\n";
                    }
                    else if(dy % gd == 0) cout << "Yes\n";
                    else cout << "No\n";
                }
                else cout << "No\n";
            }
        }
    }
}
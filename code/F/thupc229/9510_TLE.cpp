#include<bits/stdc++.h>
#define int long long
#define f(i , l , r) for(int i = (l);i <= (r);++ i)
#define d(i , l , r) for(int i = (r);i >= (l);-- i)
#define pii pair<int,int>
#define pb push_back
#define fi first
#define sc second
#define lowbit(x) ((x)&-(x))
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout)
using namespace std;
const int N = 1e6 + 10;
int n , a[N] , h;
pii st[N];
map<int,int>mp , t;
map<int,vector<int>>vec;
int solve(int u){
    int res = t[u];
    if(u % 2 == 0){
        int now = solve(u / 2);
        if(now <= -1e18)return -1e18;
        res += now;
    }
    st[++h] = {u , -mp[u] / 3};
    // cout << u << " " << res << " " << t[u] << "\n";
    if(mp[u] >= res)mp[u] -= res , res = 0;
    else res -= mp[u] , mp[u] = 0;
    if(u % 3 == 0)mp[u / 3] = (mp[u] + (res & 1)) * 3 , mp[u] = 0;
    else {
        if(mp[u] + (res & 1))return -1e18;
    }
    res += res & 1;
    // cout << u << " " << res << "\n";
    st[++h] = {u , res / 2};
    return res / 2;
}
void work(){
    cin >> n;
    // cerr << "ok\n";
    h = 0 , t.clear() , mp.clear() , vec.clear();
    int sum = 0;
    f(i , 1 , n)cin >> a[i] , sum += a[i] , t[a[i]] ++ , vec[a[i]].pb(i);
    mp[sum] = 1;
    while(1){
        // cout << mp[sum] << "\n";
        if(solve(sum) <= -1e18)return cout << "No\n" , void();
        if(sum % 3 != 0)break;
        sum /= 3;
    }
    sort(st + 1 , st + 1 + h);
    cout << "Yes\n";
    // return ;
    int cnt = 0;
    f(i , 1 , h)cnt += abs(st[i].sc);
    cout << cnt << "\n";
    f(i , 1 , h){
        int u = st[i].fi , c = st[i].sc;
        // cout << u << " " << c << "\n";
        if(c < 0){
            c = -c;
            f(j , 1 , c){
                cout << 3 << " ";
                int id = 1e9;
                id = min(vec[u].back() , id) , cout << vec[u].back() << " ";vec[u].pop_back();
                id = min(vec[u].back() , id) , cout << vec[u].back() << " ";vec[u].pop_back();
                id = min(vec[u].back() , id) , cout << vec[u].back() << " ";vec[u].pop_back();
                cout << "\n";
                vec[u*3].pb(id);
            }
        }
        else {
            f(j , 1 , c){
                cout << 2 << " ";
                int id = 1e9;
                id = min(vec[u].back() , id) , cout << vec[u].back() << " ";vec[u].pop_back();
                id = min(vec[u].back() , id) , cout << vec[u].back() << " ";vec[u].pop_back();
                cout << "\n";
                vec[u*2].pb(id);
            }
        }
    }
}
signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0) , cout.tie(0);
    int T = 1;cin >> T;
    while(T --)work();
}
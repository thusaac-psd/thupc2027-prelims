#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 2e5 + 31;

ll readint() {
	ll k = 0, f = 1, c = getchar_unlocked();
	for (; !isdigit(c); c = getchar_unlocked()) if (c == '-') f = -1;
	for (; isdigit(c); c = getchar_unlocked()) k = k * 10 + (c ^ 48);
	return k * f;
}

int n,m; ll a[N],b[N * 4];
map<ll,int> mp,mp2,mp3;
vector<int> vec[N * 4];
priority_queue<ll> q;
vector<array<int,4>> ans;
map<ll,bool> vis;

inline ll f(ll x){
    while(x % 2 == 0)
        x /= 2;
    while(x % 3 == 0)
        x /= 3;
    return x;
}

inline void solve(){
    n = readint();
    ll sum = 0;
    for(int i = 1;i <= n;i++)
        a[i] = readint(), sum += a[i];
    ll v = f(sum);
    for(int i = 1;i <= n;i++)
        if(f(a[i]) != v){
            puts("No");
            return;
        }
    mp.clear(); mp2.clear(); mp3.clear();
    for(int i = 1;i <= n;i++)
        mp[a[i] / v]++;
    while(!q.empty())
        q.pop();
    q.push(sum / v);
    m = 0; vis.clear();
    while(!q.empty()){
        ll x = q.top(); q.pop();
        if(!vis[x]){
            b[++m] = x;
            vis[x] = 1;
        }
        if(mp[x]){
            mp[x]--;
            continue;
        }
        if(x % 2 == 0 && x % 3 == 0){
            if(mp[x / 2] > 0){
                mp2[x / 2]++;
                int tmp = min(mp[x / 2],2);
                for(int i = 1;i <= tmp;i++)
                    q.push(x / 2);
                mp[x / 2] -= tmp;
            }else{
                mp3[x / 3]++;
                q.push(x / 3); q.push(x / 3); q.push(x / 3);
            }
        }else if(x % 2 == 0){
            mp2[x / 2]++;
            q.push(x / 2); q.push(x / 2);
        }else if(x % 3 == 0){
            mp3[x / 3]++;
            q.push(x / 3); q.push(x / 3); q.push(x / 3);
        }else{
            puts("No");
            return;
        }
    }
    sort(b + 1,b + m + 1);
    ans.clear();
    for(int i = 1;i <= n;i++){
        int id = lower_bound(b + 1,b + m + 1,a[i] / v) - b;
        vec[id].push_back(i);
    }
    for(int j = 1;j <= m;j++){
        ll x = b[j]; int l = mp2[x],r = mp3[x];
        // cerr << x << ' ' << l << ' ' << r << endl;
        for(int i = 1;i <= l;i++){
            int u = vec[j].back(); vec[j].pop_back();
            int v = vec[j].back(); vec[j].pop_back();
            if(u > v)
                swap(u,v);
            int id = lower_bound(b + 1,b + m + 1,x * 2) - b;
            vec[id].push_back(u);
            ans.push_back({2,u,v,0});
        }
        for(int i = 1;i <= r;i++){
            int u = vec[j].back(); vec[j].pop_back();
            int v = vec[j].back(); vec[j].pop_back();
            int w = vec[j].back(); vec[j].pop_back();
            if(v > w)
                swap(v,w);
            if(u > v)
                swap(u,v);
            if(v > w)
                swap(v,w);
            int id = lower_bound(b + 1,b + m + 1,x * 3) - b;
            vec[id].push_back(u);
            ans.push_back({3,u,v,w});
        }
    }
    printf("Yes\n%d\n",ans.size());
    for(auto o : ans){
        for(auto i : o) if(i != 0)
            printf("%d ",i);
        putchar('\n');
    }
}

int main(){
    int t = readint();
    while(t--) solve();
}
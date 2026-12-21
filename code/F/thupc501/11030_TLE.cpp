#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 2e5 + 31;

int readint() {
	int k = 0, f = 1, c = getchar_unlocked();
	for (; !isdigit(c); c = getchar_unlocked()) if (c == '-') f = -1;
	for (; isdigit(c); c = getchar_unlocked()) k = k * 10 + (c ^ 48);
	return k * f;
}

int n; ll a[N];
map<ll,int> mp,mp2,mp3;
map<ll,vector<int>> vec;
priority_queue<ll> q;
vector<array<int,4>> ans;
set<ll> st;

inline ll f(ll x){
    while(x % 2 == 0)
        x /= 2;
    while(x % 3 == 0)
        x /= 3;
    return x;
}

void solve(){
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
    while(!q.empty()){
        ll x = q.top(); q.pop();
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
    st.clear(); vec.clear(); ans.clear();
    for(int i = 1;i <= n;i++){
        vec[a[i] / v].push_back(i);
        st.insert(a[i] / v);
    }
    while(!st.empty()){
        int x = *st.begin();
        int l = mp2[x],r = mp3[x];
        // cerr << x << ' ' << l << ' ' << r << endl;
        for(int i = 1;i <= l;i++){
            int u = vec[x].back(); vec[x].pop_back();
            int v = vec[x].back(); vec[x].pop_back();
            if(u > v)
                swap(u,v);
            vec[x * 2].push_back(u);
            st.insert(x * 2);
            ans.push_back({2,u,v,0});
        }
        for(int i = 1;i <= r;i++){
            int u = vec[x].back(); vec[x].pop_back();
            int v = vec[x].back(); vec[x].pop_back();
            int w = vec[x].back(); vec[x].pop_back();
            if(v > w)
                swap(v,w);
            if(u > v)
                swap(u,v);
            if(v > w)
                swap(v,w);
            vec[x * 3].push_back(u);
            st.insert(x * 3);
            ans.push_back({3,u,v,w});
        }
        st.erase(x);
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
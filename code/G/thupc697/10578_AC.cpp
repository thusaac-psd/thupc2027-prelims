#include <bits/stdc++.h>
typedef long long ll;
using namespace std;
#define F(x) x.first
#define S(x) x.second
#define endl '\n'
#define int long long
const int mn=3e5+10;
struct dsu {
	vector<int> f, siz;
	int find(int x) {
		return f[x] == x ? x : f[x] = find(f[x]);
	}
	bool merge(int a, int b) {
		int p = find(a), q = find(b);
		if (p == q) return 0;
		if (siz[p] < siz[q]) swap(p, q);
		f[q] = p;
		siz[p] += siz[q];
		return 1;
	}
	dsu(int n) {
		f.resize(n + 1);
		siz.resize(n + 1);
		for (int i = 1; i <= n; i++)
			f[i] = i, siz[i] = 1;
	}
};
int n,m,l,s,o[mn];
vector<pair<int,int>> to[mn],ot[mn];
int vis1[mn],vis2[mn];
void bfs1(){
    queue<int> q;
    q.push(s);
    vis1[s]=1;
    while(q.size()){
        int now=q.front();
        q.pop();
        for(auto [sub,len] : to[now])
            if(!vis1[sub])
                q.push(sub),vis1[sub]=1;
    }
}
void bfs2(){
    queue<int> q;
    for(int i=1;i<=l;i++)
        q.push(o[i]),vis2[o[i]]=1;
    while(q.size()){
        int now=q.front();
        q.pop();
        for(auto [sub,len] : ot[now])
            if(!vis2[sub])
                q.push(sub),vis2[sub]=1;
    }
}
void solve(){
    cin>>n>>m;
    int sume=0;
    for(int i=1;i<=m;i++){
        int u,v,w;cin>>u>>v>>w;
        to[u].push_back({v,w});
        ot[v].push_back({u,w});
    }
    cin>>s>>l;
    for(int i=1;i<=l;i++)
        cin>>o[i];
    bfs1();bfs2();
    vector<pair<int,pair<int,int>>> eg;
    for(int u=1;u<=n;u++)
        for(auto [v,len] : to[u])
            if(vis1[u] && vis1[v] && vis2[u] && vis2[v])
                eg.push_back({len,{u,v}}),sume+=len;
    sort(eg.begin(),eg.end(),greater<pair<int,pair<int,int>>>());
    dsu ooo(n);
    for(int i=2;i<=l;i++)
        ooo.merge(o[i-1],o[i]);
    int ans=0;
    for(auto [len, tmp] : eg){
        auto [u, v]=tmp;
        if(ooo.merge(u,v))
            ans+=len;
    }
    cout<<sume-ans<<endl;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t=1;// cin>>t;
    while(t--) solve();
    return 0;
}
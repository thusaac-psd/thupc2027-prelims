#include <bits/stdc++.h>
using namespace std;
using ll=long long;
#define endl "\n"
class dsu{
public:
    vector<int>fa;
    dsu(int n):fa(n+1){
        for(int i=0;i<=n;++i){
            fa[i]=i;
        }
    }
    int find(int x){
        return fa[x]==x?x:fa[x]=find(fa[x]);
    }
    bool unite(int a,int b){
        a=find(a),b=find(b);
        if(a==b){
            return 0;
        }
        fa[a]=b;
        return 1;
    }
};
vector<ll>ew;
bool cmp(int a,int b){
    return ew[a]>ew[b];
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int>ex(m),ey(m);
    ew.resize(m);
    vector<vector<int>>g1(n+1),g2(n+1);
    for(int i=0;i<m;++i){
        int x,y;
        ll w;
        cin >> x >> y >> w;
        ex[i]=x;
        ey[i]=y;
        ew[i]=w;
        g1[x].push_back(y);
        g2[y].push_back(x);
    }
    int s,l;
    cin >> s >> l;
    vector<int>q(l);
    for(int i=0;i<l;++i){
        cin >> q[i];
    }
    vector<char>comeFromS(n+1,0);
    vector<char>gotoQ(n+1,0);
    queue<int>que;
    comeFromS[s]=1;
    que.push(s);
    while(!que.empty()){
        int u=que.front();
        que.pop();
        for(auto v:g1[u]){
            if(!comeFromS[v]){
                comeFromS[v]=1;
                que.push(v);
            }
        }
    }
    for(auto x:q){
        if(!gotoQ[x]){
            gotoQ[x]=1;
            que.push(x);
        }
    }
    while(!que.empty()){
        int u=que.front();
        que.pop();
        for(auto v:g2[u]){
            if(!gotoQ[v]){
                gotoQ[v]=1;
                que.push(v);
            }
        }
    }
    vector<int>index;
    for(int i=0;i<m;++i){
        if(comeFromS[ex[i]]&&gotoQ[ey[i]]){
            index.push_back(i);
        }
    }
    sort(index.begin(),index.end(),cmp);
    dsu newdsu(n);
    for(int i=1;i<l;++i){
        newdsu.unite(q[i],q[0]);
    }
    ll ans=0;
    for(auto i:index){
        if(!newdsu.unite(ex[i],ey[i])){
            ans+=ew[i];
        }
    }
    cout << ans;
    return 0;
}
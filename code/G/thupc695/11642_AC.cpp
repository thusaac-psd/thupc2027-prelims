#include <bits/stdc++.h>
#define int long long
using namespace std;
const int max_=3e5+5;
int n,m,s,l,q[max_];
vector<int>in[max_],out[max_];
int fa[max_],sz[max_];
int root(int x){
    if(fa[x]==x){
        return x;
    }
    return fa[x]=root(fa[x]);
}
bool merge(int x,int y){
    int rx=root(x),ry=root(y);
    if(rx==ry){
        return 0;
    }
    if(rx!=ry){
        if(sz[rx]<sz[ry]){
            swap(rx,ry);
        }
        fa[ry]=rx;
        sz[rx]+=sz[ry];
    }
    return 1;
}
struct node{
    int x,y,w;
}a[max_];
bool froms[max_],toq[max_];
signed main()
{
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin>>n>>m;
    for(int i=1;i<=n;i++){
        fa[i]=i;
        sz[i]=1;
    }
    for(int i=1;i<=m;i++){
        cin>>a[i].x>>a[i].y>>a[i].w;
        in[a[i].y].push_back(i);
        out[a[i].x].push_back(i);
    }
    cin>>s>>l;
    for(int i=1;i<=l;i++){
        cin>>q[i];
    }
    stack<int>st;
    st.push(s);
    froms[s]=1;
    while(!st.empty()){
        int x=st.top();
        st.pop();
        for(int i:out[x]){
            if(!froms[a[i].y]){
                froms[a[i].y]=1;
                st.push(a[i].y);
            }
        }
    }
    for(int i=1;i<=l;i++){
        toq[q[i]]=1;
        st.push(q[i]);
    }
    while(!st.empty()){
        int x=st.top();
        st.pop();
        for(int i:in[x]){
            if(!toq[a[i].x]){
                toq[a[i].x]=1;
                st.push(a[i].x);
            }
        }
    }
    for(int i=2;i<=l;i++){
        merge(q[1],q[i]);
    }
    vector<int>use;
    for(int i=1;i<=m;i++){
        if(froms[a[i].x]&&toq[a[i].y]){
            use.push_back(i);
        }
    }
    sort(use.begin(),use.end(),[&](int x,int y){
        return a[x].w>a[y].w;
    });
    int ans=0;
    for(int i:use){
        if(!merge(a[i].x,a[i].y)){
            ans+=a[i].w;
        }
    }
    cout<<ans<<'\n';
	return 0;
}
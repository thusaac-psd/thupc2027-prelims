#include <bits/stdc++.h>
#define int long long
using namespace std;
const int max_=2e6+5;
int n,a[max_],ans,pos[max_],cnt,fa[max_],f[max_],g[max_];
vector<int>v[max_];
queue<int>qu;
int ff(int x){
    return max(0ll,x);
}
void solve(){
    ans=0;
    cnt=0;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        v[i].clear();
        pos[i]=0;
        fa[i]=0;
        f[i]=0;
        g[i]=0;
    }
    while(!qu.empty()){
        qu.pop();
    }
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    pos[++cnt]=1;
    qu.push(1);
    while(!qu.empty()){
        int x=qu.front();
        qu.pop();
        for(int i:v[x]){
            if(i==fa[x]){
                continue;
            }
            fa[i]=x;
            qu.push(i);
            pos[++cnt]=i;
        }
    }
    for(int i=n;i>=1;i--){
        int now=pos[i];
        int ms=0,mt=0;
        for(int j:v[now]){
            if(j==fa[now]){
                continue;
            }
            int qwqs=f[j]+max(ff(a[j])-ff(a[now]),ff(-a[j])-ff(-a[now]));
            int qwqt=g[j]+min(ff(a[j])-ff(a[now]),ff(-a[j])-ff(-a[now]));
            if(qwqs>ms){
                mt=ms;
                ms=qwqs;
            }else if(qwqs>mt){
                mt=qwqs;
            }
            if(qwqt>ms){
                mt=ms;
                ms=qwqt;
            }else if(qwqt>mt){
                mt=qwqt;
            }
        }
        f[now]=ms;
        g[now]=mt;
    }
    cout<<abs(a[1])+f[1]+g[1]<<'\n';
}
signed main()
{
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int t;
    cin>>t;
    while(t--){
        solve();
    }
	return 0;
}
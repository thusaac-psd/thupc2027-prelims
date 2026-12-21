#include<bits/stdc++.h>
#define int long long
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x);
const int maxn=2e5+10;
int n;
map<int,vector<int> > mp;
vector<vector<int> > res;
void solve(){
    cin>>n,mp.clear(),res.clear();
    for(int i=1,x;i<=n;i++) cin>>x,mp[x].pb(i);
    while(n>1){
        auto it=mp.begin();
        int val=(*it).fi;
        vector<int> vec=(*it).sc;
        mp.erase(it);
        if((int)vec.size()<=1) return cout<<"No"<<endl,void();
        while((int)vec.size()>3){
            int x=vec.back(),y=0;
            n--,vec.pop_back(),y=vec.back(),vec.pop_back();
            res.pb({x,y}),mp[val*2].pb(x);
        }
        if((int)vec.size()==3) n-=2,res.pb({vec[0],vec[1],vec[2]}),mp[val*3].pb(vec[0]);
        else n--,res.pb({vec[0],vec[1]}),mp[val*2].pb(vec[0]);
    }
    cout<<"Yes"<<endl;
    for(auto p:res){
        cout<<p.size()<<" ";
        for(int x:p) cout<<x<<" ";
        cout<<endl;
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int t=1;
    cin>>t;
    while(t--) solve();
    return 0;
}
/*
Samples
input:

output:

THINGS TODO:
检查freopen，尤其是后缀名
检查空间
检查调试语句是否全部注释
*/
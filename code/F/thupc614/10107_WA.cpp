#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
typedef long long ll;
int T,n,tot;
ll a[N];
struct Op{int t,a,b,c;}ans[N];
map<ll,vector<int>>mp;
void solve(){
    mp.clear();
    vector<ll>key;
    tot=0;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        mp[a[i]].push_back(i);
    }
    sort(a+1,a+n+1);
    int len=unique(a+1,a+n+1)-a-1;
    for(int i=1;i<=len;i++)key.push_back(a[i]);
    int res=n;
    for(int idx=0;idx<key.size();++idx){
        ll v=key[idx];
        vector<int>&b=mp[v];
        int c=b.size();
        if(c==1){
            if(res==1)break;
            cout<<"NO\n";
            return;
        }
        res-=c;
        auto f1=mp.find(2*v),f2=mp.find(3*v);
        int c2=(f1==mp.end())?0:f1->second.size();
        int c3=(f2==mp.end())?0:f2->second.size();
        int x=c/2,y;
        while((c-2*x)%3!=0)x--;
        int fx=-1;
        for(int k=0;k<3;++k){
            if(x<0)break;
            y=(c-2*x)/3;
            int nres=res+x+y;
            if(nres==1||(c2+x!=1&&c3+y!=1)){
                fx=x;
                break;
            }
            x-=3;
        }
        if(fx==-1){
            cout<<"NO\n";
            return;
        }
        y=(c-2*fx)/3;
        res+=fx+y;
        while(fx--){
            int ub=b.back();b.pop_back();
            int wb=b.back();b.pop_back();
            ans[tot++]={2,ub,wb,0};
            if(mp[2*v].empty())key.push_back(2*v);
            mp[2*v].push_back(min(ub,wb));
        }
        while(y--){
            int ub=b.back();b.pop_back();
            int wb=b.back();b.pop_back();
            int kb=b.back();b.pop_back();
            ans[tot++]={3,ub,wb,kb};
            if(mp[3*v].empty())key.push_back(3*v);
            mp[3*v].push_back(min({ub,wb,kb}));
        }
    }
    cout<<"YES\n"<<tot<<"\n";
    for(int i=0;i<tot;i++){
        if(ans[i].t==2) cout<<"2 "<<ans[i].a<<" "<<ans[i].b<<'\n';
        else cout<<"3 "<<ans[i].a<<" "<<ans[i].b<<" "<<ans[i].c<<'\n';
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>T;
    while(T--)solve();
    return 0;
}
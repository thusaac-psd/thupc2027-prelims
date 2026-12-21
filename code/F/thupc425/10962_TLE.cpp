#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int long long
const int INF=1e6;
inline ll read(){
    ll w=0,f=1;
    char ch=getchar();
    while(ch<'0' || '9'<ch){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while('0'<=ch && ch<='9'){
        w=(w<<3)+(w<<1)+(ch^48);
        ch=getchar();
    }
    return w*f;
}
inline void write(ll x){
    if(x<0){
        putchar('-');
        x=-x;
    }
    if(x>=10) write(x/10);
    putchar(x%10+'0');
}
struct node{
    int d;
    vector<int> idx;
};
inline void solve(){
    int n=read();
    vector<ll> a(n+1);
    ll sum=0;
    for(int i=1;i<=n;i++) a[i]=read(),sum+=a[i];
    map<ll,priority_queue<int,vector<int>,greater<int>>> mp;
    for(int i=1;i<=n;i++) mp[a[i]].push(i);
    vector<node> ans;
    while(mp.size()>1 || (mp.size()==1 && mp.begin()->second.size()>1)){
        auto it=mp.begin();
        ll v=it->first;
        auto& q=it->second;
        int c=q.size();
        if(c==1){
            puts("No");
            return;
        }
        vector<int> vec;
        while(!q.empty()){
            vec.push_back(q.top());
            q.pop();
        }
        int ptr=0;
        int k2=mp.count(2*v)?mp[2*v].size():0;
        int k3=mp.count(3*v)?mp[3*v].size():0;
        ll x0,y0;
        if(c%3==0) x0=0,y0=c/3;
        else y0=((c%2==1)?1:0),x0=(c-3*y0)/2;
        auto isbad=[](ll n){
            return (n>1 && (n%2==1) && (n%3!=0));
        };
        ll bx=-1,by=-1,bc=1e18;
        for(ll t=-1000000;t<=1000000;t++){
            ll x=x0-3*t;
            ll y=y0+2*t;
            if (x<0||y<0) continue;
            ll n2=k2+x;
            ll n3=k3+y;
            ll cost=y;
            if(isbad(n2)) cost+=INF;
            else if(n2==1) cost+=1;
            if(isbad(n3)) cost+=INF;
            else if(n3==1) cost+=1;
            if(cost<bc){
                bc=cost;
                bx=x;by=y;
            }
        }
        if(bx==-1){
            bx=x0,by=y0;
        }
        ll x=bx,y=by;
        for(int i=1;i<=x;i++){
            ans.push_back({2,{vec[ptr],vec[ptr+1]}});
            mp[2*v].push(vec[ptr]);
            ptr+=2;
        }
        for(int i=1;i<=y;i++){
            ans.push_back({3,{vec[ptr],vec[ptr+1],vec[ptr+2]}});
            mp[3*v].push(vec[ptr]);
            ptr+=3;
        }
        mp.erase(it);
    }
    if(mp.size()==1 && mp.begin()->second.size()==1){
        puts("Yes");
        write(ans.size());putchar('\n');
        for(auto now:ans){
            write(now.d);
            for(auto to:now.idx) putchar(' '),write(to);
            putchar('\n');
        }
    }else puts("No");
}
signed main(){
    cin.tie(0);cout.tie(0);
    int t=read();
    while(t--) solve();
    return 0;
}
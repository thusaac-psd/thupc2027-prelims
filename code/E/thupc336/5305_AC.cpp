#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INT_MAX (int)(1e18)

int n;

inline int read(){
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9')x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    return x*f;
}

#define mid (l+r>>1)
#define pr pair<int,int>

vector<pr> ans;

void build(int l,int r,bool op){
    if(l==r) return;
    if(!op&&(l==mid)&&(mid+1==r)) return;
    if(op&&(l==mid-1)&&(mid==r)) return;
    if(((mid-l+1)&1)&&((r-mid)&1)){
        ans.push_back({(l+mid>>1),(mid+1+r>>1)});
        build(l,mid,1),build(mid+1,r,0);
    }else if(op){
        ans.push_back({(l+mid-1>>1)+1,(mid+r>>1)});
        build(l,mid-1,0),build(mid,r,0);
    }else{
        ans.push_back({(l+mid>>1)+1,(mid+1+r>>1)});
        build(l,mid,0),build(mid+1,r,0);
    }
}

signed main(){
    n=read();
    // ans.push_back({1,(1+n>>1)});
    // build(1,n,0);
    // cout<<ans.size()<<"\n";
    // for(pr i:ans) cout<<i.first<<" "<<i.second<<"\n";
    bool flag=false;
    if(n&1) flag=true,n--;
    for(int i=2;i<=n/2;i++) ans.push_back({i,n-i+1});
    ans.push_back({n/2+1,n});
    if(flag) ans.push_back({n+1,n+1});
    cout<<ans.size()<<endl;
    for(pr i:ans) cout<<i.first<<" "<<i.second<<endl;
    string s;cin>>s;
    if(flag&&s[ans.size()-1]=='1'){cout<<n+1<<endl;return 0;}
    int val=1;
    for(int i=2;i<=n/2;i++) if(s[i-2]=='1') val=i;
    if(s[n/2+1-2]=='1') val=n-val+1;
    cout<<val<<endl;
    return 0;
}
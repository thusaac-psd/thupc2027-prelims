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

void build(int l,int r){
    if(l>=r-1) return;
    ans.push_back({(l+mid>>1)+1,(mid+1+r>>1)});
    build(l,mid),build(mid+1,r);
}

signed main(){
    n=read();
    ans.push_back({1,(1+n>>1)});
    build(1,n);
    cout<<ans.size()<<"\n";
    for(pr i:ans) cout<<i.first<<" "<<i.second<<"\n";
    return 0;
}
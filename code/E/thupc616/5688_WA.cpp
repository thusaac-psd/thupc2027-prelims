#include<bits/stdc++.h>
#define N ((int)()+10)
using namespace std;
using ll=long long;
int n;
vector<pair<int,int>> vec;
void dfs(int l,int r,int mid){
    if(r-l<=1)return;
    int lmid=(l+mid+1)/2,rmid=(mid+r+1)/2;
    vec.push_back({lmid,rmid});
    dfs(l,mid,lmid-1);
    dfs(mid+1,r,rmid);
}
signed main(){
    scanf("%d",&n);
    vec.push_back({1,(n+1)/2});
    dfs(1,n,(n+1)/2);
    printf("%d\n",(int)vec.size());
    for(auto [l,r]:vec)printf("%d %d\n",l,r);
    fflush(stdout);
    int L=1,R=n;
    for(auto [l,r]:vec){
        int o;
        scanf("%1d",&o);
        l=max(l,L),r=min(r,R);
        if(l>R||r<L)continue;
        if(o==1)L=l,R=r;
        else{
            if(l==L)L=r+1;
            else R=l-1;
        }
    }
    printf("%d",L);
}
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> pll;
ll a[3],b[3],c[3],d[3];
map<pll,int> mp;
void work(){
    mp.clear();
    for(int i=0;i<3;i++) scanf("%lld",&a[i]),scanf("%lld",&b[i]);
    for(int i=0;i<3;i++)
        for(int j=i+1;j<3;j++){
            pll p={a[j]-a[i],b[j]-b[i]};
            if(p.first<0) p.first=-p.first,p.second=-p.second;
            if(p.first==0&&p.second<0) p.second=-p.second;
            mp[p]++;
        }
    for(int i=0;i<3;i++) scanf("%lld",&c[i]),scanf("%lld",&d[i]);
    for(int i=0;i<3;i++)
        for(int j=i+1;j<3;j++){
            pll p={c[j]-c[i],d[j]-d[i]};
            if(p.first<0) p.first=-p.first,p.second=-p.second;
            if(p.first==0&&p.second<0) p.second=-p.second;
            mp[p]--;
        }
    for(auto [x,y]:mp)
        if(y){
            printf("No\n");
            return;
        }
    for(int i=0;i<3;i++){
        // printf("Node %d\n",i);
        vector<pll> lis;
        for(int j=0;j<3;j++){
            if(i==j) continue;
            // printf("%lld %lld\n",a[j]-a[i],b[j]-b[i]);
            lis.emplace_back(a[j]-a[i],b[j]-b[i]);
        }
        pll tmp=lis[0];
        lis[0].first+=lis[1].first;
        lis[0].second+=lis[1].second;
        lis[1].first*=2; lis[1].second*=2;
        lis[1].first-=tmp.first;
        lis[1].second-=tmp.second;
        // printf("%lld %lld %lld %lld\n",lis[0].first,lis[0].second,lis[1].first,lis[1].second);
        ll x,y;
        {
            ll f[3]={lis[0].first,lis[1].first,c[i]-a[i]},g[3]={lis[0].second,lis[1].second,d[i]-b[i]};
            // printf("%lld %lld %lld | %lld %lld %lld\n",f[0],f[1],f[2],g[0],g[1],g[2]);
            ll mulf=lis[0].second,mulg=lis[0].first;
            for(int j=0;j<3;j++)
                f[j]*=mulf,g[j]*=mulg;
            // printf("%lld %lld %lld | %lld %lld %lld\n",f[0],f[1],f[2],g[0],g[1],g[2]);
            ll dx=g[1]-f[1],dy=g[2]-f[2];
            // printf("A %lld %lld\n",dx,dy);
            if(dx==0&&dy){
                printf("No\n");
                return;
            }
            if(dx&&dy%dx){
                printf("No\n");
                return;
            }
            x=dx?dy/dx:LLONG_MAX;
        }
        {
            ll f[3]={lis[0].first,lis[1].first,c[i]-a[i]},g[3]={lis[0].second,lis[1].second,d[i]-b[i]};
            // printf("%lld %lld %lld | %lld %lld %lld\n",f[0],f[1],f[2],g[0],g[1],g[2]);
            ll mulf=lis[1].second,mulg=lis[1].first;
            for(int j=0;j<3;j++)
                f[j]*=mulf,g[j]*=mulg;
            // printf("%lld %lld %lld | %lld %lld %lld\n",f[0],f[1],f[2],g[0],g[1],g[2]);
            ll dx=g[0]-f[0],dy=g[2]-f[2];
            // printf("B %lld %lld\n",dx,dy);
            if(dx==0&&dy){
                printf("No\n");
                return;
            }
            if(dx&&dy%dx){
                printf("No\n");
                return;
            }
            y=dx?dy/dx:LLONG_MAX;
        }
        // printf("%lld %lld\n",x,y);
        // if(x!=LLONG_MAX&&y!=LLONG_MAX&&(x+y)%2){
        //     printf("No\n");
        //     return;
        // }
    }
    printf("Yes\n");
}
int main(){
    int t; scanf("%d",&t);
    while(t--) work();
    return 0;
}
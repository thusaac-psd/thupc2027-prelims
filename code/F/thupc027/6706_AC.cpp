#include<bits/stdc++.h>
#define ll long long
#define N 200005
using namespace std;
struct poly{ll opt,x,y,z;}sta[N];
vector<ll> op[65][45],emp;
ll T,n,i,j,a[N],sum,top,go[N];
int main(){
    scanf("%lld",&T);
    while(T--){
        scanf("%lld",&n),sum=0,top=0;
        for(i=1;i<=n;i++) scanf("%lld",&a[i]),sum+=a[i];
        bool type=1;
        for(i=1;i<=n;i++){
            type&=(sum%a[i]==0);
            if(!type) break;
            ll temp=sum/a[i];
            ll c0=0,c1=0;
            while(temp%2==0) c0++,temp/=2;
            while(temp%3==0) c1++,temp/=3;
            type&=(temp==1);
            if(!type) break;
            op[c0][c1].push_back(i);
        }
        if(!type){
            printf("No\n");
        }
        else{
            for(i=40;i>0;i--){
                bool ins=0;
                for(j=0;j<=60;j++) ins|=(op[j][i].size()>=1);
                if(!ins) continue;
                ll las=0;
                for(j=0;j<=60;j++){
                    las*=2;
                    if(las>=op[j][i].size()) go[j]=las,las-=op[j][i].size();
                    else{
                        go[j]=las,las=0;
                        if((op[j][i].size()-go[j])%3==1) las=2;
                        else if((op[j][i].size()-go[j])%3==2) las=1;
                    } 
                }
                type&=(las==0);
                if(!type) break;
                for(j=60;j>=0;j--){
                    while(go[j]){
                        ll u=op[j][i].back();
                        op[j][i].pop_back();
                        ll v=op[j][i].back();
                        op[j][i].pop_back(),op[j-1][i].push_back(min(u,v));
                        sta[++top]=(poly){2,u,v},go[j]-=2;
                    }
                    assert(op[j][i].size()%3==0);
                    while(op[j][i].size()){
                        ll u=op[j][i].back();
                        op[j][i].pop_back();
                        ll v=op[j][i].back();
                        op[j][i].pop_back();
                        ll w=op[j][i].back();
                        op[j][i].pop_back();
                        sta[++top]=(poly){3,u,v,w};
                        op[j][i-1].push_back(min(min(u,v),w));
                    }
                }
            }
            if(type){
                for(i=60;i>0;i--){
                    while(op[i][0].size()){
                        ll u=op[i][0].back();
                        op[i][0].pop_back();
                        ll v=op[i][0].back();
                        op[i][0].pop_back();
                        sta[++top]=(poly){2,u,v};
                        op[i-1][0].push_back(min(u,v));
                    }
                }
            }
            if(!type) printf("No\n");
            else{
                printf("Yes\n");
                printf("%lld\n",top);
                for(i=1;i<=top;i++){
                    if(sta[i].opt==2) printf("%lld %lld %lld\n",sta[i].opt,sta[i].x,sta[i].y);
                    else printf("%lld %lld %lld %lld\n",sta[i].opt,sta[i].x,sta[i].y,sta[i].z);
                }
            }
        }
        for(i=0;i<65;i++) for(j=0;j<45;j++) op[i][j]=emp;
    }
    return 0;
}
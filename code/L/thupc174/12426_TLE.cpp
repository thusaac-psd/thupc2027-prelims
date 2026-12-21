#include<bits/stdc++.h>
#define ll long long
#define db double
#define pii pair<ll,ll>
using namespace std;
const ll mx=2e5+5;
ll dp[mx],ls[mx],rs[mx],n,a[mx],ca[mx],cnt;
inline bool ck(ll x,ll y){
    if(y%x)return false;
    y/=x;
    while(y%2==0)y/=2;
    while(y%3==0)y/=3;
    return (y==1);
}
inline void init(){
    ll now=1;
    for(int i=1;i<=60;i++){
        ll noww=1;
        for(int j=1;j<=60;j++){
            if(now*noww>1e18)break;
            ca[++cnt]=now*noww;
            noww*=3;
        }
        now=now*2;
        if(now>1e18)break;
    }
    sort(ca+1,ca+cnt+1);
    for(int i=1;i<=cnt;i++){
        ll b=lower_bound(ca+1,ca+cnt+1,2*ca[i])-ca;
        ls[b]=i;
        b=lower_bound(ca+1,ca+cnt+1,3*ca[i])-ca;
        rs[b]=i;
    }
    return ;
}
vector<ll>sz[mx];
vector<vector<ll> >ans;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    init();
    while(T--){
        cin>>n;
        ans.clear();
        for(int i=1;i<=cnt;i++)sz[i].clear();
        ll s=0,x,fl=0;
        for(int i=1;i<=n;i++)cin>>a[i],s+=a[i];
        x=s;
        while(x%2==0)x/=2;
        while(x%3==0)x/=3;
        for(int i=1;i<=n;i++){
            if(!ck(x,a[i])){
                fl=1;break;
            }a[i]/=x;
            ll d=lower_bound(ca+1,ca+cnt+1,a[i])-ca;
            sz[d].push_back(i);
        }if(fl){cout<<"NO\n";continue;}
        s/=x;
        ll st=lower_bound(ca+1,ca+cnt+1,s)-ca;
        for(int i=1;i<st;i++){
            if(!sz[i].size())continue;
            for(int j=st;j>i;j--){
                if(ca[j]%ca[i]==0&&sz[j].size()==1&&ca[j]/ca[i]<=sz[i].size()&&ca[j]/ca[i]!=sz[i].size()-1){
                    ll l=sz[i].size()-1-(ca[j]/ca[i])+1,r=sz[i].size()-1,d=ca[j]/ca[i],f=1,cnt=0;
                    vector<ll>vv;
                    while(d%2==0){
                        d/=2;
                        for(int g=l;g<=r;g+=f){
                            vv.push_back(sz[i][g]);
                            cnt++;
                            if(cnt==2){
                                cnt=0;
                                ans.push_back(vv);
                                vv.clear();
                            }    
                        }f*=2;
                    }
                    while(d%3==0){
                        d/=3;
                        for(int g=l;g<=r;g+=f){
                            vv.push_back(sz[i][g]);
                            cnt++;
                            if(cnt==3){
                                cnt=0;
                                ans.push_back(vv);
                                vv.clear();
                            }
                        }f*=3;
                    }sz[j].push_back(sz[i][l]);
                    sort(sz[j].begin(),sz[j].end());
                    for(int u=1;u<=ca[j]/ca[i];u++)sz[i].pop_back();
                }
            }
            for(int j=st;j>i;j--){
                while(ca[j]%ca[i]==0&&ca[j]/ca[i]<=sz[i].size()&&ca[j]/ca[i]!=sz[i].size()-1&&sz[i].size()){
                    ll l=sz[i].size()-1-(ca[j]/ca[i])+1,r=sz[i].size()-1,d=ca[j]/ca[i],f=1,cnt=0;
                    vector<ll>vv;
                    while(d%2==0){
                        d/=2;
                        for(int g=l;g<=r;g+=f){
                            vv.push_back(sz[i][g]);
                            cnt++;
                            if(cnt==2){
                                cnt=0;
                                ans.push_back(vv);
                                vv.clear();
                            }    
                        }f*=2;
                    }
                    while(d%3==0){
                        d/=3;
                        for(int g=l;g<=r;g+=f){
                            vv.push_back(sz[i][g]);
                            cnt++;
                            if(cnt==3){
                                cnt=0;
                                ans.push_back(vv);
                                vv.clear();
                            }
                        }f*=3;
                    }sz[j].push_back(sz[i][l]);
                    sort(sz[j].begin(),sz[j].end());
                    for(int u=1;u<=ca[j]/ca[i];u++)sz[i].pop_back();
                }
            }
            if(sz[i].size()==1){break;}
            if(sz[i].size()%2){
                ll len=sz[i].size()-1;
                ans.push_back({sz[i][len-2],sz[i][len-1],sz[i][len]});
                ll p=lower_bound(ca+1,ca+cnt+1,ca[i]*3)-ca;
                sz[p].push_back(sz[i][len-2]);
                sz[i].pop_back();sz[i].pop_back();sz[i].pop_back();
                sort(sz[p].begin(),sz[p].end());
            }
            ll p=lower_bound(ca+1,ca+cnt+1,ca[i]*2)-ca;
            while(sz[i].size()){
                ll len=sz[i].size()-1;
                ans.push_back({sz[i][len-1],sz[i][len]});                
                sz[p].push_back(sz[i][len-1]);
                sz[i].pop_back();sz[i].pop_back();
            }sort(sz[p].begin(),sz[p].end());
        }
        if(sz[st].size()!=1){cout<<"NO\n";continue;}
        cout<<"YES\n";
        cout<<ans.size()<<"\n";
        for(vector<ll> g:ans){
            cout<<g.size()<<" ";
            sort(g.begin(),g.end());
            for(int i:g)cout<<i<<" ";
            cout<<"\n";
        }
    }
    return 0;
}
/*

*/
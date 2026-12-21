#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2000005;
int hd[N],to[2*N],nx[2*N],ec;
int a[N],p[N];
bool v[N];
int q[N];
inline void ae(int u,int v){
    to[ec]=v;
    nx[ec]=hd[u];
    hd[u]=ec++;
}
int fr(int x){
    while(p[x]!=x){
        p[x]=p[p[x]];
        x=p[x];
    }
    return x;
}
int main(){
    int T;
    cin>>T;
    while(T--){
        int n;
        cin>>n;
        for(int i=1;i<=n;++i)cin>>a[i];
        ec=0;
        for(int i=1;i<=n;++i)hd[i]=-1;
        for(int i=1;i<n;++i){
            int u,v;
            scanf("%d %d",&u,&v);
            ae(u,v);
            ae(v,u);
        }
        ll ans=0;
        for(int i=1;i<=n;++i)ans+=llabs((ll)a[i]);
        for(int i=1;i<=n;++i){
            for(int e=hd[i];e!=-1;e=nx[e]){
                int j=to[e];
                if(i<j&&a[i]!=0&&a[j]!=0&&((a[i]>0)==(a[j]>0))){
                    ans-=min(llabs((ll)a[i]),llabs((ll)a[j]));
                }
            }
        }
        for(int i=1;i<=n;++i)p[i]=i;
        for(int i=1;i<=n;++i){
            if(a[i]==0)continue;
            for(int e=hd[i];e!=-1;e=nx[e]){
                int j=to[e];
                if(a[j]!=0&&((a[i]>0)==(a[j]>0))){
                    int ri=fr(i);
                    int rj=fr(j);
                    if(ri!=rj)p[ri]=rj;
                }
            }
        }
        for(int i=1;i<=n;++i)v[i]=false;
        for(int i=1;i<=n;++i){
            if(a[i]==0&&!v[i]){
                int qh=0,qt=0;
                q[qt++]=i;
                v[i]=true;
                vector<int>pr,nr;
                while(qh<qt){
                    int x=q[qh++];
                    for(int e=hd[x];e!=-1;e=nx[e]){
                        int y=to[e];
                        if(a[y]==0){
                            if(!v[y]){
                                v[y]=true;
                                q[qt++]=y;
                            }
                        }else{
                            int r=fr(y);
                            if(a[y]>0)pr.push_back(r);
                            else nr.push_back(r);
                        }
                    }
                }
                sort(pr.begin(),pr.end());
                pr.erase(unique(pr.begin(),pr.end()),pr.end());
                sort(nr.begin(),nr.end());
                nr.erase(unique(nr.begin(),nr.end()),nr.end());
                int kp=(int)pr.size();
                int kn=(int)nr.size();
                if(kp>2)ans-=(kp-2);
                if(kn>2)ans-=(kn-2);
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}
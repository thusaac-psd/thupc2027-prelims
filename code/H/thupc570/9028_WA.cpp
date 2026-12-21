#include<bits/stdc++.h>
using namespace std;
const int N=3e6+10,mod=998244353;
typedef long long ll;
typedef pair<ll,ll> PII;
typedef array<ll,2> a2;
typedef array<ll,3> a3;
ll n,m,k;
ll a[N];
vector<ll> e[N];
ll ad[N],mns[N],bing[N];
ll ans,totmns;

void dfs(int x,int fa){
    ll addval[2]={0,0},mnsval[2]={0,0};
    ll mx1=-1,mx2=-1;
    for(auto j:e[x]){
        if(j==fa) continue;
        dfs(j,x);
        bing[x]+=bing[j];
        // cout<<x<<" "<<j<<" "<<ad[j]<<" "<<mns[j]<<endl;
        if(ad[j]>=addval[0]){
            addval[1]=addval[0];
            addval[0]=ad[j];
            mx1=j;
        }else if(ad[j]>=addval[1]){
            addval[1]=ad[j];
        }
        if(mns[j]>=mnsval[0]){
            mnsval[1]=mnsval[0];
            mnsval[0]=mns[j];
            mx2=j;
        }else if(mns[j]>=mnsval[1]){
            mnsval[1]=mns[j];
        }
    }
    a[x]+=addval[1];
    a[x]-=mnsval[1];
    ad[x]=addval[1];
    mns[x]=mnsval[1];
    // cout<<x<<" "<<mx1<<" "<<mx2<<"\n";
    
    for(auto j:e[x]){
        if(j==fa) continue;
        if(j==mx1) ad[j]-=addval[1];
        else ad[j]=0;
        if(j==mx2) mns[j]-=mnsval[1];
        else mns[j]=0;
    }
    ll dist=-a[x];
    // cout<<x<<" "<<dist<<" "<<mx1<<" "<<mx2<<endl;
    if(mx1==-1){
        if(dist>=0){
            ad[x]+=dist;
        }else{
            dist=-dist;
            mns[x]+=dist;
        }
    }else{
        
        // cout<<x<<" "<<mx1<<" "<<mx2<<endl;
        // assert(mx1!=-1);
        // assert(mx2!=-1);
        if(dist>=0){
            ad[x]+=dist;
            if(dist>=ad[mx1]){
                dist-=ad[mx1];
                ad[mx1]=0;
            }else{
                ad[mx1]-=dist;
                dist=0;
            }
            if(dist>=bing[x]){
                dist-=bing[x];
                totmns+=bing[x];
                bing[x]=0;
            }else{
                totmns+=dist;
                bing[x]-=dist;
                dist=0;
            }
        }else{
            // cout<<dist<<endl;
            dist=-dist;
            
            mns[x]+=dist;
            // ad[x]+=dist;
            if(dist>=mns[mx2]){
                dist-=mns[mx2];
                mns[mx2]=0;
            }else{
                mns[mx2]-=dist;
                dist=0;
            }
            if(dist>=bing[x]){
                dist-=bing[x];
                totmns+=bing[x];
                bing[x]=0;
            }else{
                totmns+=dist;
                bing[x]-=dist;
                dist=0;
            }
        }
        
        ll mn=min(ad[mx1],mns[mx2]);
        
        bing[x]+=mn;
    }
    // cout<<ad[x]<<" "<<mns[x]<<endl;
    // cout<<dist<<endl;
    
}

void __(){
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=0;i<=n;i++) e[i].clear();
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    for(int i=0;i<=n;i++){
        ad[i]=0;
        mns[i]=0;
        bing[i]=0;
    }
    dfs(1,-1);
    
    ans=-totmns;
    for(int i=1;i<=n;i++){
        // cout<<ad[i]<<" "<<mns[i]<<" "<<totmns<<"\n";
        ans+=ad[i];
        ans+=mns[i];

    }
    cout<<ans<<"\n";
}


int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int _=1;
    cin>>_;
    while(_--){
        // cout<<"----"<<_<<endl;
        __();
    }
}

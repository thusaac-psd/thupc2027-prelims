#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
int t;
const int N=2000010;
int n;
long long w[N];
long long sum=0;
vector<int>ver[N];
int v[N];
void dfs(int x){
    v[x]=1;
    long long max1=0,max2=0,min1=0,min2=0;
    for(auto y:ver[x]){
        if(v[y])continue;
        if(w[y]==0){

        }
        else if(w[y]<0){
            if(w[y]<=min1)min2=min1,min1=w[y];
            else if(w[y]<min2)min2=w[y];
        }
        else{
            if(w[y]>=max1)max2=max1,max1=w[y];
            else if(w[y]>max2)max2=w[y];
        }
        dfs(y);
    }
    sum+=max1-min1;
    w[x]-=max2;
    w[x]-=min2;
    if(w[x]>0){
        long long d=max1-max2;
        w[x]=max(w[x]-d,0ll);
    }
    if(w[x]<0){
        long long d=min2-min1;
        w[x]=min(w[x]+d,0ll);
    }
}
void qk(){
    sum=0;
    for(int i=1;i<=n;i++){
        v[i]=0;
        ver[i].clear();
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)cin>>w[i];
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        ver[x].push_back(y);
        ver[y].push_back(x);
    }
    dfs(1);
    sum+=(w[1]>0?w[1]:-w[1]);
    cout<<sum<<"\n";
    qk();
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>t;
    while(t--)solve();
    return 0;
}
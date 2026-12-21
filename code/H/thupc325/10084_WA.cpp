#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
int t;
const int N=2000010;
int n;
long long w[N];
long long jia[N],jian[N],jia1[N],jian1[N];
long long sum=0;
vector<int>ver[N];
int v[N];
void dfs(int x){
    v[x]=1;
    jia[x]=jian[x]=0;
    jia1[x]=jian1[x]=0;
    if(!(int)ver[x].size()){
        if(w[x]<0) {
            jian1[x] = jian[x] =-w[x];
        }
        if(w[x]>0){
            jia[x]=jia1[x]=w[x];
        }
        return;
    }
    long long min1=0,min2=0,max1=0,max2=0;
    for(auto y:ver[x]){
        if(v[y])continue;
        dfs(y);
        jia[x]+=jia[y]-jia1[y];
        jian[x]+=jian[y]-jian1[y];
        if(jia1[y]>=max1)max2=max1,max1=jia1[y];
        else if(jia1[y]>max2)max2=jia1[y];
        if(jian1[y]>=min1)min2=min1,min1=jian1[y];
        else if(jian1[y]>min2)min2=jian1[y];
    }
    jia[x]+=max1,jian[x]+=min1;
    w[x]+=max2;
    w[x]-=min2;
    jia1[x]=max2;
    jian1[x]=min2;
    long long dx=max1-max2,dn=min1-min2;
    if(w[x]>0){
        if(w[x]>dn){
            jian1[x]+=dn;
            w[x]-=dn;
            jian1[x]+=w[x];
            jian[x]+=w[x];
        }
        else{
            jian1[x]+=w[x];
            dn-=w[x];
            dn=min(dx,dn);
            jian1[x]+=dn;
            jia1[x]+=dn;
        }
    }
    else{
        w[x]=-w[x];
        if(w[x]>dx){
            jia1[x]+=dx;
            w[x]-=dx;
            jia1[x]+=w[x];
            jia[x]+=w[x];
        }
        else{
            jia1[x]+=w[x];
            dx-=w[x];
            dx=min(dx,dn);
            jian1[x]+=dx;
            jia1[x]+=dx;
        }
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
//    for(int i=1;i<=n;i++){
//        cout<<i<<" "<<jia[i]<<" "<<jia1[i]<<" "<<jian[i]<<" "<<jian1[i]<<endl;
//    }
    cout<<jia[1]+jian[1]<<"\n";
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
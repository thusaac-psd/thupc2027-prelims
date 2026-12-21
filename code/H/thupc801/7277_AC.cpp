#include <bits/stdc++.h>
using namespace std;
using ll=long long;
#define endl "\n"
const int MAX=2000005;
int a[MAX];
int head[MAX],nxt[2*MAX],to[2*MAX],cnt;
int p[MAX];
int ord[MAX];
ll arr1[MAX],arr2[MAX];
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t;
    cin>>t;
    while(t--){
        int n;
        cin >> n;
        for(int i=1;i<=n;++i){
            cin >> a[i];
            head[i]=0;
        }
        cnt=0;
        for(int i=1;i<n;++i){
            int u,v;
            cin >> u>>v;
            to[++cnt]=v;
            nxt[cnt]=head[u];
            head[u]=cnt;
            to[++cnt]=u;
            nxt[cnt]=head[v];
            head[v]=cnt;
        }
        int qh=0,qt=0;
        ord[qt++]=1;
        p[1]=0;
        while(qh<qt){
            int v=ord[qh++];
            for(int i=head[v];i;i=nxt[i]){
                int u=to[i];
                if(u==p[v]){
                    continue;
                }
                p[u]=v;
                ord[qt++]=u;
            }
        }
        for(int i=n-1;i>=0;--i){
            int v=ord[i];
            ll l=(a[v]>0?a[v]:0);
            ll b1=l;
            ll b2=l;
            for(int i=head[v];i;i=nxt[i]){
                int u=to[i];
                if(u==p[v]){
                    continue;
                }
                ll num1=arr1[u];
                ll num2=arr2[u];
                if(num1<l){
                    num1=l;
                }
                if(num2<l){
                    num2=l;
                }
                if(num1>b1){
                    b2=b1;
                    b1=num1;
                }else if(num1>b2)
                    b2=num1;
                if(num2>b1){
                    b2=b1;
                    b1=num2;
                }else if(num2>b2)
                    b2=num2;
                //我真何意味了
            }
            ll ap=((v==1)?0:a[p[v]]);
            ll d=ap-a[v];
            arr1[v]=b1+(d>0?d:0);
            arr2[v]=b2+(d<0?d:0);
        }
        cout << max(0LL,arr1[1])+max(0LL,arr2[1]) << endl;
    }
    return 0;
}
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=3e5+5;
int a[N],eu[N],ev[N];
pair<int,int> e[N*3];
signed main(){
    int T;
    cin>>T;
    while(T--){
        int n;
        cin>>n;
        for(int i=0;i<n;i++){
            cin>>a[i];
        }
        for(int i=0;i<n-1;i++){
            int u,v;
            cin>>u>>v;
            --u;
            --v;
            eu[i]=u;
            ev[i]=v;
        }
        int ec=0;
        for(int i=0;i<n;i++) e[ec++]={a[i],2};
        for(int i=0;i<n-1;i++){
            int lo=min(a[eu[i]],a[ev[i]]);
            int hi=max(a[eu[i]],a[ev[i]]);
            e[ec++]={lo,-1};
            e[ec++]={hi,-1};
        }
        e[ec++]={0,2};
        sort(e,e+ec);
        int s=-n+(n-1)-1;
        int c0=e[0].first-1;
        int cur=0;
        for(int i=0;i<n;i++){
            cur+=llabs(a[i]-c0);
        }
        for(int i=0;i<n-1;i++){
            int lo=min(a[eu[i]],a[ev[i]]);
            cur-=(lo-c0);
        }
        cur+=llabs(c0);
        int ans=cur;
        int curc=c0;
        int i=0;
        while(i<ec){
            int pos=e[i].first;
            cur+=s*(pos-curc);
            curc=pos;
            if(cur<ans) ans=cur;
            while(i<ec&&e[i].first==pos){
                s+=e[i].second;
                ++i;
            }
        }
        cout<<ans<<endl;
    }
}

#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
    int T;
    cin>>T;
    while(T--){
        int n;
        cin>>n;
        vector<int>a(105,0);
        vector<int>vis(105,-1);
        int sum=0,ans1=0,ans2=0;
        for(int i=1;i<=n;i++){
            int t;
            char ch;
            string s;
            cin>>t>>ch>>s;
            int idx=ch-'A'+1;
            if(s=="WA"){
                sum++;
                if(vis[idx]==-1){
                    a[idx]++;
                }
            }
            else if(s=="AC"){
                if(vis[idx]==-1){
                    vis[idx]=t;
                    ans1+=t+a[idx]*20;
                    ans2+=t+sum*20;
                }
            }
        }
        cout<<ans1<<' '<<ans2<<"\n";
    }
    return 0;
}

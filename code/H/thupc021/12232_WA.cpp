#include<bits/stdc++.h>
using namespace std;
const int inf=-(1LL<<60);
int n;
int a[200005];
int fa[200005];
int ord[200005];
int cnt;
int dp[200005][6];
vector<int> e[200005];
int main(){
    int T;
    cin>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            e[i].clear();
            fa[i]=0;
        }
        for(int i=1;i<n;i++){
            int u,it;
            cin>>u>>it;
            e[u].push_back(it);
            e[it].push_back(u);
        }
        memset(ord,0,sizeof ord);
        cnt=1;
        fa[1]=0;
        stack<int> st;
        st.push(1);
        while(st.size()){
            int u=st.top();
            st.pop();
            ord[u]=cnt;
            cnt++;
            for(auto it:e[u]){
                if(ord[it]==0){
                    st.push(it);
                }
            }
        }
        for(int i=n;i>=1;i--){
            int u=ord[i];
            int nndp[4][4];
            int ndp[4][4];
            for(int cnt1=0;cnt1<=3;cnt1++){
                for(int cnt2=0;cnt2<=3;cnt2++){
                    nndp[cnt1][cnt2]=inf;
                }
            }
            nndp[0][0]=0;
            for(auto it:e[u]){
                if(it==fa[u]){
                    continue;
                }
                int s0=dp[it][0];
                int s1=dp[it][1];
                int s2=dp[it][2];
                int s3=dp[it][3];
                int s4=dp[it][4];
                int s5=dp[it][5];
                int v00=s2;
                int v01=max(s0,s1);
                int v10=max(s4,s5);
                int v11=s3;
                for(int cnt1=0;cnt1<=3;cnt1++){
                    for(int cnt2=0;cnt2<=3;cnt2++){
                        ndp[cnt1][cnt2]=inf;
                    }
                }
                for(int cnt1=0;cnt1<=3;cnt1++){
                    for(int cnt2=0;cnt2<=3;cnt2++){
                        if(nndp[cnt1][cnt2]==inf){
                            continue;
                        }
                        int ncnt1=min(3,cnt1+1);
                        int ncnt2=min(3,cnt2+1);
                        ndp[cnt1][cnt2]=max(ndp[cnt1][cnt2],nndp[cnt1][cnt2]+v00);
                        ndp[cnt1][ncnt2]=max(ndp[cnt1][ncnt2],nndp[cnt1][cnt2]+v01);
                        ndp[ncnt1][cnt2]=max(ndp[ncnt1][cnt2],nndp[cnt1][cnt2]+v10);
                        ndp[ncnt1][ncnt2]=max(ndp[ncnt1][ncnt2],nndp[cnt1][cnt2]+v11);
                    }
                }
                for(int cnt1=0;cnt1<=3;cnt1++){
                    for(int cnt2=0;cnt2<=3;cnt2++){
                        nndp[cnt1][cnt2]=ndp[cnt1][cnt2];
                    }
                }
            }
            dp[u][0]=nndp[0][0]-a[u];
            dp[u][1]=max(nndp[1][0]-a[u],nndp[0][1]);
            dp[u][3]=max(nndp[2][0]-a[u],max(nndp[1][1],nndp[0][2]+a[u]));
            dp[u][2]=nndp[0][0];
            dp[u][4]=max(nndp[1][0],nndp[0][1]+a[u]);
            dp[u][5]=nndp[0][0]+a[u];
        }
        int ans=inf;
        for(int i=0;i<6;i++){
            ans=max(ans,dp[1][i]);
        }
        cout<<ans<<"\n";
    }
    return 0;
}
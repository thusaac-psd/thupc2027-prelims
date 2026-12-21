#include<bits/stdc++.h>
using namespace std;
int Tc;
typedef long long ll;
int n;
ll val[65][65],sum[65][65],cnt[65][65];
ll cur[65][65],ku[65][65],kr[65][65];
ll a[200005];
int l2,l3;
vector<int>vid[65][65];
ll pre[65];
ll cdiv(ll x,ll y){
    return (x+y-1)/y;
}
bool solve(){
    ll S=0;
    for(int i=1;i<=n;i++)S+=a[i];
    l2=0,l3=0;
    ll tmp=S;
    // printf("tmp=%lld\n",tmp);
    while(tmp%2==0){
        tmp/=2;
        l2++;
    }
    while(tmp%3==0){
        tmp/=3;
        l3++;
    }
    // printf("l2=%d, l3=%d\n",l2,l3);
    val[0][0]=tmp;
    int totc=0;
    for(int i=0;i<=l2;i++)for(int j=0;j<=l3;j++){
        cur[i][j]=ku[i][j]=kr[i][j]=0;
        if(i>0)val[i][j]=2*val[i-1][j];
        else if(j>0)val[i][j]=3*val[i][j-1];
        // printf("val[%d][%d]=%d\n",i,j,val[i][j]);
        vid[i][j].clear();
        for(int k=1;k<=n;k++)if(val[i][j]==a[k])vid[i][j].push_back(k);
        sum[i][j]=val[i][j]*vid[i][j].size();
        // if(i>0)sum[i][j]+=sum[i-1][j];
        // if(j>0)sum[i][j]+=sum[i][j-1];
        // if(i>0 && j>0)sum[i][j]-=sum[i-1][j-1];
        totc+=vid[i][j].size();
    }
        // for(int p2=0;p2<=l2;p2++){
        //     for(int p3=0;p3<=l3;p3++)printf("%d ",sum[p2][p3]);
        //     printf("\n");
        // }
    // printf("totc=%d\n",totc);
    if(totc<n)return false;
    cur[l2][l3]=S;
    for(int i=l2;i>=0;i--)for(int j=l3;j>=0;j--){
        if(cur[i][j]<sum[i][j])return false;
        cur[i][j]-=sum[i][j];
        ll mx=0;
        pre[0]=sum[i][0];
        for(int k=1;k<j;k++)pre[k]=pre[k-1]+sum[i][k];
        ll qwq=0;
        for(int k=j-1;k>=0;k--){
            qwq+=cur[i][k];
            mx=max(mx,pre[k]-qwq);
            // printf("pre=%lld, qwq=%lld\n",pre[k],qwq);
        }
        // printf("mx=%lld, val[i][j]=%lld\n",mx,val[i][j]);
        ll d=cdiv(mx,val[i][j]);
        // printf("i=%d, j=%d, d=%lld\n",i,j,d);
        if(d*val[i][j]>cur[i][j])return false;
        if(j)kr[i][j-1]+=d;
        if(i)ku[i-1][j]+=cur[i][j]/val[i][j]-d;
        if(j)cur[i][j-1]+=d*val[i][j];
        if(i)cur[i-1][j]+=cur[i][j]-d*val[i][j];
        cur[i][j]=0;
        // for(int p2=0;p2<=l2;p2++){
        //     for(int p3=0;p3<=l3;p3++)printf("%d ",cur[p2][p3]);
        //     printf("\n");
        // }
    }
    // for(int i=0;i<=l2;i++)for(int j=0;j<=l3;j++)assert(cur[i][j]==0);
    printf("Yes\n");
    vector<vector<int> >ans;
    for(int i=0;i<=l2;i++)for(int j=0;j<=l3;j++){
        while(kr[i][j]--){
            vector<int>tmp;
            tmp.push_back(vid[i][j].back());
            vid[i][j].pop_back();
            tmp.push_back(vid[i][j].back());
            vid[i][j].pop_back();
            tmp.push_back(vid[i][j].back());
            vid[i][j].pop_back();
            ans.push_back(tmp);
            vid[i][j+1].push_back(min({tmp[0],tmp[1],tmp[2]}));
        }
        while(ku[i][j]--){
            vector<int>tmp;
            tmp.push_back(vid[i][j].back());
            vid[i][j].pop_back();
            tmp.push_back(vid[i][j].back());
            vid[i][j].pop_back();
            ans.push_back(tmp);
            vid[i+1][j].push_back(min(tmp[0],tmp[1]));
        }
    }
    printf("%d\n",(int)ans.size());
    for(auto vec:ans){
        printf("%d ",(int)vec.size());
        for(int x:vec)printf("%d ",x);
        printf("\n");
    }
    return true;
}
int main(){
    scanf("%d",&Tc);
    while(Tc--){
        scanf("%d",&n);
        for(int i=1;i<=n;i++)scanf("%d",&a[i]);
        if(!solve())printf("No\n");
    }
    return 0;
}
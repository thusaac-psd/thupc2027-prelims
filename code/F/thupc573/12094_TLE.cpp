#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=200005;
int T,n,id1[N],id2[N],id3[N],cnt;
ll a[N],sum,b[N],tmp[N];
int dp[65][65],pos[65][65];
vector<int>v[65][65];
// struct trie{
//     int son[2];
//     int pos;
// }tr[N<<4];
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        sum=cnt=0;
        for(int i=1;i<=n;i++)scanf("%lld",a+i),sum+=a[i];
        bool fl=1;
        memset(dp,0,sizeof(dp));
        memset(v,0,sizeof(v));
        for(int i=1;i<=n;i++){
            if(sum%a[i]){fl=0;break;}
            b[i]=sum/a[i];
            int x=b[i],c2=0,c3=0;
            while(x%2==0)x>>=1,c2++;
            while(x%3==0)x/=3,c3++;
            dp[c2][c3]++;
            v[c2][c3].push_back(i);
            if(x>1){fl=0;break;}
        }
        if(!fl){puts("No");continue;}
        for(int s=120;s>=1;s--)
            for(int i=0;i<=s;i++){
                int j=s-i;
                if(i>60||j>60)continue;
                int l=dp[i][j];
                if(!l)continue;
 //               printf("%d %d %d\n",dp[i][j],i,j);
                if(l&1){
                    if(l==1)fl=0;
                    else{
                        for(int k=0;k<l-3;k+=2){
                            id3[++cnt]=0;
                            id1[cnt]=v[i][j][k];
                            id2[cnt]=v[i][j][k+1];
                            if(id1[cnt]>id2[cnt])swap(id1[cnt],id2[cnt]);
                            v[i-1][j].push_back(id1[cnt]);
                        }
                        id3[++cnt]=v[i][j][l-1];
                        id2[cnt]=v[i][j][l-2];
                        id1[cnt]=v[i][j][l-3];
                        if(id1[cnt]>id2[cnt])swap(id1[cnt],id2[cnt]);
                        if(id2[cnt]>id3[cnt])swap(id3[cnt],id2[cnt]);
                        if(id1[cnt]>id2[cnt])swap(id1[cnt],id2[cnt]);
                        dp[i-1][j]+=(dp[i][j]-3)/2;
                        dp[i][j-1]++;
                        v[i][j-1].push_back(id1[cnt]);
                    }
                }else{
                    for(int k=0;k<l;k+=2){
                        id3[++cnt]=0;
                        id1[cnt]=v[i][j][k];
                        id2[cnt]=v[i][j][k+1];
                        if(id1[cnt]>id2[cnt])swap(id1[cnt],id2[cnt]);
                        v[i-1][j].push_back(id1[cnt]);
                        dp[i-1][j]+=dp[i][j]/2;
                    }
                }
            }
        if(dp[0][0]){
            puts("Yes");
            for(int i=1;i<=cnt;i++){
                if(id3[i]){
                    printf("3 %d %d %d\n",id1[i],id2[i],id3[i]);
                }else printf("2 %d %d\n",id1[i],id2[i]);
            }
        }else puts("No");
    }
    return 0;
}
#include<bits/stdc++.h>
using namespace std;

#define int long long
const int maxl=2e5+10;
const int maxn=65;
int res[maxn][maxn],up[maxn][maxn],lft[maxn][maxn];
int arr[maxl];
int _2[maxl],_3[maxl];
vector<int> qwq[maxn][maxn];

int gcd(int a,int b){
    if(b==0) return a;
    else return gcd(b,a%b);
}
void solve(){
    memset(res,0,sizeof(res));
    int n;
    scanf("%lld",&n);
    int sum=0,mx2=0,mx3=0;
    int rgcd=0;
    for(int i=1;i<=n;i++){
        scanf("%lld",&arr[i]);
        rgcd=gcd(rgcd,arr[i]);
    }
    for(int i=1;i<=n;i++) arr[i]/=rgcd;
    for(int i=1;i<=n;i++){
        int p=arr[i],cnt2=0,cnt3=0;
        while(p%2==0) p/=2,cnt2++;
        while(p%3==0) p/=3,cnt3++;
        _2[i]=cnt2,_3[i]=cnt3;
        mx2=max(mx2,_2[i]),mx3=max(mx3,_3[i]);
        if(p!=1){
            printf("No\n");
            return;
        }
        sum+=arr[i];
        res[cnt2][cnt3]--;
    }
    int p=sum,cnt2=0,cnt3=0;
    while(p%2==0) p/=2,cnt2++;
    while(p%3==0) p/=3,cnt3++;
    if((mx2>cnt2)||(mx3>cnt3)||(p!=1)){
        printf("No\n");
        return;
    }
    memset(up,0,sizeof(up));
    memset(lft,0,sizeof(lft));
    int cnt=0;
    res[cnt2][cnt3]++;
    for(int i=cnt2;i>=0;i--){
        for(int j=0;j<cnt3;j++){
            if(res[i][j]<0){
                int f=(res[i][j]-2)/3;
                res[i][j]=res[i][j]+f*(-3);
                res[i][j+1]+=f;
                up[i][j]=(-f);
                cnt+=up[i][j];
            }
        }
        if(i){
            for(int j=0;j<=cnt3;j++){
                if(res[i][j]<0) continue;
                lft[i-1][j]=res[i][j];
                res[i-1][j]+=res[i][j]*2;
                res[i][j]=0;
                cnt+=lft[i-1][j];
            }
        }
    }
    for(int j=0;j<=cnt3;j++){
        if(res[0][j]!=0){
            printf("No\n");
            return;
        }
    }
    printf("Yes\n");
    printf("%lld\n",cnt);
    for(int i=0;i<=cnt2;i++) for(int j=0;j<=cnt3;j++) qwq[i][j].clear();
    for(int i=1;i<=n;i++){
        qwq[_2[i]][_3[i]].push_back(i);
    }
    for(int i=0;i<=cnt2;i++){
        for(int j=0;j<=cnt3;j++){
            sort(qwq[i][j].begin(),qwq[i][j].end());
            int id=0;
            while(up[i][j]){
                up[i][j]--;
                printf("3 %lld %lld %lld\n",qwq[i][j][id],qwq[i][j][id+1],qwq[i][j][id+2]);
                qwq[i][j+1].push_back(qwq[i][j][id]);
                id+=3;
            }
            while(lft[i][j]){
                lft[i][j]--;
                printf("2 %lld %lld\n",qwq[i][j][id],qwq[i][j][id+1]);
                qwq[i+1][j].push_back(qwq[i][j][id]);
                id+=2;
            }
        }
    }
    return;
}
signed main(){
    int T;
    scanf("%lld",&T);
    while(T--){
        solve();
    }
}
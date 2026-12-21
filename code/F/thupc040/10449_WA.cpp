#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=200100,M=110;
ll a[N],cnt[M][M],u[M][M],v[M][M];
vector<ll> b[M][M];
vector<vector<int>> ans;
void solve(){
    int n,m=100;
    scanf("%d",&n);
    for (int i=0;i<=m;i++){
        for (int j=0;j<=m;j++){
            cnt[i][j]=u[i][j]=v[i][j]=0;
            b[i][j].clear();
        }
    }
    ans.clear();
    for (int i=1;i<=n;i++) scanf("%lld",&a[i]);
    ll k=-1,sum=0;
    for (int i=1;i<=n;i++){
        ll x=a[i];
        int p,q; p=q=0;
        while (x%2==0){x/=2;p++;}
        while (x%3==0){x/=3;q++;}
        if (k==-1) k=x;
        else if (k!=x){
            printf("No\n");
            return;
        }
        sum+=a[i]/x;
        cnt[p][q]++;
        b[p][q].push_back(i);
    }
    int P,Q; P=Q=0;
    while (sum%2==0){sum/=2;P++;}
    while (sum%3==0){sum/=3;Q++;}
    if (sum!=1){
        printf("No\n");
        return;
    }
    for (int i=0;i<m;i++){
        for (int j=0;j<m;j++){
            if (cnt[i][j] and (i>P or j>Q)){
                printf("No\n");
                return;
            }
        }
    }
    for (int p=0;p<P;p++){
        ll t=0;
        for (int q=Q;q>=1;q--){
            ll x=cnt[p][q]+(p?u[p-1][q]:0);
            if (x>=t*3){
                u[p][q]=(x-t*3+1)/2;
                t=(x-t*3)%2;
            }
            else {
                u[p][q]=0;
                t=x-t*3;
            }
            v[p][q-1]=t;
        }
        ll x=cnt[p][0]+(p?u[p-1][0]:0);
        if (x<t*3 or (x-t*3)%2!=0){
            printf("No\n");
            return;
        }
        u[p][0]=(x-t*3)/2;
    }
    ll x=cnt[P][Q]+(P?u[P-1][Q]:0);
    if (x>1){
        printf("No\n");
        return;
    }
    ll t=1-x;
    v[P][Q-1]=t;
    for (int q=Q-1;q>=1;q--){
        ll x=cnt[P][q]+(P?u[P-1][q]:0);
        if (x>t*3){
            printf("No\n");
            return;
        }
        t=t*3-x;
        v[P][q-1]=t;
    }
    ll xx=cnt[P][0]+(P?u[P-1][0]:0);
    if (xx!=t*3){
        printf("No\n");
        return;
    }
    for (int p=0;p<=P;p++){
        for (int q=0;q<=Q;q++){
            if (p==P and q==Q) continue;
            while (u[p][q]--){
                int x=b[p][q].back(); b[p][q].pop_back();
                int y=b[p][q].back(); b[p][q].pop_back();
                if (x>y) swap(x,y);
                ans.push_back({x,y});
                b[p+1][q].push_back(x);
            }
            while (v[p][q]--){
                int x=b[p][q].back(); b[p][q].pop_back();
                int y=b[p][q].back(); b[p][q].pop_back();
                int z=b[p][q].back(); b[p][q].pop_back();
                if (x>y) swap(x,y);
                if (x>z) swap(x,z);
                if (y>z) swap(y,z);
                ans.push_back({x,y,z});
                b[p][q+1].push_back(x);
            }
        }
    }
    printf("Yes\n%d\n",(int)ans.size());
    for (auto i : ans){
        printf("%d ",(int)i.size());
        for (auto j : i) printf("%d ",j);
        printf("\n");
    }
    return;
}
int main(){
    int Tcs;
    scanf("%d",&Tcs);
    while (Tcs--){
        solve();
    }
    return 0;
}
/*
首先同除gcd，那么最后剩下的一定2^p 3^q

每次操作相当于要么p+1，要么q+1

前提是p，q 相同。

首先我们从最小的p，q 开始，这是没有后效性的

考虑可以尽量先2再3，首先每一个物品我都要采集到，同时由于3的要求更高，我尽量收集一些3再来

所以我们可以不断地进行调整，这样每个地方至多只有进行一次的3



考虑逆推，因为终点是确定的。

*/
#include<bits/stdc++.h>
#define N 200005
#define int long long 
using namespace std;
int n,a[N];
vector<int> t[105][105];
bool calc(int &x,int &y,int v){
    x = 0;
    y = 0;
    while(v%2==0){
        x++;
        v /=2;
    }
    while(v%3==0){
        y++;
        v/=3;
    }
    return v==1;
}
int ri[105][105],down[105][105];
void solve(){
    int sum = 0;
    int g = 0;
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        sum+=a[i];
        g = __gcd(a[i],g);
    }
    //cout<<g<<endl;
    sum /= g;
    int tx,ty,jin=0;
    if(!calc(tx,ty,sum)){
        puts("No");
        return ;
    }
    for(int i=0;i<=tx;i++){
        for(int j = 0;j<=ty;j++){
            t[i][j].clear();
            ri[i][j] = 0;
            down[i][j] = 0;
        }
    }
    for(int i=1;i<=n;i++){
        a[i] /= g;
        int x,y;
        if(!calc(x,y,a[i]) || x > tx || y > ty){
            puts("No");
            return ;
        }
        t[x][y].push_back(i);
    }
    for(int i = 0;i < tx;i++){
        for(int j = ty;j>=1;j--){ 
            int now = t[i][j].size() + (i == 0 ? 0:ri[i-1][j]);
            int need = 3*down[i][j] - now;
            if(need < 0){
                ri[i][j] = (abs(need) + 1)/2;
                down[i][j-1] = abs(need)%2;
            } 
            else{
                ri[i][j] = 0;
                down[i][j-1] = need;
            }
        }
        int now = t[i][0].size() + (i == 0 ? 0:ri[i-1][0]) - 3 * down[i][0];
        if(now < 0 || now %2==1){
            puts("No");
            return ;
        }
        ri[i][0] = (now>>1);
    }

    for(int i=0;i<ty;i++){
        int now = t[tx][i].size() + (tx==0 ? 0:ri[tx-1][i]) + jin;
        if(now%3 !=0){
            puts("No");
            return ;
        }
        ri[tx][i] = 0;
        down[tx][i] = now/3;
        jin = now/3;
    }
    if(t[tx][ty].size() + (tx==0 ? 0:ri[tx-1][ty]) + jin !=1){
        puts("No");
        return ;
    }
    int ans = 0;
    for(int i=0;i<=tx;i++){
        for(int j=0;j<=ty;j++){
            ans += ri[i][j];
            ans += down[i][j];
        }
    }
    puts("Yes");
    cout<<ans<<endl;
    for(int i=0;i<=tx;i++){
        for(int j = 0;j<=ty;j++){
            while(ri[i][j]){
                int a = t[i][j].back();
                t[i][j].pop_back();
                int b = t[i][j].back();
                t[i][j].pop_back();
                cout<<2<<' '<<a<<' '<<b<<endl;
                t[i+1][j].push_back(min(a,b));
                ri[i][j]--;
            }
            while(down[i][j]){
                int a = t[i][j].back();
                t[i][j].pop_back();
                int b = t[i][j].back();
                t[i][j].pop_back();
                int c = t[i][j].back();
                t[i][j].pop_back();
                cout<<3<<' '<<a<<' '<<b<<' '<<c<<endl;
                t[i][j+1].push_back(min(a,min(b,c)));
                down[i][j]--;
            }
        }
    }
    return ;
}
signed main(){
    int T;
    cin>>T;
    while(T--){
        solve();
    }


    return 0;
}

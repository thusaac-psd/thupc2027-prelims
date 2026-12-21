#include<stdio.h>
#include<algorithm>
#include<vector>
typedef long long ll;
void solve() {
    int n;
    scanf("%d",&n);
    std::vector<ll> val(n);
    ll sum{0};
    for(int i=0;i!=n;i++) {
        scanf("%lld",&val[i]);
        sum+=val[i];
    }
    ll base{sum};
    int pw2{0},pw3{0};
    while(base&1^1) {
        base>>=1,++pw2;
    }
    while(base%3==0) {
        base/=3,++pw3;
    }
    std::vector<std::vector<std::vector<int>>> dp;
    dp.resize(pw2+1);
    for(int i=0;i<=pw2;i++) {
        dp[i].resize(pw3+1);
    }
    for(int i=0;i!=n;i++) {
        if(val[i]%base!=0) {
            puts("No");
            return;
        }
        ll rval{val[i]/base};
        int x2{0},x3{0};
        while(rval&1^1) {
            rval>>=1,++x2;
        }
        while(rval%3==0) {
            rval/=3,++x3;
        }
        dp[x2][x3].emplace_back(i+1);
    }
    std::vector<std::tuple<int,int,int,int>> ans;
    auto exec3{[&](const int &x2,const int &x3)->void {
        int p1{dp[x2][x3].back()};
        dp[x2][x3].pop_back();
        int p2{dp[x2][x3].back()};
        dp[x2][x3].pop_back();
        int p3{dp[x2][x3].back()};
        dp[x2][x3].pop_back();
        if(p1>p2) std::swap(p1,p2);
        if(p2>p3) std::swap(p2,p3);
        if(p1>p2) std::swap(p1,p2);
        ans.emplace_back(3,p1,p2,p3);
        dp[x2][x3+1].emplace_back(p1);
    }};
    auto exec2{[&](const int &x2,const int &x3)->void {
        int p1{dp[x2][x3].back()};
        dp[x2][x3].pop_back();
        int p2{dp[x2][x3].back()};
        dp[x2][x3].pop_back();
        if(p1>p2) std::swap(p1,p2);
        ans.emplace_back(2,p1,p2,0);
        dp[x2+1][x3].emplace_back(p1);
    }};
    for(int i=0;i!=pw2;i++) {
        for(int j=pw3;j!=-1;j--) {
            if(dp[i][j].size()&1) {
                int req{1};
                for(int j2=j-1;j2!=-1&&req<=n;j2--) {
                    req*=3;
                    if(req<=dp[i][j2].size()) {
                        for(int k=1;k<=req/3;k++) {
                            exec3(i,j2);
                        }
                        for(int j3=j2+1;j3<=j-1;j3++) {
                            if(dp[i][j3].size()%3!=0) {
                                puts("No");
                                return;
                            }
                            while(dp[i][j3].size()!=0) {
                                exec3(i,j3);
                            }
                        }
                        req=0;
                        break;
                    }
                    req-=dp[i][j2].size();
                }
                if(req!=0) {
                    puts("No");
                    return;
                }
            }
        }
        for(int j=0;j<=pw3;j++) {
            if(dp[i][j].size()&1) {
                puts("No");
                return;
            }
            while(dp[i][j].size()!=0) {
                exec2(i,j);
            }
        }
    }
    for(int j=0;j!=pw3;j++) {
        if(dp[pw2][j].size()%3!=0) {
            puts("No");
            return;
        }
        while(dp[pw2][j].size()!=0) {
            exec3(pw2,j);
        }
    }
    puts("Yes");
    printf("%d\n",int(ans.size()));
    for(auto &[op,i,j,k]:ans) {
        if(op==2) {
            printf("2 %d %d\n",i,j);
        }
        else {
            printf("3 %d %d %d\n",i,j,k);
        }
    }
}
int main() {
    int t;
    scanf("%d",&t);
    while(t--) {
        solve();
    }
    return 0;
}
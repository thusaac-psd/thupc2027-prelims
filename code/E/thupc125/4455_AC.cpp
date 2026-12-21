#include<stdio.h>
#include<algorithm>
#include<vector>
#include<tuple>
char str[50005];
int main() {
    int n;
    scanf("%d",&n);
    std::vector<std::tuple<int,int>> qry;
    for(int i=1;i<=n>>1;i++) {
        qry.emplace_back(i,i+(n+1>>1)-1);
    }
    if(n>=3&&(n&1)) {
        qry.emplace_back(n+1>>1,n+1>>1);
    }
    printf("%d\n",int(qry.size()));
    for(auto &[l,r]:qry) {
        printf("%d %d\n",l,r);
    }
    fflush(stdout);
    scanf("%s",str);
    std::vector<int> sum(n+2);
    for(int i=0;i!=qry.size();i++) {
        if(str[i]=='0') {
            ++sum[1],--sum[n+1];
            --sum[std::get<0>(qry[i])];
            ++sum[std::get<1>(qry[i])+1];
        }
        else if(str[i]=='1') {
            ++sum[std::get<0>(qry[i])];
            --sum[std::get<1>(qry[i])+1];
        }
    }
    int p{0};
    for(int i=1;i<=n;i++) {
        sum[i+1]+=sum[i];
        if(sum[i]==qry.size()) {
            p=i;
        }
    }
    printf("%d\n",p);
    return 0;
}
#include<bits/stdc++.h>

using namespace std;
int n;
int a[200005],b[200005];
long long v[200005];
vector<int>bas[105][105];
struct lans{
    int a,b,c;
};
vector<lans>ans;
int sum=0;
void Solve(){
    scanf("%d",&n);
    long long ss=0;
    for(int i=1;i<=n;i++){
        scanf("%lld",&v[i]);
        a[i]=b[i]=0;ss+=v[i];
        while(v[i]%2==0)v[i]/=2,a[i]++;
        while(v[i]%3==0)v[i]/=3,b[i]++;
    }
    a[0]=b[0]=0;
    while(ss%2==0)ss/=2,a[0]++;
    while(ss%3==0)ss/=3,b[0]++;
    for(int i=1;i<=n;i++){
        if(v[i]!=v[1]){
            puts("No");
            return;
        }
    }
    sum=0;ans.clear();
    for(int i=0;i<=64;i++)
        for(int j=0;j<=40;j++)
            bas[i][j].clear();
    for(int i=1;i<=n;i++)bas[a[i]][b[i]].push_back(i);
    for(int i=0;i<=a[0]-1;i++){
        long long ned=0;
        for(int j=40;j>=0;j--){
            while(bas[i][j].size()>=2){
                int x=bas[i][j][bas[i][j].size()-1],y=bas[i][j][bas[i][j].size()-2];
                if(x>y)swap(x,y);
                sum++;ans.push_back({x,y,0});
                bas[i+1][j].push_back(x);
                bas[i][j].pop_back();bas[i][j].pop_back();
            }
            if(bas[i][j].size()==1){
                for(int k=j-1;k>=0;k--){
                    int l=k;
                    while(l<j&&bas[i][l].size()>=3){
                        int x=bas[i][l][bas[i][l].size()-1],y=bas[i][l][bas[i][l].size()-2],z=bas[i][l][bas[i][l].size()-3];
                        if(x>y)swap(x,y);
                        if(x>z)swap(x,z);
                        sum+=2;ans.push_back({x,y,z});
                        bas[i][l+1].push_back(x);
                        bas[i][l].pop_back();bas[i][l].pop_back();bas[i][l].pop_back();
                        l++;
                    }
                    if(l==j){
                        int x=bas[i][j][bas[i][j].size()-1],y=bas[i][j][bas[i][j].size()-2];
                        if(x>y)swap(x,y);
                        sum++;ans.push_back({x,y,0});
                        bas[i+1][j].push_back(x);
                        bas[i][j].pop_back();bas[i][j].pop_back();
                        break;
                    }
                    if(bas[i][k].size()>=3)k++;
                }
            }
        }
    }
    for(int j=0;j<=40;j++){
        int i=a[0],l=j;
        while(bas[i][l].size()>=3){
            int x=bas[i][l][bas[i][l].size()-1],y=bas[i][l][bas[i][l].size()-2],z=bas[i][l][bas[i][l].size()-3];
            if(x>y)swap(x,y);
            if(x>z)swap(x,z);
            sum+=2;ans.push_back({x,y,z});
            bas[i][l+1].push_back(x);
            bas[i][l].pop_back();bas[i][l].pop_back();bas[i][l].pop_back();
        }
    }
    if(sum==n-1){
        puts("Yes");
        printf("%d\n",ans.size());
        for(auto [x,y,z]:ans){
            if(z==0)printf("2 %d %d\n",x,y);
            else printf("3 %d %d %d\n",x,y,z);
        }
    }
    else puts("No");
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--)Solve();
    return 0;
}
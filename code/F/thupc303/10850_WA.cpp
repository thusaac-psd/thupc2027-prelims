#include<bits/stdc++.h>
#define int long long
#define rd (scanf("%lld",&_),_)
using namespace std;
int _,n,a[200050];
vector<int>v[70][70];
int gunmu(int a){
    while(a%2==0)a/=2;
    while(a%3==0)a/=3;
    return a;
}
vector<vector<int>>ans;
void m3(int i,int j){
    vector<int>u;
    for(int k=1;k<=3;k++)u.push_back(v[i][j].back()),v[i][j].pop_back();
    sort(u.begin(),u.end());
    ans.push_back({u[0],u[1],u[2]});
    v[i][j+1].push_back(u[0]);
}
void m2(int i,int j){
                    vector<int>u;
                for(int k=1;k<=2;k++)u.push_back(v[i][j].back()),v[i][j].pop_back();
                sort(u.begin(),u.end());
                ans.push_back({u[0],u[1]});
                v[i+1][j].push_back(u[0]);
}
void Main(){
    ans.clear();
    for(int i=0;i<65;i++)for(int j=0;j<65;j++)v[i][j].clear();
    n=rd;
    int ccb=0;
    for(int i=1;i<=n;i++)a[i]=rd;
    ccb=gunmu(a[1]);
    int s=0;
    for(int i=1;i<=n;i++){
        if(gunmu(a[i])!=ccb){
            printf("No\n");
            return;
        }
        int c2=0,c3=0;
        int x=a[i];
        while(x%2==0)x/=2,c2++;
        while(x%3==0)x/=3,c3++;
        a[i]/=ccb;
        s+=a[i];
        v[c2][c3].push_back(i);
    }
    if(gunmu(s)!=1){
        printf("No\n");
        return;
    }
    for(int i=0;i<65;i++){
        for(int j=0;j<40;j++){
            while(v[i][j].size()>=6){
                vector<int>u;
                for(int k=1;k<=6;k++)u.push_back(v[i][j].back()),v[i][j].pop_back();
                sort(u.begin(),u.end());
                ans.push_back({u[0],u[1],u[2]});
                ans.push_back({u[3],u[4],u[5]});
                ans.push_back({u[0],u[3]});
                v[i+1][j+1].push_back(u[0]);
            }
            if(v[i][j].size()==1&&s!=pow(2,i)*pow(3,j)){
                printf("No\n");
                return;
            }
            if(v[i][j].size()==5)m3(i,j),m2(i,j);
            else if(v[i][j].size()==4)m2(i,j),m2(i,j);
            else if(v[i][j].size()==3)m3(i,j);
            else if(v[i][j].size()==2)m2(i,j);
        }
    }
    printf("Yes\n%lld\n",ans.size());
    for(auto v:ans){
        printf("%lld ",v.size());
        for(int i:v)printf("%lld ",i);
        putchar('\n');
    }
}
signed main(){
    int t=rd;
    while(t--)Main();
}
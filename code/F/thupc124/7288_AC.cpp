#include<bits/stdc++.h>
using namespace std;
#define N 200004
#define ll long long
int k;ll a[N],sum;
int x[N],y[N],n,m;
ll calc(ll x,int &s,int &t){
    s=t=0;
    while(x%2==0)x/=2,++s;
    while(x%3==0)x/=3,++t;
    return x;
}
int cy[69][69],tg[69][69],s2[69][69],s3[69][69];
vector<int> v[69][69];
void MoLing_qwq(){
    scanf("%d",&k);
    sum=0;
    for(int i=1;i<=k;++i)scanf("%lld",&a[i]),sum+=a[i];
    sum=calc(sum,n,m);
    for(int i=1;i<=k;++i)a[i]=calc(a[i],x[i],y[i]);
    for(int i=1;i<=k;++i)if(a[i]!=sum){puts("No");return;}
    for(int i=1;i<=k;++i)if(x[i]>n||y[i]>m){puts("No");return;}
    for(int i=0;i<=n;++i)for(int j=0;j<=m;++j)cy[i][j]=tg[i][j]=s2[i][j]=s3[i][j]=0;
    //cerr<<"n = "<<n<<", m = "<<m<<endl;
    for(int i=1;i<=k;++i)++tg[x[i]][y[i]];//,cerr<<"x[i] = "<<x[i]<<", y[i] = "<<y[i]<<endl;
    ++cy[n][m];
    for(int i=n;i>=1;--i){
        for(int j=0;j<m;++j){
            if(cy[i][j]>=tg[i][j])continue;
            ll d=tg[i][j]-cy[i][j];
            d=(d+2)/3;
            s3[i][j+1]+=d,cy[i][j]+=3*d,cy[i][j+1]-=d;
            if(cy[i][j+1]<-0x66ccff){puts("No");return;}
        }
        if(cy[i][m]<tg[i][m]){puts("No");return;}
        for(int j=0;j<=m;++j){
            ll d=cy[i][j]-tg[i][j];
            s2[i][j]+=d,cy[i][j]-=d,cy[i-1][j]+=2*d;
            if(cy[i-1][j]>0x66ccff){puts("No");return;}
        }
    }
    for(int j=m;j>=1;--j){
        if(cy[0][j]<tg[0][j]){puts("No");return;}
        ll d=cy[0][j]-tg[0][j];
        s3[0][j]+=d,cy[0][j]-=d,cy[0][j-1]+=3*d;
        if(cy[0][j-1]>0x66ccff){puts("No");return;}
    }
    puts("Yes");
    for(int i=0;i<=n;++i)for(int j=0;j<=m;++j)v[i][j].clear();
    for(int i=1;i<=k;++i)v[x[i]][y[i]].push_back(i);
    int L=0;
    for(int i=0;i<=n;++i)for(int j=0;j<=m;++j)L+=s2[i][j],L+=s3[i][j];
    printf("%d\n",L);
    //for(int i=0;i<=n;++i)for(int j=0;j<=m;++j)cerr<<"("<<s2[i][j]<<","<<s3[i][j]<<")"<<(j==m?'\n':' ');
    for(int i=0;i<=n;++i)for(int j=0;j<=m;++j){
        if(i<n){
            for(int o=1;o<=s2[i+1][j];++o){
                int x=v[i][j].back();v[i][j].pop_back();
                int y=v[i][j].back();v[i][j].pop_back();
                printf("2 %d %d\n",x,y);
                v[i+1][j].push_back(min(x,y));
            }
        }
        if(j<m){
            for(int o=1;o<=s3[i][j+1];++o){
                int x=v[i][j].back();v[i][j].pop_back();
                int y=v[i][j].back();v[i][j].pop_back();
                int z=v[i][j].back();v[i][j].pop_back();
                printf("3 %d %d %d\n",x,y,z);
                v[i][j+1].push_back(min(x,min(y,z)));
            }
        }
    }
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--)MoLing_qwq();
    return 0;
}
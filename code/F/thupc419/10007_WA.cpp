#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e5+5;
int n,sum,d;
int k2,k3;
int v[N];
int f[100][100],f1[100][100],f2[100][100];
vector<int> a[100][100];
bool check1() {
    for(int i=1;i<=n;i++) if(v[i]%d!=0) return false;
    return true;
}
void init_f() {
    for(int i=0;i<=k2;i++) for(int j=0;j<=k3;j++) f[i][j]=f1[i][j]=f2[i][j]=0;
    for(int i=1;i<=n;i++) {
        int t=v[i]/d,t2=0,t3=0;
        while(t%2==0) t/=2,t2++;
        while(t%3==0) t/=3,t3++;
        f[t2][t3]++;
    }
}
void init_a() {
    for(int i=0;i<=k2;i++) for(int j=0;j<=k3;j++) a[i][j].clear();
    for(int i=1;i<=n;i++) {
        int t=v[i]/d,t2=0,t3=0;
        while(t%2==0) t/=2,t2++;
        while(t%3==0) t/=3,t3++;
        a[t2][t3].push_back(i);
    }
}
void updt2(int x,int y,int val) {
    f[x][y]-=2*val;
    f2[x][y]+=val;
    f[x+1][y]+=val;
}
void updt3(int x,int y,int val) {
    f[x][y]-=3*val;
    f1[x][y]+=val;
    f[x][y+1]+=val;
}
bool solve() {
    for(int i=0;i<k2;i++) {
        int num=0;
        for(int j=k3;j>=0;j--) {
            updt3(i,j,num);
            if(f[i][j]<0) num=(-f[i][j]);
            else num=0;

            if(f[i][j]<0) continue;
            if(f[i][j]%2==0) updt2(i,j,f[i][j]/2);
            else {
                updt2(i,j,(f[i][j]+1)/2);
                num++;
            }
        }
        if(num) return false;
    }
    for(int j=0;j<k3;j++) {
        if(f[k2][j]%3) return false;
        updt3(k2,j,f[k2][j]/3);
    }
    return true;
}
int get(int x,int y) {
    int ans=a[x][y].back();
    a[x][y].pop_back();
    return ans;
}
void Print2(int x,int y) {
    f2[x][y]--;
    int t1=get(x,y),t2=get(x,y);
    if(t1>t2) swap(t1,t2);
    a[x+1][y].push_back(t1);
    printf("2 %lld %lld\n",t1,t2);
}
void Print3(int x,int y) {
    f1[x][y]--;
    int t1=get(x,y),t2=get(x,y),t3=get(x,y);
    if(t1>t2) swap(t1,t2);
    if(t1>t3) swap(t1,t3);
    if(t2>t3) swap(t2,t3);
    a[x][y+1].push_back(t1);
    printf("3 %lld %lld %lld\n",t1,t2,t3);
}
void Print() {
    init_a();
    puts("Yes");
    int cnt=0;
    for(int i=0;i<=k2;i++) for(int j=0;j<=k3;j++) cnt+=f2[i][j]+f1[i][j];
    printf("%lld\n",cnt);
    for(int i=0;i<=k2;i++) {
        for(int j=0;j<=k3;j++) {
            while(f2[i][j]) Print2(i,j);
            while(f1[i][j]) Print3(i,j);
        }
    }
    return;
}
signed main() {
    // freopen("H.in","r",stdin);
    int T;scanf("%lld",&T);
    while(T--) {
        scanf("%lld",&n);sum=0;
        for(int i=1;i<=n;i++) scanf("%lld",&v[i]),sum+=v[i];
        d=sum;k2=0,k3=0;
        
        while(d%2==0) d/=2,k2++;
        while(d%3==0) d/=3,k3++;
        if(!check1()) {puts("N!o");continue;}

        init_f();
        if(solve()) {Print();continue;}

        puts("No");
    }
    return 0;
}
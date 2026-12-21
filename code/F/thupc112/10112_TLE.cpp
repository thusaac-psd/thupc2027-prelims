#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);++i)
#define rp(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
const int N=75;
ll f[N][N],g[N][N],nd[N][N];vector<int>d[N][N];
int n;
struct node {
    int x,y,o;
};
vector<node>h;
void work(){
    scanf("%d",&n); ll sum=0,rem=0;
    vector<node>().swap(h);
    memset(f,0,sizeof(f));
    memset(g,0,sizeof(g));
    fr(i,0,60) fr(j,0,60) if(!d[i][j].empty()) d[i][j].clear();
    int cnt=0;
    for(int i=1;i<=n;i++){
        ll a; scanf("%lld",&a);
        sum+=a; int x=0,y=0;
        while(a%2==0)
            a/=2,x++;
        while(a%3==0)
            a/=3,y++;
        if(rem==0) rem=a;
        else if(rem!=a){
            printf("No\n");
            return;
        }
        d[x][y].push_back(i);
        g[x][y]++;
    }
    int x=0,y=0;
    while(sum%2==0)
        sum/=2,x++;
    while(sum%3==0)
        sum/=3,y++;
    if(rem==0) rem=sum;
    else if(rem!=sum){
        printf("No\n");
        return;
    }
    f[x][y]++;
    x=60,y=60;
    for(int i=x;i>=0;i--){
        nd[i][0]=max(0ll,g[i][0]-f[i][0]);
        fr(j,1,y) {
            nd[i][j]=max(0ll,g[i][j]+(nd[i][j-1]+2)/3-f[i][j]);
        }
        for(int j=y;j>=0;--j) {
            while(g[i][j]>0) {
                if(!f[i][j]) return puts("No"),void();
                --g[i][j],--f[i][j];
            }
            int lt;
            if(j) lt=(nd[i][j-1]+2)/3;
            while((!j&&f[i][j]>0)||(j&&f[i][j]>lt)) {
                h.push_back({i,j,1});
                --f[i][j];++cnt;
                if(cnt>2*n) return puts("No"),void();
                if(i) f[i-1][j]+=2;
            }
            while(f[i][j]>0) {
                h.push_back({i,j,0});
                --f[i][j];++cnt;
                if(cnt>2*n) return puts("No"),void();
                if(j) f[i][j-1]+=3;
            }
            if(f[i][j]<0||g[i][j]<0) assert(0);
        }
    }
    puts("Yes");
    printf("%d\n",(int)h.size());
    reverse(h.begin(),h.end());
    for(auto[x,y,o]:h) {
        if(o==1) {
            int z=d[x-1][y].back();
            printf("2 %d ",d[x-1][y].back());
            d[x-1][y].pop_back();
            z=min(z,d[x-1][y].back());
            printf("%d\n",d[x-1][y].back());
            d[x-1][y].pop_back();
            d[x][y].push_back(z);
        }
        else {
            int z=d[x][y-1].back();
            printf("3 %d ",d[x][y-1].back());
            d[x][y-1].pop_back();
            z=min(z,d[x][y-1].back());
            printf("%d ",d[x][y-1].back());
            d[x][y-1].pop_back();
            z=min(z,d[x][y-1].back());
            printf("%d\n",d[x][y-1].back());
            d[x][y-1].pop_back();
            d[x][y].push_back(z);
        }
    }
    return ;
}
int main(){
    int t; scanf("%d",&t);
    while(t--) work();
    return 0;
}
#include<iostream>
#include<algorithm>
using namespace std;
#define int long long
namespace IO_ReadWrite{
    #define gg getchar()
    template<typename T>
    inline void read(T &x){
        x=0; T f=1; char ch=gg;
        while(!isdigit(ch)){if(ch=='-') f=-1; ch=gg;}
        while(isdigit(ch)){x=(x<<1)+(x<<3)+(ch^48); ch=gg;}
        x*=f; return;
    }
    template<typename T>
    inline void write(T x){
        if(x<0){putchar('-'); x=-x;}
        if(x>9) write(x/10);
        putchar(x%10+'0');
    }
    template<typename T>
    inline void writeln(T x){
        write(x);
        putchar('\n');
    }
}
using namespace IO_ReadWrite;
const int maxn=2e5+10;
const int maxm=65;
int n,m,maxi,maxj;
int a[maxn],sum;
int cnt[maxm][maxm],head[maxm][maxm],nxt[maxn];
int two[maxm][maxm],three[maxm][maxm];
int ans[maxn][3];
inline void push(int i,int j,int id){
    nxt[id]=head[i][j];
    head[i][j]=id;
}
inline int pop(int i,int j){
    int id=head[i][j];
    head[i][j]=nxt[id];
    return id;
}
inline bool init(){
    m=maxi=maxj=0;
    for(int i=0;i<maxm;i++)
        for(int j=0;j<maxm;j++)
            cnt[i][j]=head[i][j]=two[i][j]=three[i][j]=0;
    for(int k=1;k<=n;k++){
        if(sum%a[k]) return 0;
        int tmp=sum/a[k];
        int i=0,j=0;
        while(tmp%2==0) tmp/=2,i++;
        while(tmp%3==0) tmp/=3,j++;
        if(tmp!=1) return 0;
        maxi=max(maxi,i);
        maxj=max(maxj,j);
        cnt[i][j]++;
        push(i,j,k);
    }
    return 1;
}
inline bool check(){
    for(int i=0;i<=maxi;i++){
        for(int j=maxj;j>=0;j--){
            int cur=cnt[i][j]+three[i][j+1];
            int need=2*two[i][j];
            if(!i&&!j) ++need;
            int more=cur-need;
            if(more>0){
                if(j==0) return 0;
                three[i][j]=(more+2)/3;
            }
            int less=3*three[i][j]-more;
            if(less>n||(i==maxi&&less>0)) return 0;
            two[i+1][j]=less;
        }
    }
    return 1;
}
inline void combine(int i,int j,int op){
    int *tmp=ans[++m];
    for(int k=0;k<op;k++){
        tmp[k]=pop(i,j);
    }
    if(op==3){
        sort(tmp,tmp+op);
        push(i,j-1,tmp[0]);
    }
    else if(op==2){
        sort(tmp,tmp+op);
        tmp[2]=0;
        push(i-1,j,tmp[0]);
    }
}
inline void solve(){
    for(int i=maxi;i>=0;i--){
        for(int j=maxj;j>=0;j--){
            for(int k=0;k<two[i][j];k++) combine(i,j,2);
            for(int k=0;k<three[i][j];k++) combine(i,j,3);
        }
    }
}
signed main(){
    int T;
    read(T);
    while(T--){
        read(n);
        sum=0;
        for(int i=1;i<=n;i++){
            read(a[i]);
            sum+=a[i];
        }
        if(!init()||!check()){
            puts("No");
            continue;
        }
        solve();
        puts("Yes"); writeln(m);
        for(int i=1;i<=m;i++){
            int *tmp=ans[i];
            if(tmp[2]) printf("3 %lld %lld %lld\n",tmp[0],tmp[1],tmp[2]);
            else printf("2 %lld %lld\n",tmp[0],tmp[1]);
        }
    }
    return 0;
}
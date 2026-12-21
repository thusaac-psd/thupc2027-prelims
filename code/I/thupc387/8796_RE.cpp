#include<bits/stdc++.h>
#define int long long
#define PII pair<int, int>
#define fir first
#define sec second
#define mk make_pair
#define ls(s) ((s) << 1)
#define rs(s) ((s) << 1 | 1)
#define lb(x) ((x)&(-x))
#define pb push_back
#define rd read()
#define rep(i, a, b) for (int i = (a);((a) < (b)) ? (i <= (b)) : (i >= (b));((a) < (b)) ? i++ : i--)
#define rpg(i, u) for(int i = head[(u)]; i; i = e[i].nxt)
using namespace std;
const int MOD1 = 998244353, MOD2 = 1e9 + 7, inf = LLONG_MAX;
inline int read(){
    int x = 0, f = 1, ch = getchar();
    while (!isdigit(ch))f = ch ==  '-' ?-f : f, ch = getchar();
    while (isdigit(ch))x = (x << 1) + (x << 3) + (ch ^ 48), ch = getchar();
    return x * f;
}
inline void wt(int x){
    if (x < 0)putchar('-'), x =-x;
    if (x > 9)wt(x / 10), x %= 10;
    putchar(x + 48);
}
inline void wtln(int x){
    wt(x), putchar('\n');
}
inline void wtsp(int x){
    wt(x), putchar(' ');
}
struct node{
    PII a,b,c;
    bool operator<(const node &B)const{return a==B.a?b==B.b?c<B.c:b<B.b:a<B.a;}
    bool operator==(const node &B)const{return a==B.a&&b==B.b&&c==B.c;}
};
PII ab,ac,bc;
int cnt,tot;
map<node,int>mp,mp1;
int x[4],y[4],u[4],v[4],sx,sy;
int T;
node a[8];
PII vv[8][10005];
int V[8];
void dfs(){
    node tmp=node({ab,ac,bc});
    if(mp[tmp]>=200)return;
    mp[tmp]++;
    if(mp[tmp]==1){
        a[++cnt]=tmp,mp1[tmp]=++tot;
    }
    vv[mp1[tmp]][++V[mp1[tmp]]]=mk(x[1],y[1]);
    for(int j=1;j<=1;j++){
        int i=rand()%3+1;
        int X=x[i],Y=y[i];
        int t1=sx,t2=sy;
        x[i]=sx-2*x[i],y[i]=sy-2*y[i];
        sx=sx*2-X*3,sy=sy*2-Y*3;
        PII T1=ab,T2=ac,T3=bc;
        ab=mk(x[2]-x[1],y[2]-y[1]),ac=mk(x[3]-x[1],y[3]-y[1]),bc=mk(x[3]-x[2],y[3]-y[2]);
        dfs();
        ab=T1,ac=T2,bc=T3;
        x[i]=X,y[i]=Y;
        sx=t1,sy=t2;
    }
}
signed main(){
    srand(time(0));
    T=rd;
    while(T--){
        mp.clear(),mp1.clear();
        sx=0,sy=0;
        memset(V,0,sizeof V);
        cnt=tot=0;
        for(int i=1;i<=3;i++)x[i]=rd,sx+=x[i],y[i]=rd,sy+=y[i];
        for(int i=1;i<=3;i++)u[i]=rd,v[i]=rd;
        ab=mk(x[2]-x[1],y[2]-y[1]),ac=mk(x[3]-x[1],y[3]-y[1]),bc=mk(x[3]-x[2],y[3]-y[2]);
        dfs();
        ab=mk(u[2]-u[1],v[2]-v[1]),ac=mk(u[3]-u[1],v[3]-v[1]),bc=mk(u[3]-u[2],v[3]-v[2]);
        bool flag=0;
        for(int i=1;i<=cnt;i++){
            if(a[i]==node({ab,ac,bc})){
                x[1]=vv[i][1].fir,y[1]=vv[i][1].sec;
                x[2]=x[1]+ab.fir,y[2]=y[1]+ab.sec,x[3]=x[1]+ac.fir,y[3]=y[1]+ac.sec;
                if(x[1]==u[1]&&y[3]==v[3]&&y[2]==v[2]&&y[1]==v[1]&&x[3]==u[3]&&x[2]==u[2])flag=1;
                if(!flag)for(int j=2;j<=V[i];j++){
                    PII Move=mk(vv[i][j].fir-vv[i][1].fir,vv[i][j].sec-vv[i][1].sec),Need=mk(u[1]-x[1],v[1]-y[1]);
                    if(Move.fir*Need.sec-Move.sec*Need.fir==0&&(Move.fir!=0||Move.sec!=0)){
                        if(Move.fir==0&&Need.sec%Move.sec!=0)continue;
                        else if(Need.fir%Move.fir!=0)continue;
                        else{
                            flag=1;
                            break;
                        }
                        
                    }
                }
                if(!flag)puts("No");
                else puts("Yes");
                flag=1;
                break;
            }
        }
        if(!flag)puts("No");
    }
    return 0;
}
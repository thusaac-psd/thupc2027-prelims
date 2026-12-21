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
#define PPP pair<PII,PII>
PII ab,ac,bc;
int cnt,tot;
map<PPP,int>mp,mp1;
int x[10],y[10],u[10],v[10],sx,sy;
int T;
PPP a[16];
PII vv[16][100005];
int V[16];
void dfs(){
    PPP tmp=mk(ab,ac);
    if(mp[tmp])return;
    mp[tmp]=1;
    if(mp[tmp]==1)a[++cnt]=tmp,mp1[tmp]=++tot;
    if(mk(x[1],y[1])!=vv[mp1[tmp]][1]||V[mp1[tmp]]==0)vv[mp1[tmp]][++V[mp1[tmp]]]=mk(x[1],y[1]);
    for(int j=1;j<=3;j++){
        int i=j;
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
void Move(int i){
    int X=x[i],Y=y[i];
    x[i]=sx-2*x[i],y[i]=sy-2*y[i];
    sx=sx*2-3*X,sy=sy*2-3*Y;
}
int Cross(PII a,PII b){
    return a.fir*b.sec-a.sec*b.fir;
}
signed main(){
    // freopen("1.in","r",stdin);
    // freopen("1.out","w",stdout);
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
        x[4]=x[1],x[5]=x[2],x[6]=x[3],y[4]=y[1],y[5]=y[2],y[6]=y[3];
        int SX=sx,SY=sy;
        Move(1),Move(3),Move(1),Move(2);
        sx=SX,sy=SY;
        PII v_1={x[1]-x[4],y[1]-y[4]};
        x[1]=x[4],x[2]=x[5],x[3]=x[6],y[1]=y[4],y[2]=y[5],y[3]=y[6];
        Move(1),Move(2),Move(3),Move(2);
        PII v_2={x[1]-x[4],y[1]-y[4]};
        x[1]=x[4],x[2]=x[5],x[3]=x[6],y[1]=y[4],y[2]=y[5],y[3]=y[6];
        ab=mk(u[2]-u[1],v[2]-v[1]),ac=mk(u[3]-u[1],v[3]-v[1]),bc=mk(u[3]-u[2],v[3]-v[2]);
        bool flag=0;
        for(int i=1;i<=cnt;i++){
            if(a[i]==mk(ab,ac)){
                x[1]=vv[i][1].fir,y[1]=vv[i][1].sec;
                x[2]=x[1]+ab.fir,y[2]=y[1]+ab.sec,x[3]=x[1]+ac.fir,y[3]=y[1]+ac.sec;
                if(x[1]==u[1]&&y[3]==v[3]&&y[2]==v[2]&&y[1]==v[1]&&x[3]==u[3]&&x[2]==u[2]){
                    puts("Yes");
                    flag=1;
                    break;
                }
                PII v_0=mk(u[1]-x[1],v[1]-y[1]);
                int A=Cross(v_1,v_2);
                int AA=Cross(v_0,v_2);
                int B=Cross(v_2,v_1);
                int BB=Cross(v_0,v_1);
                if(A==0&&B==0&&AA==0&&BB==0)puts("Yes");
                else if(A==0){
                    if(AA!=0)puts("No");
                    else if(B==0)puts("No");
                    else if(BB%B==0)puts("Yes");
                    else puts("No");
                }
                else{
                    if(AA%A==0){
                        if(B==0){
                            if(BB==0)puts("Yes");
                            else puts("No");
                        }
                        else if(BB%B==0)puts("Yes");
                        else puts("No");
                    }
                    else puts("No");
                }
                flag=1;
                break;
            }
        }
        if(!flag)puts("No");
    }
    return 0;
}
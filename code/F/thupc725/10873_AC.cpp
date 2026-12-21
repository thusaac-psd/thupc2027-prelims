#include<bits/stdc++.h>
bool Med;
#pragma GCC optimize("O2")
#define rep(i,j,k) for(int i=(j);(i)<=(k);(i)++)
#define per(i,j,k) for(int i=(j);(i)>=(k);(i)--)
#define repr(i,j,k) for(int i=(j);(i)<(k);(i)++)
#define i64 long long
#define u64 unsigned long long
#define inf 0x3f3f3f3f
#define inf64 0x3f3f3f3f3f3f3f3fll
#define pb push_back
int CaseC,CaseT=1,mod=998244353;
template<typename T,typename U>inline bool ckmax(T &x,const U &y){return x<y?(x=y,1):0;}
template<typename T,typename U>inline bool ckmin(T &x,const U &y){return x>y?(x=y,1):0;}
template<typename T,typename U>inline bool add(T &x,const U &y){x+=y;if(x>=mod)x-=mod;}
template<typename T,typename U>inline bool sub(T &x,const U &y){x-=y;if(x<0)x+=mod;}
const int N=200005,M=60;
int n,cm;
i64 a[N],gnum;
struct MRG{
    int op,x,y,z;
}que[N];
// std::set<int> b[M][M];
i64 gcd(i64 x,i64 y){
    return y==0?x:gcd(y,x%y);
}
std::priority_queue<int,std::vector<int>,std::greater<int>> b[M][M];
bool sol(int H,int u,int nd){
    if(nd<=0)return 1;
    if(u==-1||nd>n)return 0;
    while(nd&&(b[H][u].size()>=3)){
        int tp1=b[H][u].top();b[H][u].pop();
        int tp2=b[H][u].top();b[H][u].pop();
        int tp3=b[H][u].top();b[H][u].pop();
        b[H][u+1].push(tp1),nd--,que[++cm]={3,tp1,tp2,tp3};
    }
    if(nd==0)return 1;
    int now=sol(H,u-1,nd*3-(int)(b[H][u].size()));
    if(!now)return 0;
    while(nd){
        int tp1=b[H][u].top();b[H][u].pop();
        int tp2=b[H][u].top();b[H][u].pop();
        int tp3=b[H][u].top();b[H][u].pop();
        b[H][u+1].push(tp1),nd--,que[++cm]={3,tp1,tp2,tp3};
    }return 1;
}
void Init(){
}
void testCase(){
    std::cin>>n,cm=0;
    rep(i,1,n){
        std::cin>>a[i];
        gnum=(i==1?a[i]:gcd(gnum,a[i]));
    }
    i64 sum=0;
    rep(i,1,n)a[i]/=gnum,sum+=a[i];
    int Xp=0,Xq=0;i64 tmpnum=sum;
    while(tmpnum%2==0)tmpnum/=2,Xp++;
    while(tmpnum%3==0)tmpnum/=3,Xq++;
    if(tmpnum>1)return std::cout<<"No\n",void();
    rep(i,0,M-1)rep(j,0,M-1)while(!b[i][j].empty())b[i][j].pop();
    rep(i,1,n){
        int nump=0,numq=0;
        i64 num=a[i];
        while(num%2==0)num/=2,nump++;
        while(num%3==0)num/=3,numq++;
        if(num>1)return std::cout<<"No\n",void();
        b[nump][numq].push(i);
    }
    rep(i,0,Xp-1){
        int s=0;
        rep(j,0,Xq)s+=b[i][j].size();
        if(s%2==1)return std::cout<<"No\n",void();
        per(j,Xq,0){
            if(b[i][j].size()%2==1){
                if(!sol(i,j-1,1))return std::cout<<"No\n",void();
            }
        }
        rep(j,0,Xq){
            while(b[i][j].size()){
                int tp1=b[i][j].top();b[i][j].pop();
                int tp2=b[i][j].top();b[i][j].pop();
                b[i+1][j].push(tp1),que[++cm]={2,tp1,tp2};
            }
        }
    }
    if(sol(Xp,Xq-1,1-(int)(b[Xp][Xq].size()))){
        std::cout<<"Yes\n"<<cm<<"\n";
        rep(i,1,cm){
            std::cout<<que[i].op<<' '<<que[i].x<<' '<<que[i].y<<' ';
            if(que[i].op==3)std::cout<<que[i].z<<' ';
            std::cout<<"\n";
        }
    }else std::cout<<"No\n";
}
bool Mst;
signed main(){
    // freopen("x.in","r",stdin),freopen("x.out","w",stdout);
    std::ios::sync_with_stdio(0),std::cin.tie(0);
    // std::cin>>CaseC;
    std::cin>>CaseT;
    Init();
    while(CaseT--)testCase();
    fprintf(stderr,"%.3lfMB\n%.3lfs\n",(&Med-&Mst)/1048576.0,(double(clock()))/CLOCKS_PER_SEC);  
}
/*
F
一开始使其互质。
你的质因子只会是2/3。
考虑对于同一个2^k
只弄3的转移。
容易发现其造成相邻奇偶性交换。
你考虑找到奇数并合并到一个偶数上。

*/
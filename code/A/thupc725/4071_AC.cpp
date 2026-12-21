#include<bits/stdc++.h>
bool Med;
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
const int N=1000005;
int n,m,a[27],b[27];
std::string S,T;
void Init(){
}
void testCase(){
    std::cin>>S>>T;
    n=S.size(),m=T.size(),S=' '+S,T=' '+T;;
    if((n&1)^(m&1))return std::cout<<"0",void();
    rep(i,0,25)a[i]=b[i]=0;
    rep(i,1,n)a[S[i]-'a']^=1;
    rep(i,1,m)b[T[i]-'a']^=1;
    rep(i,0,25)if(a[i]^b[i])return std::cout<<"0",void();
    return std::cout<<"1",void();
}
bool Mst;
signed main(){
    // freopen(".in","r",stdin),freopen(".out","w",stdout);
    std::ios::sync_with_stdio(0),std::cin.tie(0);
    // std::cin>>CaseC;
    std::cin>>CaseT;
    Init();
    while(CaseT--)testCase();
    fprintf(stderr,"%.3lfMB\n%.3lfs\n",(&Med-&Mst)/1048576.0,(double(clock()))/CLOCKS_PER_SEC);  
}
/*
*/
#include <bits/stdc++.h>
// #define BIG
#define MID
#ifdef BIG
#define int __int128
#endif
#ifdef MID
#define int long long
#endif
using namespace std;
using pii=pair<int,int>;
const int N=2e5+5;
int T,n,a[N],b[N];
inline int read(){
    int ret=0,f=1;
    char c=getchar();
    while(!isdigit(c)){if(c=='-')f=-f;c=getchar();}
    while(isdigit(c)){ret=ret*10+c-'0';c=getchar();}
    return ret*f;
}
inline void write(int x){
    if(x<0)putchar('-'),x=-x;
    if(x>9)write(x/10);
    putchar(x%10+'0');
}
inline void writesp(int x){write(x),putchar(' ');}
inline void writeln(int x){write(x),putchar('\n');}
inline pii solve(int x){
    int c1=0,c2=0;
    while(x%2==0)x/=2,c1++;
    while(x%3==0)x/=3,c2++;
    return x==1?pii{c1,c2}:pii{-1,-1};
}
inline int qpow(int a,int b){
    int res=1;
    for(;b;b>>=1,a=a*a)
        if(b&1)res=res*a;
    return res;
}
signed main(){
    T=read();
    while(T--){
        n=read();int S=0;
        for(int i=1;i<=n;i++)a[i]=read(),S+=a[i];bool ok=1;
        if(n==1){puts("Yes\n0");continue;}
        for(int i=1;i<=n&&ok;i++)
            if(S%a[i])ok=0;else b[i]=S/a[i];
        if(!ok){puts("No");continue;}
        map<pii,vector<int>> C;
        int N=0;
        for(int i=1;i<=n;i++){
            pii now=solve(b[i]);
            if(now==pii{-1,-1}){ok=0;break;}
            C[now].push_back(i);
            N=max(N,now.first+now.second);
        }
        if(!ok){puts("No");continue;}
        vector<vector<int>> ans;
        for(int i=N;i>=0&&ok;i--){
            for(int k=0;k<=i&&ok;k++){
                int b=qpow(2,k)*qpow(3,i-k),c=C[{k,i-k}].size();
                if(!c)continue;
                if(c==1){
                    if(b==1)continue;
                    else{ok=0;break;}
                }
                int u=-1,v=-1;
                if(b%6==0){
                    int u0=2*c%3;
                    for(int U=u0;2*U<=c;U+=3){
                        int V=(c-2*U)/3;bool now=1;
                        int na=k-1,nb=i-k,nxt=C[{na,nb}].size();
                        int Na=k,Nb=i-k-1,Nxt=C[{Na,Nb}].size();
                        if(na==0&&nb==0){
                            if(nxt+U!=1)now=0;
                        }else{
                            if(nxt+U==1)now=0;
                        }
                        if(Na==0&&Nb==0){
                            if(Nxt+V!=1)now=0;
                        }else{
                            if(Nxt+V==1)now=0;
                        }
                        if(now){u=U,v=V;break;}
                    }
                    if(u==-1){ok=0;break;}
                }else if(b%2==0){
                    if(c%2==1){ok=0;break;}
                    else u=c/2,v=0;
                }else if(b%3==0){
                    if(c%3!=0){ok=0;break;}
                    else u=0,v=c/3;
                }
                int id=0;
                sort(C[{k,i-k}].begin(),C[{k,i-k}].end());
                for(int j=1;j<=u;j++){
                    int x=C[{k,i-k}][id++];
                    int y=C[{k,i-k}][id++];
                    ans.push_back({2,x,y});
                    C[{k-1,i-k}].push_back(x);
                }
                for(int j=1;j<=v;j++){
                    int x=C[{k,i-k}][id++];
                    int y=C[{k,i-k}][id++];
                    int z=C[{k,i-k}][id++];
                    ans.push_back({3,x,y,z});
                    C[{k,i-k-1}].push_back(x);
                }
                C[{k,i-k}].clear();
            }
        }
        if(!ok||C[{0,0}].size()!=1){puts("No");continue;}
        puts("Yes"),writeln(ans.size());
        for(auto p:ans){
            for(auto i:p)writesp(i);
            putchar('\n');
        }
    }
    return 0;
}
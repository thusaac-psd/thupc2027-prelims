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
signed main(){
    T=read();
    while(T--){
        n=read();int S=0;
        for(int i=1;i<=n;i++)a[i]=read(),S+=a[i];bool ok=1;
        if(n==1){puts("Yes\n0");continue;}
        for(int i=1;i<=n&&ok;i++)
            if(S%a[i])ok=0;else b[i]=S/a[i];
        if(!ok){puts("No");continue;}
        map<int,vector<int>> C;
        priority_queue<int> hep;
        for(int i=1;i<=n;i++){
            bool em=C[b[i]].empty();
            C[b[i]].push_back(i);
            if(em)hep.push(b[i]);
        }
        vector<vector<int>> ans;
        while(!hep.empty()){
            int b=hep.top();hep.pop();
            int c=C[b].size();
            if(b==1){if(c!=1)puts("No"),ok=0;break;}
            int u=0,v=0;
            if(b%6==0){
                if(c%2==0)u=c/2,v=0;
                if(c%2==1){
                    if(c<3)ok=0;
                    else u=(c-3)/2,v=1;
                }
            }else if(b%2==0){
                if(c%2==1)ok=0;
                else u=c/2,v=0;
            }else if(b%3==0){
                if(c%3!=0)ok=0;
                else u=0,v=c/3;
            }else ok=0;
            if(!ok){puts("No");break;}int id=0;
            sort(C[b].begin(),C[b].end());
            for(int i=1;i<=u;i++){
                int x=C[b][id++];
                int y=C[b][id++];
                ans.push_back({2,x,y});
                bool em=C[b/2].empty();
                C[b/2].push_back(x);
                if(em)hep.push(b/2);
            }
            for(int i=1;i<=v;i++){
                int x=C[b][id++];
                int y=C[b][id++];
                int z=C[b][id++];
                ans.push_back({3,x,y,z});
                bool em=C[b/3].empty();
                C[b/3].push_back(x);
                if(em)hep.push(b/3);
            }
            C[b].clear();
        }
        if(!ok)continue;puts("Yes");
        writeln(ans.size());
        for(auto p:ans){
            for(auto i:p)writesp(i);
            putchar('\n');
        }
    }
    return 0;
}
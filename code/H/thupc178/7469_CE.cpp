#include <iostream>
using namespace std;#include<bits/stdc++.h>
using namespace std;
namespace IO{
    template<typename T>
    inline void read(T&x){
        x=0;char c=getchar();bool f=0;
        while(!isdigit(c)) c=='-'?f=1:0,c=getchar();
        while(isdigit(c)) x=x*10+c-'0',c=getchar();
        f?x=-x:0;
    }
    template<typename T>
    inline void write(T x){
        if(x==0){putchar('0');return ;}
        x<0?x=-x,putchar('-'):0;short st[50],top=0;
        while(x) st[++top]=x%10,x/=10;
        while(top) putchar(st[top--]+'0');
    }
    inline void read(char&c){c=getchar();while(isspace(c)) c=getchar();}
    inline void write(char c){putchar(c);}
    inline void read(string&s){s.clear();char c;read(c);while(!isspace(c)&&~c) s+=c,c=getchar();}
    inline void write(string s){for(int i=0,len=s.size();i<len;i++) putchar(s[i]);}
    template<typename T>inline void write(T*x){while(*x) putchar(*(x++));}
    template<typename T,typename...T2> inline void read(T&x,T2&...y){read(x),read(y...);}
    template<typename T,typename...T2> inline void write(const T x,const T2...y){write(x),putchar(' '),write(y...),sizeof...(y)==1?putchar('\n'):0;}
}using namespace IO;
#define LL long long
const int maxn=2000010;
int n;
LL a[maxn*3],dis[maxn*3];
bool flag[maxn*3];
vector<int>e[maxn*3];
int bfs(int st){
    queue<int>q;q.push(st);
    dis[st]=0;  
    for(int i=1;i<=n;i++) flag[i]=0;
    flag[st]=1;
    while(!q.empty()){
        int u=q.front();q.pop();
        for(int v:e[u]){
            if(flag[v]) continue;
            flag[v]=1,dis[v]=dis[u]+(LL)abs(a[u]-a[v]);
            q.push(v);
        }
    }
    int d=st;
    for(int i=1;i<=n;i++) if(dis[i]>dis[d]) d=i;
    return d;
}
void solve(){
    for(int i=1;i<=n;i++) e[i].clear(),a[i]=dis[i]=0;
    read(n);
    for(int i=1;i<=n;i++) read(a[i]);
    for(int i=1;i<n;i++){
        int u,v;read(u,v);
        e[u].push_back(v),e[v].push_back(u);
    }
    for(int i=1,_=n;i<=_;i++){
        if(e[i].size()>1) continue;
        n++;
        e[i].push_back(n),e[n].push_back(i);
        n++;
        e[i].push_back(n),e[n].push_back(i);
    }
    write(dis[bfs(bfs(1))]/2);
}
signed main(){
    int T;read(T);
    while(T--) solve(),write("\n");
    return 0;
}

int main() {
    // Your code here
    return 0;
}

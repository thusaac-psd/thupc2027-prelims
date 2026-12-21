#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
namespace Manaka_Ao{
    // #define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?EOF:*p1++)
    // char buf[1<<20],*p1=buf,*p2=buf;
    inline int read(){
        int ans=0,w=1;
        char ch=getchar();
        while(ch<48||ch>57){
           if(ch=='-')w=-1;
           ch=getchar();
        }
        while(ch>=48&&ch<=57){
           ans=(ans<<1)+(ans<<3)+ch-48;
           ch=getchar();
        }
        return w*ans;
    }
    const int N=100005;
    int n;
    char ch[N];
    struct node{
        int l,r;
    }p[N];
    int d[N];
    signed main(){
        n=read();
        cout<<(n+1)/2<<endl;
        int len=(n+1)/2;
        int top=0;
        for(int i=1;i<=(n+1)/2;i++)p[++top]={i,i+len-1};
        for(int i=1;i<=top;i++)cout<<p[i].l<<' '<<p[i].r<<endl;
        scanf("%s",ch+1);
        for(int i=1;i<=top;i++){
            if(ch[i]=='1')++d[p[i].l],--d[p[i].r+1];
            else ++d[1],--d[p[i].l],++d[p[i].r+1],--d[n+1];
        }
        for(int i=1;i<=n;i++)d[i]+=d[i-1];
        int ans=0;
        for(int i=1;i<=n;i++)if(d[i]==top)ans=i;
        cout<<ans<<endl;
        return 0;
    }
}
signed main(){
    Manaka_Ao::main();
    return 0;
}
/*
g++ -std=c++14 E.cpp -o E -lm -O2 -static
.\E

*/
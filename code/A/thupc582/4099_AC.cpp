#include<bits/stdc++.h>
using namespace std;
namespace SOLUTION{
    constexpr int maxn=1e6+3;char str[maxn],tex[maxn],sta[maxn],buf[maxn];
    inline void scale(int&top){
        while(true)if(top>1&&sta[top]==sta[top-1])top-=2;
            else if(top>2&&sta[top]==sta[top-2])sta[top-2]=sta[top-1],top-=2;
            else break;}
    inline int Main(){int test;cin>>test;while(test--){
        cin>>str>>tex;int n=strlen(str),m=strlen(tex),top=0;
        sort(str,str+n),sort(tex,tex+m);
        for(int i=0;i<n;++i)sta[++top]=str[i],scale(top);
        int buf_top=top;memcpy(buf+1,sta+1,top),top=0;
        for(int i=0;i<m;++i)sta[++top]=tex[i],scale(top);
        if(buf_top!=top){cout<<'0';continue;}bool same=true;
        for(int i=1;i<=buf_top;++i)if(buf[i]!=sta[i]){same=false;break;}
        cout<<same;
        }cout<<'\n';return 0;
    }
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    SOLUTION::Main();return 0;
}
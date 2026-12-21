#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;

int tot;
string s;
struct node{
    int l,r;
}pos[N];

namespace Flower{
    inline int read(){
        int x=0,f=1;char c=getchar();
        while (c<'0'||c>'9') {if (c=='-') f=-1;c=getchar();}
        while (c>='0'&&c<='9') {x=x*10+c-'0';c=getchar();}
        return x*f;
    }
    
    inline void write(int x){
        if (x<0){putchar('-');x=-x;}
        if (x>9) write(x/10);
        putchar(x%10+'0');
        return ;
    }
}using namespace Flower;

inline bool cmp(node a,node b){
    if (a.l==b.r)
        return a.r>b.r;
    return a.l<b.l;
}

int main(){
    int n=read();
    int tot=n/2+(n%2!=0);
    int l=1,r=tot;
    int cnt=0;
    cout <<tot<<endl;
    fflush(stdout);
    while (r<=n){
        cout <<l<<" "<<r<<endl;
        pos[++cnt]={l,r};
        fflush(stdout);
        l++,r++;
    }
    cin >>s;
    s=' '+s;
    l=1,r=n;
    bool flag=0;
    for (int i=1;i<(int)s.size();i++){
        if (s[i]=='1'){
            l=max(l,pos[i].l);
            r=min(r,pos[i].r);
            flag=1;
        }
        else{
            if (!flag)
                l=r=pos[i].r+1;
            else{
                r=pos[i].l-1;
            }
        }
    }
    cout <<l<<endl;
    fflush(stdout);
    //cout <<"time : "<<clock()<<" ms\n";
    return 0;
}
//Love Flower
//死亡不是終點 遺忘才是
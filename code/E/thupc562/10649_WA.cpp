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

inline void solve(int l,int r){
    if (r-l+1<=2)
        return ;
    int mid=(l+r)>>1;
    int lmid=((l+mid)>>1)+((mid-l+1)%2==0);
    int rmid=((r+mid+1)>>1);
    if (mid-l+1<=1)
        pos[++tot]={rmid,rmid};
    else if (r-mid<=1)
        pos[++tot]={lmid,lmid};
    else 
        pos[++tot]={lmid,rmid};
    solve(l,mid),solve(mid+1,r);
}

int main(){
    int n=read();
    pos[++tot]={1,(1+n)>>1};
    solve(1,n);
    cout <<tot<<endl;
    fflush(stdout);
    for (int i=1;i<=tot;i++){
        cout <<pos[i].l<<" "<<pos[i].r<<endl;
        fflush(stdout);
    }
    int l=1,r=n;
    cin >>s;
    s=' '+s;
    for (int i=1;i<=tot;i++){
        if (s[i]=='1')
            l=max(l,pos[i].l),r=min(r,pos[i].r);
        else{
            //cout <<"checkkk:: "<<l<<" "<<r<<" "<<pos[i].l<<" "<<pos[i].r<<endl;
            if (l>pos[i].r)
                continue;
            if (r<pos[i].l)
                continue;
            if (r>pos[i].r)
                l=pos[i].r+1;
            else
                r=pos[i].l-1;
        }
        //cout <<"check:: "<<l<<" "<<r<<endl;
    }
    cout <<l<<endl;
    fflush(stdout);
    //cout <<"time : "<<clock()<<" ms\n";
    return 0;
}
//Love Flower
//死亡不是終點 遺忘才是
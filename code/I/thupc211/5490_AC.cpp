#include<bits/stdc++.h>
#define For(i,j,k) for(auto i=(j);i<=(k);i++)
#define dFor(i,j,k) for(auto i=(j);i>=(k);i--)
using namespace std;
struct Node{
    long long x,y;
    inline void init(){
        cin>>x>>y;
    }
}a[3],b[3],c[3],d[3];
inline Node operator +(const Node &a,const Node &b){
    return {a.x+b.x,a.y+b.y};
}
inline Node operator -(const Node &a,const Node &b){
    return {a.x-b.x,a.y-b.y};
}
inline bool operator !=(const Node &a,const Node &b){
    return a.x!=b.x||a.y!=b.y;
}
inline bool operator >(const Node &a,const Node &b){
    return (a.x==b.x?a.y>b.y:a.x>b.x);
}
void solve(){
    For(i,0,2){
        a[i].init();
    }
    For(i,0,2){
        b[i].init();
    }
    c[0]=a[0]-a[1],c[1]=a[1]-a[2],c[2]=a[2]-a[0];
    d[0]=b[0]-b[1],d[1]=b[1]-b[2],d[2]=b[2]-b[0];
    if(c[0]>c[1]){
        a[1]=a[0]+a[2]-a[1];
        swap(c[0],c[1]);
    }
    if(c[1]>c[2]){
        a[2]=a[0]+a[1]-a[2];
        swap(c[1],c[2]);
    }
    if(c[0]>c[1]){
        a[1]=a[0]+a[2]-a[1];
        swap(c[0],c[1]);
    }

    if(d[0]>d[1]){
        b[1]=b[0]+b[2]-b[1];
        swap(d[0],d[1]);
    }
    if(d[1]>d[2]){
        b[2]=b[0]+b[1]-b[2];
        swap(d[1],d[2]);
    }
    if(d[0]>d[1]){
        b[1]=b[0]+b[2]-b[1];
        swap(d[0],d[1]);
    }

    if(c[0]!=d[0]||c[1]!=d[1]||c[2]!=d[2]){
        cout<<"No\n";
        return ;
    }
    Node p=a[0]+a[1]-a[2]-a[2],q=a[0]+a[2]-a[1]-a[1];
    Node t=a[0]-b[0];
    if((t.x*p.y-p.x*t.y)%(q.x*p.y-p.x*q.y)!=0){
        cout<<"No\n";
        return ;
    }
    if((t.x*q.y-q.x*t.y)%(p.x*q.y-q.x*p.y)!=0){
        cout<<"No\n";
        return ;
    }
    cout<<"Yes\n";
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}
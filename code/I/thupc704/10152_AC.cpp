#include<bits/stdc++.h>
#define ll long long
using namespace std;
struct node{
    ll a,b;
}p[5];
bool cmp(node u,node v){
    if(u.a!=v.a)return u.a<v.a;
    return u.b<v.b;
}
ll calc(ll x1,ll y1,ll x2,ll y2){
    return x1*y2-y1*x2;
}
int T;
ll x[5],y[5],z[5],w[5],a[5],b[5];
ll ex1,ey1,ex2,ey2,d,tx,ty,aa,bb,mia,mib;
bool ok,up,down;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--){
        for(int i=1;i<=3;i++){
            cin>>x[i]>>y[i];
        }
        for(int i=1;i<=3;i++){
            cin>>z[i]>>w[i];
        }
        ex1=x[2]-x[1];
        ey1=y[2]-y[1];
        ex2=x[3]-x[1];
        ey2=y[3]-y[1];
        d=calc(ex1,ey1,ex2,ey2);
        ok=1;
        for(int i=1;i<=3;i++){
            tx=z[i]-x[1];
            ty=w[i]-y[1];
            aa=calc(tx,ty,ex2,ey2);
            bb=calc(ex1,ey1,tx,ty);
            if(aa%d||bb%d){
                ok=0;
                break;
            }
            a[i]=aa/d;
            b[i]=bb/d;
        }
        if(!ok){
            cout<<"No\n";
            continue;
        }
        for(int i=1;i<=3;i++){
            if(((a[i]%3-b[i]%3)%3+3)%3!=i-1){
                ok=0;
                break;
            }
        }
        if(!ok){
            cout<<"No\n";
            continue;
        }
        mia=min(a[1],min(a[2],a[3]));
        mib=min(b[1],min(b[2],b[3]));
        for(int i=1;i<=3;i++){
            if((a[i]!=mia&&a[i]!=mia+1)||(b[i]!=mib&&b[i]!=mib+1)){
                ok=0;
                break;
            }
            p[i].a=a[i]-mia;
            p[i].b=b[i]-mib;
        }
        if(!ok){
            cout<<"No\n";
            continue;
        }
        sort(p+1,p+4,cmp);
        up=(p[1].a==0&&p[1].b==0&&p[2].a==0&&p[2].b==1&&p[3].a==1&&p[3].b==0);
        down=(p[1].a==0&&p[1].b==1&&p[2].a==1&&p[2].b==0&&p[3].a==1&&p[3].b==1);
        if(up||down){
            cout<<"Yes\n";
        }else{
            cout<<"No\n";
        }
    }
    return 0;
}
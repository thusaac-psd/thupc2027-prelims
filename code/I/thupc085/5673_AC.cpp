#include<bits/stdc++.h>
using namespace std;
#define int long long
struct p{
    int x,y;
};
p operator-(const p&a,const p&b){
    return {a.x-b.x,a.y-b.y};
} 
bool eq(const p&a,const p&b){
    return a.x==b.x&&a.y==b.y;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--){
        int x1,y1,x2,y2,x3,y3;
        cin>>x1>>y1>>x2>>y2>>x3>>y3;
        int u1,v1,u2,u3,v2,v3;
        cin>>u1>>v1>>u2>>v2>>u3>>v3;
        p p1{x1,y1},p2{x2,y2},p3{x3,y3};
        p q1{u1,v1},q2{u2,v2},q3{u3,v3};
        p u=p2-p1,us=q2-q1;
        p v=p3-p1,vs=q3-q1;
        p d=q1-p1;
        p U[6],V[6];
        U[0]=u;
        V[0]=v;
        U[1]={-v.x,-v.y};
        V[1]={-u.x,-u.y};
        U[2]={v.x-u.x,v.y-u.y};
        V[2]=v;
        U[3]=u;
        V[3]={u.x-v.x,u.y-v.y};
        U[4]={-v.x,-v.y};
        V[4]={u.x-v.x,u.y-v.y};
        U[5]={v.x-u.x,v.y-u.y};
        V[5]={-u.x,-u.y};
        bool ok=0;
        for(int i=0;i<6;i++){
            if(eq(U[i],us)&&eq(V[i],vs)){
                ok=1;
                break;
            }
        }
        if(!ok){
            cout<<"NO"<<endl;
            continue;
        }
        int det=u.x*v.y-u.y*v.x;
        int numa=d.x*v.y-d.y*v.x;
        int numb=u.x*d.y-u.y*d.x;
        if(numa%det!=0||numb%det!=0){
            cout<<"NO"<<endl;
            continue;
        }
        int al=numa/det,bt=numb/det;
        if(((al-bt)%3+3)%3==0){
            cout<<"YES"<<endl;
        }else{
            cout<<"NO"<<endl;
        }
    }
}
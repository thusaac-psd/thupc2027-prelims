#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Vector{
    ll x,y;
    inline Vector operator - (const Vector&p)const{
        return {x-p.x,y-p.y};
    }
    inline Vector operator + (const Vector&p)const{
        return {x+p.x,y+p.y};
    }
    inline Vector operator * (const ll&v)const{
        return {x*v,y*v};
    }
};
inline pair<bool,Vector> New(Vector X, Vector Y,Vector v){
    ll det = X.x*Y.y-X.y*Y.x;
    Vector vv = {v.x*Y.y-v.y*Y.x, -v.x*X.y+v.y*X.x};
    if(vv.x%abs(det)!=0)return {0,{0,0}};
    if(vv.y%abs(det)!=0)return {0,{0,0}};
    return{1,{vv.x/det,vv.y/det}};
}
inline bool check(Vector x, Vector y, Vector z){
    return (((x.x-x.y)%3)==0)&&(((y.x-y.y)%3+3)%3==1)&&(((z.x-z.y)%3+3)%3==2);
}
inline bool judge(Vector x, Vector y, Vector z){
    y=y-x;
    z=z-x;
    if(y.y==0&&y.x==0)return false;
    if(z.x==0&&z.y==0)return false;
    if(abs(y.x)+abs(y.y)!=1)return false;
    if(abs(z.x)+abs(z.y)!=1)return false;
    if(abs(z.x)==abs(y.x)&&abs(y.y)==abs(z.y))return false;
    return true;
}
Vector x[5],y[5];
int main(){
    int T;
    cin>>T;
    for(;T--;){
        for(int i=1;i<=3;i++){
            cin>>x[i].x>>x[i].y;
        }
        x[4]=x[2]+x[3]-x[1];
        Vector X=x[2]-x[1],Y=x[3]-x[1];
        bool Bo=true;
        for(int i=1;i<=3;i++){
            cin>>y[i].x>>y[i].y;
            auto [bo,v] = New(X,Y,y[i]);
            if(!bo)Bo=false;
            else y[i]=v;
        }
        if(!Bo){puts("No");continue;}
        puts((judge(y[1],y[2],y[3])||judge(y[2],y[1],y[3])||judge(y[3],y[2],y[1]))&&check(y[1],y[2],y[3])?"Yes":"No");
    }
    return 0;
}
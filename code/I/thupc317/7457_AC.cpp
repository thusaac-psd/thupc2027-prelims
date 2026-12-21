#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Vector{
    __int128 x,y;
    inline Vector operator - (const Vector&p)const{
        return {x-p.x,y-p.y};
    }
    inline Vector operator * (const __int128&v)const{
        return {x*v,y*v};
    }
    inline Vector operator + (const Vector&p)const{
        return {x+p.x,y+p.y};
    }
    inline bool operator == (Vector v){
        return x==v.x&&y==v.y;
    }
};
inline __int128 Abs(__int128 x){
    return x<0?-x:x;
}
inline pair<bool,Vector> New(Vector X, Vector Y,Vector v){
    __int128 det = X.x*Y.y-X.y*Y.x;
    Vector vv = {v.x*Y.y-v.y*Y.x, -v.x*X.y+v.y*X.x};
    if(vv.x%Abs(det)!=0)return {0,{0,0}};
    if(vv.y%Abs(det)!=0)return {0,{0,0}};
    assert(X*(vv.x/det)+Y*(vv.y/det)==v);
    return{1,{vv.x/det,vv.y/det}};
}
inline bool check(Vector x, Vector y, Vector z){
    return (((x.x-x.y)%3)==0)&&(((y.x-y.y)%3+3)%3==1)&&(((z.x-z.y)%3+3)%3==2);
}
Vector x[5],y[5];
int main(){
    int T;
    cin>>T;
    for(;T--;){
        for(int i=1;i<=3;i++){
            int xx,yx;
            cin>>xx>>yx;
            x[i]={xx,yx};
        }
        Vector X=x[2]-x[1],Y=x[3]-x[1];
        bool Bo=true;
        for(int i=1;i<=3;i++){
            int xx,yx;
            cin>>xx>>yx;
            y[i]={xx,yx};
            pair<bool,Vector> a = New(X,Y,y[i]-x[1]);
            bool bo=a.first;
            if(!bo)Bo=false;
            else y[i]=a.second;
        }
        if(!Bo){puts("No");continue;}
        if(!check(y[1],y[2],y[3])){
            puts("No");
            continue;
        }
        if((y[2]-y[1])==Vector{1,0}&&(y[3]-y[1])==Vector{0,1}){puts("Yes");continue;}
        if((y[3]-y[1])==Vector{-1,0}&&(y[2]-y[1])==Vector{0,-1}){puts("Yes");continue;}

        if((y[1]-y[3])==Vector{1,0}&&(y[2]-y[3])==Vector{0,1}){puts("Yes");continue;}
        if((y[2]-y[3])==Vector{-1,0}&&(y[1]-y[3])==Vector{0,-1}){puts("Yes");continue;}

        if((y[3]-y[2])==Vector{1,0}&&(y[1]-y[2])==Vector{0,1}){puts("Yes");continue;}
        if((y[1]-y[2])==Vector{-1,0}&&(y[3]-y[2])==Vector{0,-1}){puts("Yes");continue;}

        puts("No");
    }
    return 0;
}
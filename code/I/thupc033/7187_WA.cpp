#include<bits/stdc++.h>
using namespace std;
#define int __int128
long long t,x[15],y[15];
bool sm(){
    if(y[5]-y[4]==y[2]-y[1]&&y[6]-y[5]==y[3]-y[2]&&y[6]-y[4]==y[3]-y[1]){

    }else{
        return 0;
    }
    if(x[5]-x[4]==x[2]-x[1]&&x[6]-x[5]==x[3]-x[2]&&x[6]-x[4]==x[3]-x[1]){

    }else{
        return 0;
    }
    int ym1=y[3]+y[3]-y[1]-y[2];
    int ym2=y[3]-y[1]+y[2]-y[1];
    int xm1=x[3]+x[3]-x[1]-x[2];
    int xm2=x[3]-x[1]+x[2]-x[1];
    int dx=x[4]-x[1];
    int dy=y[4]-y[1];
    int k=xm2*ym1-xm1*ym2;
    int B=ym1*dx-xm1*dy;
    if(k==0){
        if(B==0){
            if(xm1==0){
                if(dx==0)return 1;
                return 0;
            }
            if(dx%xm1==0){
                return 1;
            }else{
                return 0;
            }
        }else{
            return 0;
        }
    }else{
        if(B%k!=0){
            return 0;
        }
        int b=B/k;
        int p=dx-b*xm2;
        if(xm1==0){
            if(p==0)return 1;
            return 0;
        }
        if(p%xm1==0){
            return 1;
        }
        return 0;
    }
}
bool solve(){
    int fl=0;
    if(sm()){
        fl=1;
    }
    int tx=x[1], ty=y[1];
    x[1]=x[2]+x[3]-x[1];
    y[1]=y[2]+y[3]-y[1];
    if(sm()){
        fl=1;
    }
    x[1]=tx; y[1]=ty;
    tx=x[2], ty=y[2];
    x[2]=x[1]+x[3]-x[2];
    y[2]=y[1]+y[3]-y[2];
    if(sm()){
        fl=1;
    }
    x[2]=tx; y[2]=ty;
    tx=x[1], ty=y[1];
    x[1]=x[2]+x[3]-x[1];
    y[1]=y[2]+y[3]-y[1];
    if(sm()){
        fl=1;
    }
    x[1]=tx; y[1]=ty;
    tx=x[2], ty=y[2];
    x[2]=x[1]+x[3]-x[2];
    y[2]=y[1]+y[3]-y[2];
    if(sm()){
        fl=1;
    }
    x[2]=tx; y[2]=ty;
    tx=x[1], ty=y[1];
    x[1]=x[2]+x[3]-x[1];
    y[1]=y[2]+y[3]-y[1];
    if(sm()){
        fl=1;
    }
    x[1]=tx; y[1]=ty;
    if(fl){
        return 1;
    }else{
        return 0;
    }
}
signed main(){
    scanf("%lld",&t);
    while(t--){
        for(int i=1;i<=6;i++){
            scanf("%lld %lld",&x[i],&y[i]);
        }
        if(solve()) cout << "Yes\n";
        else cout << "No\n";
    }
}
#include<bits/stdc++.h>
using namespace std;
#define int long long
int t,x[15],y[15];
int dis(int X1,int Y1,int X2,int Y2){
    return (X1-X2)*(X1-X2)+(Y1-Y2)*(Y1-Y2);
}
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
    if(k){
        if(B%k!=0)return 0;
        int b=B/k;
        if((dx-b*xm2)%xm1!=0)return 0;
        // int a=(dx-b*xm2)/xm1;
        // if(a*xm1+b*xm2!=dx)return 0;
        return 1;
    }else{
        if(B==0){
            if(dx%xm1==0)return 1;
            return 0;
        }else{
            return 0;
        }
    }
}
signed main(){
    scanf("%lld",&t);
    while(t--){
        for(int i=1;i<=6;i++){
            scanf("%lld %lld",&x[i],&y[i]);
        }
        int fl=0;
        if(sm()){
            fl=1;
        }
        x[1]=x[2]+x[3]-x[1];
        y[1]=y[2]+y[3]-y[1];
        if(sm()){
            fl=1;
        }
        x[2]=x[1]+x[3]-x[2];
        y[2]=y[1]+y[3]-y[2];
        if(sm()){
            fl=1;
        }
        x[1]=x[2]+x[3]-x[1];
        y[1]=y[2]+y[3]-y[1];
        if(sm()){
            fl=1;
        }
        x[2]=x[1]+x[3]-x[2];
        y[2]=y[1]+y[3]-y[2];
        if(sm()){
            fl=1;
        }
        x[1]=x[2]+x[3]-x[1];
        y[1]=y[2]+y[3]-y[1];
        if(sm()){
            fl=1;
        }
        if(fl){
            printf("Yes\n");
        }else{
            printf("No\n");
        }
    }
}
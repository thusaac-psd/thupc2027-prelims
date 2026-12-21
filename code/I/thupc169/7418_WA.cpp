#include<bits/stdc++.h>

using namespace std;
long long x[15],y[15];
bool check(){
    for(int i=2;i<=6;i++)x[i]-=x[1],y[i]-=y[1];
    x[1]=y[1]=0;
    if(x[2]==0){
        swap(x[2],x[3]);swap(y[2],y[3]);
        swap(x[5],x[6]);swap(y[5],y[6]);
    }
    if((x[4]-(__int128)(y[4]*x[2]-x[4]*y[2])/(y[3]*x[2]-x[3]*y[2])*x[3])%x[2]==0&&(y[4]*x[2]-x[4]*y[2])%(y[3]*x[2]-x[3]*y[2])==0){
        __int128 A=(x[4]-(__int128)(y[4]*x[2]-x[4]*y[2])/(y[3]*x[2]-x[3]*y[2])*x[3])/x[2],B=(y[4]*x[2]-x[4]*y[2])/(y[3]*x[2]-x[3]*y[2]);
        if(((B-A)%3+3)%3==0){
            if(x[4]+x[2]==x[5]&&y[4]+y[2]==y[5]&&x[4]+x[3]==x[6]&&y[4]+y[3]==y[6])return true;
            if(x[4]-x[3]==x[5]&&y[4]-y[3]==y[5]&&x[4]-x[2]==x[6]&&y[4]-y[2]==y[6])return true;
            
            if(x[4]-x[3]==x[5]&&y[4]-y[3]==y[5]&&x[4]+x[2]-x[3]==x[6]&&y[4]+y[2]-y[3]==y[6])return true;
            if(x[4]-x[3]==x[5]&&y[4]-y[3]==y[5]&&x[4]+x[2]-x[3]==x[6]&&y[4]+y[2]-y[3]==y[6])return true;
            
            if(x[4]-x[2]+x[3]==x[5]&&y[4]-y[2]+y[3]==y[5]&&x[4]+x[3]==x[6]&&y[4]+y[3]==y[6])return true;
            if(x[4]-x[2]+x[3]==x[5]&&y[4]-y[2]+y[3]==y[5]&&x[4]-x[2]==x[6]&&y[4]-y[2]==y[6])return true;
        }
    }
    return false;
}
void Solve(){
    for(int i=1;i<=6;i++)scanf("%lld%lld",&x[i],&y[i]);
    if(check()){
        puts("Yes");
        return;
    }
    puts("No");
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--)Solve();
    return 0;
}

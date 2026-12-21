#include<bits/stdc++.h>
using namespace std;
#define int __int128
#define fir first
#define sec second
template <class TT>
using vc=vector<TT>;

long long t;
vc<long long> x(15), y(15);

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
    int c1=x[4]-x[1], c2=y[4]-y[1];
    int k=xm1*ym2-xm2*ym1;
    int a1=xm1, a2=ym1, b1=xm2, b2=ym2;
    // xm1 * x + xm2 * y = dx
    // ym1 * x + ym2 * y = dy
    // xm1 * ym1 * x + xm2 * ym1 * y = d * ym1
    // for(int i=1;i <= 6;i++){
    //     cerr << x[i] << " " << y[i] << "\n";
    // }
    // cerr << (long long)k << " " << (long long)xm1 << " " << (long long)xm2 << " " << (long long)ym1 << " " << (long long)ym2 << " " << (long long)d << "\n";
    if(k==0){
        if(xm2*c2 == ym2*c1) return 1;
        else return 0;
    }else{
        if((a1*c2-a2*c1) % k == 0 && (b2*c1-b1*c2) % k == 0) return 1;
        else return 0;
    }
}
bool solve(){
    int fl=0;
    if(sm()){
        fl=1;
    }
    // int tx=x[1], ty=y[1];
    x[1]=x[2]+x[3]-x[1];
    y[1]=y[2]+y[3]-y[1];
    if(sm()){
        fl=1;
    }
    // x[1]=tx; y[1]=ty;
    // tx=x[2], ty=y[2];
    x[2]=x[1]+x[3]-x[2];
    y[2]=y[1]+y[3]-y[2];
    if(sm()){
        fl=1;
    }
    // x[2]=tx; y[2]=ty;
    // tx=x[1], ty=y[1];
    x[1]=x[2]+x[3]-x[1];
    y[1]=y[2]+y[3]-y[1];
    if(sm()){
        fl=1;
    }
    // x[1]=tx; y[1]=ty;
    // tx=x[2], ty=y[2];
    x[2]=x[1]+x[3]-x[2];
    y[2]=y[1]+y[3]-y[2];
    if(sm()){
        fl=1;
    }
    // x[2]=tx; y[2]=ty;
    // tx=x[1], ty=y[1];
    x[1]=x[2]+x[3]-x[1];
    y[1]=y[2]+y[3]-y[1];
    if(sm()){
        fl=1;
    }
    // x[1]=tx; y[1]=ty;
    if(fl){
        return 1;
    }else{
        return 0;
    }
}
signed main(){
    srand(time(NULL));
    scanf("%lld",&t);
    while(t--){
        for(int i=1;i<=6;i++){
            scanf("%lld %lld",&x[i],&y[i]);
        }
        if(solve()) cout << "Yes\n";
        else cout << "No\n";
    }
    exit(0);
    while(1){
        while((y[1]-y[2])*(x[3]-x[2]) == (y[3]-y[2])*(x[1]-x[2])){
            x[1]=rand()%(200000)-100000;
            x[2]=rand()%(200000)-100000;
            x[3]=rand()%(200000)-100000;
            y[1]=rand()%(200000)-100000;
            y[2]=rand()%(200000)-100000;
            y[3]=rand()%(200000)-100000;
            x[4]=x[1];
            y[4]=y[1];
            x[5]=x[2];
            y[5]=y[2];
            x[6]=x[3];
            y[6]=y[3];
        }
        // cerr << "1\n";
        vc<int> vec;
        for(int i=1;i <= 10000;i++){
            int c=rand();
            if(c % 3 == 0){
                x[4]=x[5]+x[6]-x[4];
                y[4]=y[5]+y[6]-y[4];
            }
            else if(c % 3 == 1){
                x[5]=x[4]+x[6]-x[5];
                y[5]=y[4]+y[6]-y[5];
            }
            else if(c % 3 == 2){
                x[6]=x[4]+x[5]-x[6];
                y[6]=y[4]+y[5]-y[6];
            }
            vec.push_back(c%3);
        }
        if(!solve()){
            cerr << solve() << "\n";
            for(int i=1;i <= 6;i++){
                cerr << x[i] << " " << y[i] << "\n";
            }
            for(int x : vec) cout << (long long)x << " ";
            cout << "\n";
            break;
        }
    }
}
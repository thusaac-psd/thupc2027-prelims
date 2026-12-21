#include <bits/stdc++.h>
#define int long long
using namespace std;
int T, rk[3];

template<typename type>
inline void read(type &x){
    x=0;bool flag(0);char ch=getchar();
    while(!isdigit(ch)) flag=ch=='-',ch=getchar();
    while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    flag?x=-x:0;
}
template<typename type>
inline void write(type x){
    x<0?x=-x,putchar('-'):0;static short Stack[50],top(0);
    do Stack[++top]=x%10,x/=10; while(x);
    while(top) putchar(Stack[top--]|48);
    putchar('\n');
}
struct point{
    int x, y;
} d1[3], d2[3];

bool cmp(int i, int j){
    if(d1[j].x - d1[i].x != d2[rk[j]].x - d2[rk[i]].x) return 0;
    if(d1[j].y - d1[i].y != d2[rk[j]].y - d2[rk[i]].y) return 0;
    return 1;
}
void trans1(){
    swap(rk[1], rk[2]);
    swap(rk[1], rk[3]);
}
void trans2(){
    swap(rk[2], rk[3]);
    swap(rk[2], rk[1]);
}
bool check(){
    for( int i = 0; i < 3; i++ ) rk[i] = i;
    do{
        bool flag = 1;
        for( int i = 0; i < 3; i++ ){
            if(cmp(i, (i + 1) % 3)){
                flag = 0;
                break;
            }
        }
        if(!flag) continue;
        point a = {d2[rk[2]].x - d2[rk[1]].x, d2[rk[2]].y - d2[rk[1]].y};
        point b = {d2[rk[3]].x - d2[rk[2]].x, d2[rk[3]].y - d2[rk[2]].y};
        // a.x * p1 + b.x * p2 = d2[rk[1]].x - d1[1].x;
        // a.y * p1 + b.y * p2 = d2[rk[1]].y - d1[1].y;
        int w1 = (d2[rk[1]].x - d1[1].x) * a.y;
        int w2 = (d2[rk[1]].y - d1[1].y) * a.x;
        int w = w1 - w2;
        int coe = b.x * a.y - b.y * a.x;
        // if(!coe) continue;
        // if(w % coe) continue;
        // int p2 = w / coe;
        // int p1 = 0;
        // if(a.x){
        //     int sheng = d2[rk[1]].x - d1[1].x - b.x * p2;
        //     if(sheng % a.x) continue;
        //     p1 = sheng / a.x;
        // }
        // if(a.y){
        //     int sheng = d2[rk[1]].y - d1[1].y - b.y * p2;
        //     if(sheng % a.y) continue;
        //     p1 = sheng / a.y;
        // }
        // p1 = (p1 % 3 + 3) % 3, p2 = (p2 % 3 + 3) % 3;
        // while(p1--) trans1();
        // while(p2--) trans2();
        // if(rk[1] == 1 && rk[2] == 2 && rk[3] == 3) return 1;
    }while(next_permutation(rk, rk + 3));
    return 0;
}

signed main(){
    read(T);
    while(T--){
        for( int i = 0; i < 3; i++ ){
            read(d1[i].x);
            read(d1[i].y);
        }
        for( int i = 0; i < 3; i++ ){
            read(d2[i].x);
            read(d2[i].y);
        }
        if(check()) puts("Yes");
        else{
            d2[1].x = d2[2].x + d2[3].x - d2[1].x;
            d2[1].y = d2[2].y + d2[3].y - d2[1].y;
            if(check()) puts("Yes");
            else puts("No");
        }
    }
    return 0;
}
// 操作可逆
// 1 0 0   0 1 0
// 1 1 0    
// 1 1 2
// 2 1 2
// 2 3 2
// 3 3 2
// 3 3 4

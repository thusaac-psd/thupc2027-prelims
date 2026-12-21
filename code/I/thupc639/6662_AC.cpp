#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define int long long
namespace gtx{
//	Fast IO
    void read(int &x){
        x = 0;int h = 1;char tmp;
        do{tmp=getchar();if(tmp=='-')h*=-1;}while(!isdigit(tmp));
        while(isdigit(tmp)) x*=10,x+=tmp-'0',tmp=getchar();
        x*=h;
    }
    void read(char &x){do{x=getchar();}while(x==' '||x=='\n'||x=='\r');}
    void write(char x){putchar(x);}
    void write(int x){
        if(x<0) putchar('-'),x=-x;int st[200]={0},tot=0;
        do st[++tot]=x%10,x/=10; while(x);
        while(tot){putchar(st[tot--]+'0');}
    }
    void write(int x,char y){write(x);write(y);}
#ifndef int
    void read(long long &x){
        x = 0;int h = 1;char tmp;
        do{tmp=getchar();if(tmp=='-')h*=-1;}while(!isdigit(tmp));
        while(isdigit(tmp)) x*=10,x+=tmp-'0',tmp=getchar();
        x*=h;
    }
    void write(long long x){
        if(x<0) putchar('-'),x=-x;int st[200]={0},tot=0;
        do st[++tot]=x%10,x/=10; while(x);
        while(tot){putchar(st[tot--]+'0');}
    }
    void write(long long x,char y){write(x);write(y);}
#endif
    struct dot{
        int x,y;
    }A,B,C,P,Q,R;
    struct vector2{
        int x,y;
        vector2(){
            x = 0;
            y = 0;
        }
        vector2(dot a,dot b){
            x = b.x-a.x;
            y = b.y-a.y;
        }
        vector2(int a,int b){
            x = a;
            y = b;
        }
    }AB,BA,AC,CA,BC,CB,PQ,QR,RP;
    void read(dot&a){
        read(a.x);
        read(a.y);
    }
//    https://wenku.csdn.net/answer/2d8f8884430342ceb8ba8307b8de3dce
    bool FCZ(int num1x,int num1y,int sum1,int num2x,int num2y,int sum2){
        //方程一为       num1x*x+num1y * y = sum1
        //同理方程二为   num2x*x+num2y * y = sum2
        //system"puase";
        
//        float num3 = ;         //num3是为了让x前的系数相同，再计算y的值
//        int val = num1y - num1x * num2y / num2x ;  //y之间的差值
//        int val2 = sum1 - sum2 * num1x / num2x;         //sum是指之间系数差值
        
        int det = num1x * num2y - num2x * num1y; // 计算行列式的值
        if (det == 0) { // 判断行列式是否为0
            return false;
            cout << "方程无解或有无穷多解！" << endl;
        } else { // 行列式不为0，方程有唯一解
            if((sum1 * num2y - sum2 * num1y)%det!=0) return false;
            if((num1x * sum2 - num2x * sum1)%det!=0) return false;
            int x = (sum1 * num2y - sum2 * num1y) / det;
            int y = (num1x * sum2 - num2x * sum1) / det;
//            cout << "方程的解为：" << endl;
//            cout << "x = " << x << endl;
//            cout << "y = " << y << endl;
        }
//        if(num1x==0) return false;
//        if((num1y * num2x - num1x * num2y )==0) return false;
//        if((sum1 * num2x - sum2 * num1x )%(num1y * num2x - num1x * num2y )!=0){
//            return false;
//        }
//        int y = (sum1 * num2x - sum2 * num1x ) / (num1y * num2x - num1x * num2y );
//        if((sum1 - num1y * y)%num1x!=0) return false;          //
//        int x = (sum1 - num1y * y) / num1x;
////        cout <<x <<" " << y << endl;
        return true;
    }
    vector2 operator + (vector2 a ,vector2 b){
        return vector2(a.x+b.x,a.y+b.y);
    }
    bool operator == (vector2 a,vector2 b){
        return a.x==b.x&&a.y==b.y;
    }
    signed main(){
        read(A);
        read(B);
        read(C);
        AB = vector2(A,B);
        BA = vector2(B,A);
        AC = vector2(A,C);
        CA = vector2(C,A);
        BC = vector2(B,C);
        CB = vector2(C,B);
        read(P);read(Q);read(R);
        vector2 A1 = AC+BC;
        vector2 A2 = AB+AC;
        if(!FCZ(A1.x,A2.x,A.x-P.x,A1.y,A2.y,A.y-P.y)) return puts("No");
        vector2 B1 = BC+BA;
        vector2 B2 = BC+AC;
        if(!FCZ(B1.x,B2.x,B.x-Q.x,B1.y,B2.y,B.y-Q.y)) return puts("No");
        if(!FCZ(A1.x,A2.x,C.x-R.x,A1.y,A2.y,C.y-R.y)) return puts("No");
        PQ = vector2(P,Q);
        QR = vector2(Q,R);
        RP = vector2(R,P);
        if(PQ==AB&&QR==BC&&RP==CA) return puts("Yes");
        if(PQ==BA&&QR==BC&&RP==CA) return puts("Yes");
        if(PQ==AB&&QR==CB&&RP==CA) return puts("Yes");
        if(PQ==AB&&QR==BC&&RP==AC) return puts("Yes");
        if(PQ==BA&&QR==CB&&RP==CA) return puts("Yes");
        if(PQ==AB&&QR==CB&&RP==AC) return puts("Yes");
        if(PQ==BA&&QR==BC&&RP==AC) return puts("Yes");
        if(PQ==BA&&QR==CB&&RP==AC) return puts("Yes");

        if(PQ==AB&&QR==CA&&RP==BC) return puts("Yes");
        if(PQ==BA&&QR==CA&&RP==BC) return puts("Yes");
        if(PQ==AB&&QR==CA&&RP==CB) return puts("Yes");
        if(PQ==AB&&QR==AC&&RP==BC) return puts("Yes");
        if(PQ==BA&&QR==CA&&RP==CB) return puts("Yes");
        if(PQ==AB&&QR==AC&&RP==CB) return puts("Yes");
        if(PQ==BA&&QR==AC&&RP==BC) return puts("Yes");
        if(PQ==BA&&QR==AC&&RP==CB) return puts("Yes");
        
        if(PQ==BC&&QR==AB&&RP==CA) return puts("Yes");
        if(PQ==BC&&QR==BA&&RP==CA) return puts("Yes");
        if(PQ==CB&&QR==AB&&RP==CA) return puts("Yes");
        if(PQ==BC&&QR==AB&&RP==AC) return puts("Yes");
        if(PQ==CB&&QR==BA&&RP==CA) return puts("Yes");
        if(PQ==CB&&QR==AB&&RP==AC) return puts("Yes");
        if(PQ==BC&&QR==BA&&RP==AC) return puts("Yes");
        if(PQ==CB&&QR==BA&&RP==AC) return puts("Yes");

        if(PQ==BC&&QR==CA&&RP==AB) return puts("Yes");
        if(PQ==BC&&QR==CA&&RP==BA) return puts("Yes");
        if(PQ==CB&&QR==CA&&RP==AB) return puts("Yes");
        if(PQ==BC&&QR==AC&&RP==AB) return puts("Yes");
        if(PQ==CB&&QR==CA&&RP==BA) return puts("Yes");
        if(PQ==CB&&QR==AC&&RP==AB) return puts("Yes");
        if(PQ==BC&&QR==AC&&RP==BA) return puts("Yes");
        if(PQ==CB&&QR==AC&&RP==BA) return puts("Yes");
        
        if(PQ==CA&&QR==AB&&RP==BC) return puts("Yes");
        if(PQ==CA&&QR==BA&&RP==BC) return puts("Yes");
        if(PQ==CA&&QR==AB&&RP==CB) return puts("Yes");
        if(PQ==AC&&QR==AB&&RP==BC) return puts("Yes");
        if(PQ==CA&&QR==BA&&RP==CB) return puts("Yes");
        if(PQ==AC&&QR==AB&&RP==CB) return puts("Yes");
        if(PQ==AC&&QR==BA&&RP==BC) return puts("Yes");
        if(PQ==AC&&QR==BA&&RP==CB) return puts("Yes");
        
        if(PQ==CA&&QR==BC&&RP==AB) return puts("Yes");
        if(PQ==CA&&QR==BC&&RP==BA) return puts("Yes");
        if(PQ==CA&&QR==CB&&RP==AB) return puts("Yes");
        if(PQ==AC&&QR==BC&&RP==AB) return puts("Yes");
        if(PQ==CA&&QR==CB&&RP==BA) return puts("Yes");
        if(PQ==AC&&QR==CB&&RP==AB) return puts("Yes");
        if(PQ==AC&&QR==BC&&RP==BA) return puts("Yes");
        if(PQ==AC&&QR==CB&&RP==BA) return puts("Yes");
        puts("No");
        
//        FCZ(3,4,11,5,5,15);
        return 0;
    }
}
signed main(){
//	freopen("qsy.in","r",stdin);
//	freopen("qsy.out","w",stdout);
//	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int T = 1;
	gtx::read(T);
    while(T--) gtx::main();
    return 0;
}
/*
g++ qsy.cpp -o qsy -std=c++14 "-Wl,--stack=1000000000";./qsy
*/

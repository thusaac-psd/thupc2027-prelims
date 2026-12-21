#include<bits/stdc++.h>
using namespace std;
// #define endl '\n'
//#define int long long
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
    signed main(){
        int n;
    	cin >> n;
        cout <<n-1 << endl;
        for(int i = 1;i<n;i++){
            cout << i << " " << i << endl;
        }
        string x;
        cin >> x;
        for(int i = 1;i<n;i++){
            if(x[i-1]=='1'){
                cout << i << endl;
                return 0;
            }
        }
        cout << n << endl;
        return 0;
    }
}
signed main(){
//	freopen("qsy.in","r",stdin);
//	freopen("qsy.out","w",stdout);
//	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int T = 1;
//	gtx::read(T);
    while(T--) gtx::main();
    return 0;
}
/*
g++ qsy.cpp -o qsy -std=c++14 "-Wl,--stack=1000000000";./qsy
*/
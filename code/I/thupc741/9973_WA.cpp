//
// Created by weirh on 2026/12/13.
//
#include<bits/stdc++.h>
#define int long long
using namespace std;
int dis[5];
int d[5];
int dist2(int a,int b,int x,int y) {
    return (a-x)*(a-x)+(b-y)*(b-y);
}
int q(int a,int b,int x,int y,int n,int m) {
    double k=1.0*(1.0*b-1.0*y)/(1.0*a-1.0*x);
    double cs=1.0*b+1.0*k*(1.0*n-1.0*a);
    if (a<x) {
        if (cs<1.0*m) return 1;
        else return 0;
    }else {
        if (cs<1.0*m) return 0;
        else return 1;
    }
}//left
int change[10][5]={{0,0,0,0},{0,1,2,3},{0,1,3,2},{0,2,1,3},{0,2,3,1},{0,3,2,1},{0,3,1,2}};
int times[10]={0,0,1,1,0,1,0};
signed main() {
    int T;
    cin>>T;
    while (T--) {
        int x1,x2,x3,y,y2,y3;
        cin>>x1>>y>>x2>>y2>>x3>>y3;
        dis[1]=dist2(x1,y,x2,y2);
        dis[2]=dist2(x1,y,x3,y3);
        dis[3]=dist2(x2,y2,x3,y3);
        int t1;
        if (x1!=x2) t1=q(x1,y,x2,y2,x3,y3);
        else{
            if (y<y2) {
                if (x3<x1) t1=1;
                else t1=0;
            }else {
                if (x3<x1) t1=0;
                else t1=1;
            }
        }
        cin>>x1>>y>>x2>>y2>>x3>>y3;
        d[1]=dist2(x1,y,x2,y2);
        d[2]=dist2(x1,y,x3,y3);
        d[3]=dist2(x2,y2,x3,y3);
        int t2;
        if (x1!=x2) t2=q(x1,y,x2,y2,x3,y3);
        else {
            if (y<y2) {
                if (x3<x1) t1=1;
                else t1=0;
            }else {
                if (x3<x1) t1=0;
                else t1=1;
            }
        }
        int done=0;
        for (int i=1;i<=6;i++) {
            int flag=1;
            for (int j=1;j<=3;j++) {
                if (dis[change[i][j]]!=d[j]) {
                    flag=0;
                    break;
                }
            }
            if (flag) {
                if ((times[i] && t1!=t2)||(
                    !times[i] && t1==t2)) {
                    cout<<"yes\n";
                    done=1;
                    break;
                }
            }
        }
        if (done==0) cout<<"no\n";
    }
}
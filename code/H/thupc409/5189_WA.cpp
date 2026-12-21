/*
Author:Ehundategh
Date:2026/12/13
Name:H.cpp
You steal,I kill.
*/
#include <cstdio>
#include <cstring>
#include <algorithm>
#define MAXN 2000100
using namespace std;

int n,T;
int a[MAXN];

int Head[MAXN],Total=0,In1,In2;
long long f[MAXN][3];
long long V[MAXN][3];

struct edge {
    int Ed,Next;
}Edge[MAXN<<1];

void Edge_Add(int St,int Ed) {
    Edge[++Total]={Ed,Head[St]}; Head[St]=Total;
}

void DFS(int Now,int From) {
    f[Now][0]=abs(a[Now]);f[Now][1]=max(-a[Now],0);f[Now][2]=max(a[Now],0);
    V[Now][0]=0;
    V[Now][1]=max(a[Now],0);
    V[Now][2]=min(a[Now],0);
    for (int i=Head[Now];i;i=Edge[i].Next) {
        int To=Edge[i].Ed;
        if (To==From) continue;
        DFS(To,Now);
        f[Now][0]+=min(f[To][0],min(f[To][1]+V[To][1],f[To][2]-V[To][2]));
        f[Now][1]+=max(V[To][1]-V[Now][1],0ll)+f[To][1]; V[Now][1]=max(V[To][1],V[Now][1]);
        f[Now][2]+=max(V[Now][2]-V[To][2],0ll)+f[To][2]; V[Now][2]=min(V[To][2],V[Now][2]);
    }
    return ;
}

void Solve() {
    Total=0;
    scanf("%d",&n);
    for (int i=1;i<=n;i++) scanf("%d",&a[i]),Head[i]=0;
    for (int i=1;i<=n-1;i++) {
        scanf("%d%d",&In1,&In2);
        Edge_Add(In1,In2);Edge_Add(In2,In1);
    }
    DFS(1,1);
    printf("%lld\n",min(f[1][0],min(f[1][1]+V[1][1],f[1][2]-V[1][2])));
    return ;
}

int main() {
    scanf("%d",&T);
    while (T-->0) Solve();
    return 0;
}
/*
Author:Ehundategh
Date:2026/12/13
Name:F.cpp
You steal,I kill.
*/
#include <vector>
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

int n,T;
long long Sum=0,Line[200010],Copy;
int Count[110][110],cnt=0,Top2,Top3;
vector <int> Pos[110][110];

struct ret {
    int d,a,b,c=0;
}Ans[200010];

void Print() {
    for (int i=0;i<=Top3;i++) {
        for (int j=0;j<=Top2;j++) {
            printf("%d ",Count[i][j]);
        }
        puts("");
    }
}

bool DFS(int Floor,int j,int Need) {
    bool Tag=1;
    if (Count[Floor][j]<Need) {
        if (j<0||Need>n) return false;
        Tag=DFS(Floor,j-1,(Need-Count[Floor][j])*2);
    }
    if (!Tag) return false;
    int End=Count[Floor][j]+1-Need;
    for (int k=Count[Floor][j]-1;k>=End;k-=2) {
        Ans[++cnt]={2,Pos[Floor][j][k],Pos[Floor][j][k-1],0};
        Count[Floor][j]-=2;Count[Floor][j+1]++;
        Pos[Floor][j+1].push_back(min(Pos[Floor][j][k],Pos[Floor][j][k-1]));
        Pos[Floor][j].pop_back(); Pos[Floor][j].pop_back();
    }
    return true;
}


void Solve() {
    memset(Count,0,sizeof(Count));
    for (int i=0;i<=80;i++) {
        for (int j=0;j<=80;j++) Pos[i][j].clear();
    }
    Sum=0;cnt=0;
    scanf("%d",&n);
    int two=0,three=0;
    for (int i=1;i<=n;i++) {
        scanf("%lld",&Line[i]); Sum+=Line[i];
    }
    Copy=Sum;
    while (Copy%2==0) Copy/=2,two++;
    while (Copy%3==0) Copy/=3,three++;
    Top2=two,Top3=three;
    Sum/=Copy;
    for (int i=1;i<=n;i++) {
        if (Line[i]%Copy!=0){puts("No");return;}
        Line[i]/=Copy; two=three=0;
        while (Line[i]%2==0) Line[i]/=2,two++;
        while (Line[i]%3==0) Line[i]/=3,three++;
        Pos[three][two].push_back(i);
        Count[three][two]++;
    }
    for (int i=0;i<Top3;i++) {
        for (int j=Top2;j>=0;j--) {
            if (Count[i][j]!=0) {
                if (Count[i][j]%3!=0) {
                    bool Tag=1;
                    Tag=DFS(i,j-1,(3-Count[i][j]%3)*2);
                    if (!Tag){puts("No");return;}
                }
                for (int k=Pos[i][j].size()-1;k>0;k-=3) {
                    Ans[++cnt]={3,Pos[i][j][k],Pos[i][j][k-1],Pos[i][j][k-2]};
                    Count[i+1][j]++; Pos[i+1][j].push_back(min(Pos[i][j][k],min(Pos[i][j][k-1],Pos[i][j][k-2])));
                    Pos[i][j].pop_back();Pos[i][j].pop_back();Pos[i][j].pop_back();
                    Count[i][j]-=3;
                }
            }
        }
    }
    bool Flag=1;
    if (Count[Top3][Top2]==0) Flag=DFS(Top3,Top2,1);
    if (!Flag) {puts("No");return;}
    puts("Yes");
    printf("%d\n",cnt);
    for (int i=1;i<=cnt;i++) {
        if (Ans[i].c==0) printf("%d %d %d\n",Ans[i].d,Ans[i].a,Ans[i].b);
        else printf("%d %d %d %d\n",Ans[i].d,Ans[i].a,Ans[i].b,Ans[i].c);
    }
    return ;
}

int main() {
    scanf("%d",&T);
    while (T-->0) Solve();
    return 0;
}
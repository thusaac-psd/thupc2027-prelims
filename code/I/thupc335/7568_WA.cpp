#include<bits/stdc++.h>
using namespace std;
int T,n;
long long px[4],py[4];
long long qx[4],qy[4];
long long S(long long ax,long long ay,long long bx,long long by){
    return ax*by-bx*ay;
}
int typ[3][3]={{0,2,2},
               {2,1,-1},
               {2,-1,1}};
int cnt[2][2][2][2][2][2];
int l,r;
long long q[110][6];
int main(){
    scanf("%d",&T);
    while(T--){
        for(int i=1;i<=3;++i)
            scanf("%lld%lld",&px[i],&py[i]);
        for(int i=1;i<=3;++i)
            scanf("%lld%lld",&qx[i],&qy[i]);
        if(abs(S(px[1]-px[2],py[1]-py[2],px[1]-px[3],py[1]-py[3]))!=
           abs(S(qx[1]-qx[2],qy[1]-qy[2],qx[1]-qx[3],qy[1]-qy[3]))){
            printf("No\n");
            continue;
        }int tag=0;
        for(int i=1;i<=3;++i)
            if((S(qx[i]-px[1],qy[i]-py[1],px[3]-px[1],py[3]-py[1])%
            abs(S(px[1]-px[2],py[1]-py[2],px[1]-px[3],py[1]-py[3])))!=0){
                tag=1;
                break;
            }
            else if((S(px[2]-px[1],py[2]-py[1],qx[i]-px[1],qy[i]-py[1])%
                 abs(S(px[1]-px[2],py[1]-py[2],px[1]-px[3],py[1]-py[3])))!=0){
                tag=1;
                break;
            }
        if(tag){
            printf("No\n");
            continue;
        }
        int cola=(S(px[1]-px[2],py[1]-py[2],px[1]-px[3],py[1]-py[3])%3+3)%3,colb=(S(qx[1]-qx[2],qy[1]-qy[2],qx[1]-qx[3],qy[1]-qy[3])%3+3)%3;
        if(typ[cola][colb]==2){
            printf("No\n");
            continue;
        }
        int typax=((px[1]+px[2]+px[3])%3+3)%3,typbx=((qx[1]+qx[2]+qx[3])%3+3)%3;
        int typay=((py[1]+py[2]+py[3])%3+3)%3,typby=((qy[1]+qy[2]+qy[3])%3+3)%3;
        if(typ[typax][typbx]!=typ[cola][colb]||typ[typay][typby]!=typ[cola][colb]){
            printf("No\n");
            continue;
        }
        int tima=0;
        for(int i=1;i<=3;++i)
            if(((px[i]+py[i])%2+2)%2==((qx[i]+qy[i])%2+2)%2)++tima;
        if((((px[1]+py[1])%2+2)%2+((px[2]+py[2])%2+2)%2+((px[3]+py[3])%2+2)%2)%2==0){
            if(tima!=3){
                printf("No\n");
                continue;
            }
        }
        else{
            if(tima!=3&&tima!=0){
                printf("No\n");
                continue;
            }
        }
        printf("Yes\n");
    }
}
/*
0 0 1 0 0 1
1 0 2 0 1 1
No
*/
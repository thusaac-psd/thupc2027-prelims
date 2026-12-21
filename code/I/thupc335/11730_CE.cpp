#include<bits/stdc++.h>
using namespace std;
int T,n;
long long px[4],py[4];
long long qx[4],qy[4];
__int128 S(long long ax,long long ay,long long bx,long long by){
    return (__int128)ax*by-(__int128)bx*ay;
}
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
        __int128 typax=px[1]+px[2]+px[3],typbx=qx[1]+qx[2]+qx[3];
        __int128 typay=py[1]+py[2]+py[3],typby=qy[1]+qy[2]+qy[3];
        if((__int128)(typax*S(px[1]-px[2],py[1]-py[2],px[1]-px[3],py[1]-py[3]))%3!=(__int128)(typbx*S(qx[1]-qx[2],qy[1]-qy[2],qx[1]-qx[3],qy[1]-qy[3]))%3){
            printf("No\n");
            continue;
        }
        if((__int128)(typay*S(px[1]-px[2],py[1]-py[2],px[1]-px[3],py[1]-py[3]))%3!=(__int128)(typby*S(qx[1]-qx[2],qy[1]-qy[2],qx[1]-qx[3],qy[1]-qy[3]))%3){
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
        // memset(cnt,0,sizeof cnt);
        // cnt[(px[1]%2+2)%2][(px[2]%2+2)%2][(px[3]%2+2)%2][(py[1]%2+2)%2][(py[2]%2+2)%2][(py[3]%2+2)%2]=1;
        // l=0,r=1;
        // q[1][0]=(px[1]%2+2)%2;
        // q[1][1]=(px[2]%2+2)%2;
        // q[1][2]=(px[3]%2+2)%2;
        // q[1][3]=(py[1]%2+2)%2;
        // q[1][4]=(py[2]%2+2)%2;
        // q[1][5]=(py[3]%2+2)%2;
        // while(l<r){
        //     ++l;
        //     long long a=q[l][0],b=q[l][1],c=q[l][2];
        //     long long d=q[l][3],e=q[l][4],f=q[l][5];
        //     if(!cnt[((b+c-a)%2+2)%2][b][c][((e+f-d)%2+2)%2][e][f]){
        //         cnt[((b+c-a)%2+2)%2][b][c][((e+f-d)%2+2)%2][e][f]=1;
        //         ++r;
        //         q[r][0]=((b+c-a)%2+2)%2;
        //         q[r][1]=b;
        //         q[r][2]=c;
        //         q[r][3]=((e+f-d)%2+2)%2;
        //         q[r][4]=e;
        //         q[r][5]=f;
        //     }
        //     if(!cnt[a][((a+c-b)%2+2)%2][c][d][((d+f-e)%2+2)%2][f]){
        //         cnt[a][((a+c-b)%2+2)%2][c][d][((d+f-e)%2+2)%2][f]=1;
        //         ++r;
        //         q[r][0]=a;
        //         q[r][1]=((a+c-b)%2+2)%2;
        //         q[r][2]=c;
        //         q[r][3]=d;
        //         q[r][4]=((d+f-e)%2+2)%2;
        //         q[r][5]=f;
        //     }
        //     if(!cnt[a][b][((a+b-c)%2+2)%2][d][e][((d+e-f)%2+2)%2]){
        //         cnt[a][b][((a+b-c)%2+2)%2][d][e][((d+e-f)%2+2)%2]=1;
        //         ++r;
        //         q[r][0]=a;
        //         q[r][1]=b;
        //         q[r][2]=((a+b-c)%2+2)%2;
        //         q[r][3]=d;
        //         q[r][4]=e;
        //         q[r][5]=((d+e-f)%2+2)%2;
        //     }
        // }
        // if(!cnt[(qx[1]%2+2)%2][(qx[2]%2+2)%2][(qx[3]%2+2)%2][(qy[1]%2+2)%2][(qy[2]%2+2)%2][(qy[3]%2+2)%2]){printf("No\n");continue;}
        printf("Yes\n");
    }
}
/*
0 0 1 0 0 1
1 0 2 0 1 1
No
*/
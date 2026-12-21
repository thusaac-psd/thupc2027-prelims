#include<bits/stdc++.h>

using namespace std;

#define LL long long

int T;
LL x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3;
LL Qs[6][3][3]={
    {{1,0,0},{0,1,0},{0,0,1}},
    {{-1,1,1},{0,1,0},{0,0,1}},
    {{1,0,0},{1,-1,1},{0,0,1}},
    {{-1,1,1},{-1,0,2},{0,0,1}},
    {{0,-1,2},{1,-1,1},{0,0,1}},
    {{0,-1,2},{-1,0,2},{0,0,1}}
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>T;
    while(T--){
        cin>>x1>>y1>>x2>>y2>>x3>>y3;
        cin>>u1>>v1>>u2>>v2>>u3>>v3;
        LL ux=x2-x1,uy=y2-y1;
        LL vx=x3-x1,vy=y3-y1;
        LL d=ux*vy-uy*vx;
        LL M[3][3];
        int ok=1;
        LL qx[3]={u1,u2,u3};
        LL qy[3]={v1,v2,v3};
        for(int i=0;i<3;i++){
            LL wx=qx[i]-x1;
            LL wy=qy[i]-y1;
            LL na=wx*vy-wy*vx;
            LL nb=ux*wy-uy*wx;
            if(na%d!=0||nb%d!=0){
                ok=0;
                break;
            }
            LL a=na/d;
            LL b=nb/d;
            LL c=1-a-b;
            M[i][0]=c;
            M[i][1]=a;
            M[i][2]=b;
        }
        if(!ok){
            cout<<"No\n";
            continue;
        }
        int f=0;
        for(int p=0;p<6&&!f;p++){
            LL D[3][3];
            for(int i=0;i<3;i++){
                for(int j=0;j<3;j++){
                    LL s=0;
                    for(int k=0;k<3;k++){
                        s+=Qs[p][i][k]*M[k][j];
                    }
                    D[i][j]=s;
                }
            }
            LL t0=D[0][0]-1;
            LL t1=D[0][1];
            LL t2=D[0][2];
            if(D[1][0]==t0&&D[1][1]-1==t1&&D[1][2]==t2&&D[2][0]==t0&&D[2][1]==t1&&D[2][2]-1==t2){
                if((t0-t1)%3==0&&(t1-t2)%3==0){
                    f=1;
                }
            }
        }
        cout<<(f?"Yes\n":"No\n");
    }
    return 0;
}
#include<bits/stdc++.h>
using namespace std;
#define int long long
int t,r[6][3][3],iv[6][3][3],m[6][4];
int d(int x,int y,int a,int b)
{
    return (__int128)x*b-(__int128)y*a;
}
int ab(__int128 x)
{
    if(x<0) return -x;
    return x;
}
int g3(__int128 x)
{
    int z=x%3;
    if(z<0) z+=3;
    return z;
}
void s()
{
    int r0[3][3]={{1,0,0},{0,1,0},{0,0,1}};
    int r1[3][3]={{-1,1,1},{0,1,0},{0,0,1}};
    int r2[3][3]={{1,0,0},{1,-1,1},{0,0,1}};
    int r3[3][3]={{0,-1,2},{1,-1,1},{0,0,1}};
    int r4[3][3]={{-1,1,1},{-1,0,2},{0,0,1}};
    int r5[3][3]={{0,-1,2},{-1,0,2},{0,0,1}};
    int* rs[6]={&r0[0][0],&r1[0][0],&r2[0][0],&r3[0][0],&r4[0][0],&r5[0][0]};
    for(int k=0;k<6;k++)
        for(int i=0;i<3;i++)
            for(int j=0;j<3;j++)
                r[k][i][j]=rs[k][i*3+j];
    int i0[3][3]={{1,0,0},{0,1,0},{0,0,1}};
    int i1[3][3]={{-1,1,1},{0,1,0},{0,0,1}};
    int i2[3][3]={{0,0,0},{1,-1,1},{0,0,1}};
    int i3[3][3]={{-1,1,1},{-1,0,2},{0,0,1}};
    int i4[3][3]={{0,-1,2},{1,-1,1},{0,0,1}};
    int i5[3][3]={{0,-1,2},{-1,0,2},{0,0,1}};
    int* is[6]={&i0[0][0],&i1[0][0],&i2[0][0],&i3[0][0],&i4[0][0],&i5[0][0]};
    for(int k=0;k<6;k++)
        for(int i=0;i<3;i++)
            for(int j=0;j<3;j++)
                iv[k][i][j]=is[k][i*3+j];
    int m0[4]={1,0,0,1},m1[4]={0,-1,-1,0},m2[4]={-1,1,0,1};
    int m3[4]={0,-1,1,-1},m4[4]={-1,1,-1,0},m5[4]={1,0,1,-1};
    for(int j=0;j<4;j++)
    {
        m[0][j]=m0[j];
        m[1][j]=m1[j];
        m[2][j]=m2[j];
        m[3][j]=m3[j];
        m[4][j]=m4[j];
        m[5][j]=m5[j];
    }
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    s();
    cin>>t;
    while(t--)
    {
        int x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3;
        cin>>x1>>y1>>x2>>y2>>x3>>y3;
        cin>>u1>>v1>>u2>>v2>>u3>>v3;
        int ax=x2-x1,ay=y2-y1,bx=x3-x1,by=y3-y1;
        int cx=u2-u1,cy=v2-v1,dx=u3-u1,dy=v3-v1;
        __int128 e=d(ax,ay,bx,by),f=d(cx,cy,dx,dy);
        if(ab(f)!=ab(e))
        {
            cout<<"No"<<endl;
            continue;
        }
        int qx[3]={u1,u2,u3},qy[3]={v1,v2,v3},c2[3],c3[3],ok=1;
        for(int i=0;i<3;i++)
        {
            int vx=qx[i]-x1,vy=qy[i]-y1;
            __int128 na=d(vx,vy,bx,by),nb=d(ax,ay,vx,vy);
            if(na%e||nb%e)
            {
                ok=0;
                break;
            }
            c2[i]=na/e;
            c3[i]=nb/e;
        }
        if(!ok)
        {
            cout<<"No"<<endl;
            continue;
        }
        int m00=c2[1]-c2[0],m01=c3[1]-c3[0],m10=c2[2]-c2[0],m11=c3[2]-c3[0],id=-1;
        for(int k=0;k<6;k++)
        {
            if(m00==m[k][0]&&m01==m[k][1]&&m10==m[k][2]&&m11==m[k][3])
            {
                id=k;
                break;
            }
        }
        if(id<0)
        {
            cout<<"No"<<endl;
            continue;
        }
        int C[3]={1-c2[0]-c3[0],c2[0],c3[0]},g[3],w[3]={0,0,0};
        for(int j=0;j<3;j++) g[j]=C[j]-r[id][0][j];
        for(int j=0;j<3;j++)
            for(int k=0;k<3;k++)
                w[j]+=g[k]*iv[id][k][j];
        int r0=g3(w[0]),r1=g3(w[1]),r2=g3(w[2]);
        if(r0==r1&&r1==r2) cout<<"Yes"<<endl;
        else cout<<"No"<<endl;
    }
    return 0;
}
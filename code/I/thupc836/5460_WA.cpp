#include <bits/stdc++.h>
#define int long long
using namespace std;
struct matrix
{
    double a[3][3];
    matrix operator*(matrix b)
    {
        matrix c;
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                c.a[i][j]=0;
                for(int k=0;k<3;k++)
                {
                    c.a[i][j]+=a[i][k]*b.a[k][j];
                }
            }
        }
        return c;
    }
    long long det()
    {
        return a[0][0]*a[1][1]*a[2][2]+a[0][1]*a[1][2]*a[2][0]+a[0][2]*a[1][0]*a[2][1]-a[0][2]*a[1][1]*a[2][0]-a[0][1]*a[1][0]*a[2][2]-a[0][0]*a[1][2]*a[2][1];
    }
}A1,A2,A3,P,Q,W;
matrix I()
{
    matrix c;
    for(int i=0;i<3;i++)
    {    
        for(int j=0;j<3;j++)
        {
            c.a[i][j]=(i==j);
        }
    }
    return c;
}
matrix adj(matrix A)
{
    matrix C;
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            int r[2],c[2],ri=0,ci=0;
            for(int x=0;x<3;x++)
            {
                if(x!=j)
                {
                    r[ri++]=x;
                }
            }
            for(int x=0;x<3;x++)
            {
                if(x!=i)
                {
                    c[ci++]=x;
                }
            }
            double m=A.a[r[0]][c[0]]*A.a[r[1]][c[1]]-A.a[r[0]][c[1]]*A.a[r[1]][c[0]];
            if(i+j&1)
            {
                m=-m;
            }
            C.a[i][j]=m;
        }
    }
    return C;
}
matrix inv(matrix A)
{
    matrix C;
    int d=A.det();
    matrix B=adj(A);
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            C.a[i][j]=B.a[i][j]/d;
        }
    }
    return C;
}
bool isInt(double x)
{
    return fabs(x-round(x))<1e-9;
}
bool check(matrix W)
{
    matrix E=I();
    matrix D[6];
    D[0]=E;
    D[1]=A1;
    D[2]=A2;
    D[3]=A1*A2;
    D[4]=A2*A1;
    D[5]=A1*A2*A1;
    for(int t=0;t<6;t++)
    {
        matrix invD=inv(D[t]);
        matrix A=W*invD;
        matrix B;
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                B.a[i][j]=A.a[i][j]-(i==j);
            }
        }
        bool ok=1;
        for(int i=0;i<3;i++)
        {
            long long l1=round(B.a[i][0]);
            long long l2=round(B.a[i][1]);
            long long l3=round(B.a[i][2]);
            if(l1+l2+l3!=0)
            {
                ok=0;
                break;
            }
            if((l1-l2)%3!=0||(l1-l3)%3!=0)
            {
                ok=0;
                break;
            }
        }
        if(ok)
        {
            return 1;
        }
    }
    return 0;
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    A1=
    (matrix){{
        {-1,1,1},
        {0,1,0},
        {0,0,1}
    }};
    A2=
    (matrix){{
        {1,0,0},
        {1,-1,1},
        {0,0,1}
    }};
    A3=
    (matrix){{
        {1,0,0},
        {0,1,0},
        {1,1,-1}
    }};
    int T;
    for(cin>>T;T--;)
    {
        long long x1,y1,x2,y2,x3,y3,X1,Y1,X2,Y2,X3,Y3;
        cin>>x1>>y1>>x2>>y2>>x3>>y3>>X1>>Y1>>X2>>Y2>>X3>>Y3;
        P=(matrix){{
            {(double)x1,(double)y1,1},
            {(double)x2,(double)y2,1},
            {(double)x3,(double)y3,1}
        }};
        Q=(matrix){{
            {(double)X1,(double)Y1,1},
            {(double)X2,(double)Y2,1},
            {(double)X3,(double)Y3,1}
        }};
        if(P.det()==0||Q.det()==0)
        {
            cout<<"No\n";
            continue;
        }
        matrix adjP=adj(P);
        matrix T=Q*adjP;
        long long dP=P.det();
        bool intW=1;
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                W.a[i][j]=T.a[i][j]/dP;
                if(!isInt(W.a[i][j]))
                {
                    intW=0;
                }
            }
        }
        cout<<(intW&&check(W)?"Yes\n":"No\n");
    }
    cout<<flush;
    return 0;
}
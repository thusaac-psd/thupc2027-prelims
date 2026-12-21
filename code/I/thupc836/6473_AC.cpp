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
using i128=__int128_t;
const int irep[6][3][3]=
{
    {{1,0,0},{0,1,0},{0,0,1}},
    {{-1,1,1},{0,1,0},{0,0,1}},
    {{1,0,0},{1,-1,1},{0,0,1}},
    {{1,0,0},{0,1,0},{1,1,-1}},
    {{-1,1,1},{-1,0,2},{0,0,1}},
    {{-1,1,1},{0,1,0},{-1,2,0}}
};
const int qc[6][4]=
{
    {1,0,0,1},
    {-1,1,0,1},
    {1,0,1,-1},
    {0,-1,-1,0},
    {0,-1,1,-1},
    {-1,1,-1,0}
};
i128 det3(i128 A[3][3])
{
    return A[0][0]*(A[1][1]*A[2][2]-A[1][2]*A[2][1])
          -A[0][1]*(A[1][0]*A[2][2]-A[1][2]*A[2][0])
          +A[0][2]*(A[1][0]*A[2][1]-A[1][1]*A[2][0]);
}
int mod3(i128 x)
{
    int r=x%3;
    if(r<0)
        r+=3;
    return r;
}
bool exactCheck(i128 x1,i128 y1,i128 x2,i128 y2,i128 x3,i128 y3,
                i128 X1,i128 Y1,i128 X2,i128 Y2,i128 X3,i128 Y3)
{
    i128 P[3][3]=
    {
        {x1,y1,1},
        {x2,y2,1},
        {x3,y3,1}
    };
    i128 Q[3][3]=
    {
        {X1,Y1,1},
        {X2,Y2,1},
        {X3,Y3,1}
    };
    i128 d=det3(P);
    if(d==0)
    {
        return 0;
    }
    i128 M[3][3];
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            i128 B[3][3];
            for(int r=0;r<3;r++)
            {
                for(int c=0;c<3;c++)
                {
                    B[r][c]=P[r][c];
                }
            }
            for(int c=0;c<3;c++)
            {
                B[j][c]=Q[i][c];
            }
            i128 now=det3(B);
            if(now%d!=0)
            {
                return 0;
            }
            M[i][j]=now/d;
        }
    }
    for(int i=0;i<3;i++)
    {
        if(M[i][0]+M[i][1]+M[i][2]!=1)
        {
            return 0;
        }
    }
    i128 c[4]=
    {
        M[0][0]-M[2][0],
        M[0][1]-M[2][1],
        M[1][0]-M[2][0],
        M[1][1]-M[2][1]
    };
    for(int id=0;id<6;id++)
    {
        bool same=1;
        for(int k=0;k<4;k++)
        {
            if(c[k]!=qc[id][k])
            {
                same=0;
            }
        }
        if(!same)
        {
            continue;
        }
        i128 K[3][3];
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                K[i][j]=0;
                for(int k=0;k<3;k++)
                {
                    K[i][j]+=M[i][k]*irep[id][k][j];
                }
            }
        }
        i128 r[3]={K[0][0]-1,K[0][1],K[0][2]};
        bool ok=1;
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(K[i][j]!=(i==j?1:0)+r[j])
                {
                    ok=0;
                }
            }
        }
        if(r[0]+r[1]+r[2]!=0)
        {
            ok=0;
        }
        if(mod3(r[0])!=mod3(r[1])||mod3(r[0])!=mod3(r[2]))
        {
            ok=0;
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
        cout<<(exactCheck(x1,y1,x2,y2,x3,y3,X1,Y1,X2,Y2,X3,Y3)?"Yes\n":"No\n");
    }
    cout<<flush;
    return 0;
}

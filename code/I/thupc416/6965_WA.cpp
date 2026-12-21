
#include<bits/stdc++.h>
using namespace std;
#define ll long long
int T;
struct Vec{
    ll x,y;
    Vec operator +(const Vec &b)const{
        return Vec{x+b.x,y+b.y};
    }
    Vec operator -(const Vec &b)const{
        return Vec{x-b.x,y-b.y};
    }
    bool operator ==(const Vec &b)const{
        return x==b.x&&y==b.y;
    }
};
struct Triangle{
    Vec A,B,C;
}Tri[15],Tar;
Triangle change(Triangle Tri,int op)
{
    if(op==1)
    {
        Tri.A=Tri.B+Tri.C-Tri.A;
    }
    else if(op==2)
    {
        Tri.B=Tri.A+Tri.C-Tri.B;
    }
    else
    {
        Tri.C=Tri.A+Tri.B-Tri.C;
    }
    return Tri;
}
int main()
{
    cin>>T;
    while(T--)
    {
        cin>>Tri[0].A.x>>Tri[0].A.y>>Tri[0].B.x>>Tri[0].B.y>>Tri[0].C.x>>Tri[0].C.y;
        cin>>Tar.A.x>>Tar.A.y>>Tar.B.x>>Tar.B.y>>Tar.C.x>>Tar.C.y;
        Tri[1]=change(Tri[0],1);
        Tri[2]=change(Tri[0],2);
        Tri[3]=change(Tri[0],3);
        Tri[4]=change(Tri[1],3);
        Tri[5]=change(Tri[3],1);
        Vec dir1=Tri[0].B+Tri[0].C-Tri[0].A;
        Vec dir2=Tri[0].A+Tri[0].C-Tri[0].B;
        //cout<<dir1.x<<" "<<dir1.y<<"|"<<dir2.x<<" "<<dir2.y<<"\n";
        //Vec dir3=Tri[0].B+Tri[0].A-Tri[0].C;
        bool flag=false;
        for(int i=0;i<=5;i++)
        {
            //cout<<i<<"\n";
            Vec d1=Tar.A-Tri[i].A,d2=Tar.B-Tri[i].B,d3=Tar.C-Tri[i].C;
            //cout<<d1.x<<" "<<d1.y<<"|"<<d2.x<<" "<<d2.y<<"|"<<d3.x<<" "<<d3.y<<"\n";
            if(d1==d2&&d2==d3)
            {
                ll rhs=d1.y*dir1.x-d1.x*dir1.y,lhs=dir1.x*dir2.y-dir1.y*dir2.x;
                //cout<<rhs<<" "<<lhs<<"\n";
                if(lhs==0&&rhs==0)
                {
                    flag=true;
                    break;
                }
                if(lhs!=0&&rhs%lhs!=0)
                    continue;
                ll B=lhs!=0?(rhs/lhs):0;
                //cout<<"!"<<B<<endl;
                if(dir1.x==0)
                {
                    if(d1.x-B*dir2.x==0)
                    {
                        flag=true;
                        break;
                    }
                }
                else if((d1.x-B*dir2.x)%dir1.x==0)
                {
                    flag=true;
                    break;
                }
            }
        }
        if(flag)
            puts("Yes");
        else
            puts("No");
    }
    return 0;
 }


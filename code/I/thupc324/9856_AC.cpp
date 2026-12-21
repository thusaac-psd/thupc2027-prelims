#include <bits/stdc++.h>
#define int __int128
using namespace std;
inline int read(){
    int res=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        res=res*10+ch-'0';
        ch=getchar();
    }
    return res*f;
}
int T;
struct point{
    int x;
    int y;
};
signed main(){
    T=read();
    while(T--){
        point p1,p2,p3;
        point q1,q2,q3;
        p1.x=read(),p1.y=read(),p2.x=read(),p2.y=read(),p3.x=read(),p3.y=read();
        q1.x=read(),q1.y=read(),q2.x=read(),q2.y=read(),q3.x=read(),q3.y=read();
        // cout<<p1.x<<" "<<p1.y<<" "<<p2.x<<" "<<p2.y<<" "<<p3.x<<" "<<p3.y<<endl;
        // cout<<q1.x<<" "<<q1.y<<" "<<q2.x<<" "<<q2.y<<" "<<q3.x<<" "<<q3.y<<endl;
        /*
            (p1.x           ,   p1.y            )   ->  (0                  ,   0               )
            (p2.x+p3.x-p1.x ,   p2.y+p3.y-p1.y  )   ->  (p2.x+p3.x-2*p1.x   ,   p2.y+p3.y-2*p1.y)
            (2*p3.x-p2.x    ,   2*p3.y-p2.y     )   ->  (2*p3.x-p2.x-p1.x   ,   2*p3.y-p2.y-p1.y)
            (q1.x           ,   q1.y            )   ->  (q1.x-p1.x          ,   q1.y-p1.y       )
            a*(p2.x+p3.x-2*p1.x)+b*(2*p3.x-p2.x-p1.x)=q1.x-p1.x 
            a*(p2.y+p3.y-2*p1.y)+b*(2*p3.y-p2.y-p1.y)=q1.y-p1.y

        */
        int A=p2.x+p3.x-2*p1.x,B=2*p3.x-p2.x-p1.x,C=q1.x-p1.x,D=p2.y+p3.y-2*p1.y,E=2*p3.y-p2.y-p1.y,F=q1.y-p1.y,det=A*E-B*D;
        if((C*E-B*F)%det==0&&(A*F-C*D)%det==0){
            /*
                p2.x-p1.x q2.x-q1.x
                p2.y-p1.y q2.y-q1.y 
            */
            /*
                p3.x-p1.x q3.x-q1.x
                p3.y-p1.y q3.y-q1.y
            */
           if
            (
                (p2.x-p1.x==q2.x-q1.x&&p2.y-p1.y==q2.y-q1.y&&p3.x-p1.x==q3.x-q1.x&&p3.y-p1.y==q3.y-q1.y)
                    ||
                (p2.x-p1.x==q1.x-q3.x&&p2.y-p1.y==q1.y-q3.y&&p3.x-p1.x==q1.x-q2.x&&p3.y-p1.y==q1.y-q2.y)
                    ||
                (p2.x-p1.x==q3.x-q2.x&&p2.y-p1.y==q3.y-q2.y&&p3.x-p1.x==q3.x-q1.x&&p3.y-p1.y==q3.y-q1.y)
                    ||
                (p2.x-p1.x==q2.x-q1.x&&p2.y-p1.y==q2.y-q1.y&&p3.x-p1.x==q2.x-q3.x&&p3.y-p1.y==q2.y-q3.y)
                    ||
                (p2.x-p1.x==q3.x-q2.x&&p2.y-p1.y==q3.y-q2.y&&p3.x-p1.x==q1.x-q2.x&&p3.y-p1.y==q1.y-q2.y)
                    ||
                (p2.x-p1.x==q1.x-q3.x&&p2.y-p1.y==q1.y-q3.y&&p3.x-p1.x==q2.x-q3.x&&p3.y-p1.y==q2.y-q3.y)
            )
            {
                cout<<"Yes"<<endl;
                continue;
            }
        }
        cout<<"No"<<endl;
    }
    return 0;
}
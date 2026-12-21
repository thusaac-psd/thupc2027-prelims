#include <bits/stdc++.h>
#define int long long
#define eps 1e-10
using namespace std;
namespace Gauss{
    using namespace std;
    int n;
    double a[5][5],ans[5];
    pair <double,double> main(int a11,int a12,int a13,int a21,int a22,int a23){
        n=2;
        a[1][1]=a11,a[1][2]=a12,a[1][3]=a13;
        a[2][1]=a21,a[2][2]=a22,a[2][3]=a23;
        for(int k=1;k<=n;k++){
            int pos=k,value=abs(a[k][k]);
            for(int i=k;i<=n;i++){
                if(abs(a[i][k])>value){
                    value=abs(a[i][k]);
                    pos=i;
                }
            }
            for(int i=1;i<=n+1;i++) swap(a[pos][i],a[k][i]);
            for(int i=k+1;i<=n;i++){
                if(a[i][k]==0) continue;
                double tmp=a[k][k]/a[i][k];
                for(int j=1;j<=n+1;j++) a[i][j]=a[i][j]*tmp-a[k][j];
            }
        }
        for(int k=n;k>=1;k--){
            if(a[k][k]==0){
                // cout<<"No Solution\n";
                pair <double,double> res;
                res.first=110,res.second=327;
                return res;
            }
            ans[k]=a[k][n+1];
            for(int j=n;j>k;j--) ans[k]-=a[k][j]*ans[j];
            ans[k]=ans[k]/a[k][k];
        }
        pair <double,double> res;
        res.first=ans[1],res.second=ans[2];
        return res;
    } 
}
int T;
struct point{
    int x;
    int y;
};
signed main(){
    cin>>T;
    while(T--){
        point p1,p2,p3;
        point q1,q2,q3;
        cin>>p1.x>>p1.y>>p2.x>>p2.y>>p3.x>>p3.y;
        cin>>q1.x>>q1.y>>q2.x>>q2.y>>q3.x>>q3.y;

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

        pair <double,double> ans=Gauss::main(   p2.x+p3.x-2*p1.x,2*p3.x-p2.x-p1.x,q1.x-p1.x,
                                                p2.y+p3.y-2*p1.y,2*p3.y-p2.y-p1.y,q1.y-p1.y);
        
        // cout<<" vec_x "<<p2.x+p3.x-2*p1.x<<" "<<p2.y+p3.y-2*p1.y<<endl;
        // cout<<" vec_y "<<2*p3.x-p2.x-p1.x<<" "<<2*p3.y-p2.y-p1.y<<endl;  
        // cout<<" C "<<q1.x-p1.x<<" "<<q1.y-p1.y<<endl;
        
        // cout<<"a="<<ans.first<<" b="<<ans.second<<endl;
        double a=ans.first;
        double b=ans.second;

        if(abs(double(floor(a))-a)<eps&&abs(double(floor(b))-b)<eps){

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
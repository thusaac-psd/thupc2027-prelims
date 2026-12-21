#include<bits/stdc++.h>
using namespace std;

const int MXN = 5 ;

pair<int,int> d[MXN],td[MXN];
int t,x[MXN],y[MXN],tx[MXN],ty[MXN],res;

long long xx,yy,g;
inline void exGCD(int a,int b,int c){
    if(!b){
assert(c%a==0);
        xx=c/a;
        yy=0;
        g=a;
        return ;
    }
    exGCD(b,a%b,c);
    swap(xx,yy);
    yy-=a/b*xx;
    if(a>b){
        int ta=a/g,tb=b/g;
        long long delta=(yy-xx)/(ta-tb);
        yy-=delta*ta;
        xx+=delta*tb;
    }
}

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>t;
    while(t--){
        cin>>x[1]>>y[1];
        cin>>x[2]>>y[2];
        cin>>x[3]>>y[3];
        cin>>tx[1]>>ty[1];
        cin>>tx[2]>>ty[2];
        cin>>tx[3]>>ty[3];
        d[1]={x[1]-x[2],y[1]-y[2]};
        d[2]={x[2]-x[3],y[2]-y[3]};
        d[3]={x[3]-x[1],y[3]-y[1]};
        td[1]={tx[1]-tx[2],ty[1]-ty[2]};
        td[2]={tx[2]-tx[3],ty[2]-ty[3]};
        td[3]={tx[3]-tx[1],ty[3]-ty[1]};
        for(int i=1;i<3;i++)
            for(int j=1;j<3;j++)
                if(d[j]<d[j+1]){
                    swap(d[j],d[j+1]);
                    x[j+1]=x[(j+1)%3+1]+x[(j+2)%3+1]-x[j+1];
                    y[j+1]=y[(j+1)%3+1]+y[(j+2)%3+1]-y[j+1];
                }
        for(int i=1;i<3;i++)
            for(int j=1;j<3;j++)
                if(td[j]<td[j+1]){
                    swap(td[j],td[j+1]);
                    tx[j+1]=tx[(j+1)%3+1]+tx[(j+2)%3+1]-tx[j+1];
                    ty[j+1]=ty[(j+1)%3+1]+ty[(j+2)%3+1]-ty[j+1];
                }
        bool flag=false;
        for(int i=1;i<=3;i++)
            if(d[i]!=td[i]){
                flag=true;
                break;
            }
        if(flag){
            cout<<"No\n";
            continue;
        }
        int gx=__gcd(x[1]-x[2],x[1]-x[3]);
        if(gx){
            if((tx[1]-x[1])%gx){
                cout<<"No\n";
                continue;
            }
        }else if(tx[1]!=x[1]){
            cout<<"No\n";
            continue;
        }
        exGCD(x[1]-x[2],x[1]-x[3],tx[1]-x[1]);
        int g=__gcd(x[1]-x[2],x[1]-x[3]);
        int d2=(x[1]-x[2])/g,d3=(x[1]-x[3])/g;
        int ey=xx*(y[1]-y[2])+yy*(y[1]-y[3]),dy=d2*(y[1]-y[3])-d3*(y[1]-y[2]);
        if(((ty[1]-y[1])%dy+dy)%dy!=(ey%dy+dy)%dy){
            cout<<"No\n";
            continue;
        }
        int delta=(ty[1]-y[1]-ey)/dy;
        xx-=d3*delta;
        yy+=d2*delta;
        int u=xx+yy,v=-xx,w=-yy;
        if((u%3+3)%3==(v%3+3)%3&&(u%3+3)%3==(w%3+3)%3)
            cout<<"Yes\n";
        else
            cout<<"No\n";
    }
    return 0;
}
/*
此为。编写
*/

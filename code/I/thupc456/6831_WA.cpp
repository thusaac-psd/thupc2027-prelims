#include<bits/stdc++.h>
using namespace std;
int main(){
    int _=1;
    long long x[4],y[4],u[4],v[4],dx,dy,k,f,dx1,dx2,dy1,dy2,k1,k2;
    cin>>_;
    while(_--){
        for(int i=0;i<3;i++)
            cin>>x[i]>>y[i];
        for(int i=0;i<3;i++)
            cin>>u[i]>>v[i];
        f=0;
        for(int i=0;i<3;i++){
            dx=x[(i+1)%3]-x[i];
            dy=y[(i+1)%3]-y[i];
            if(dx)k=(u[i]-x[i])/dx;
            else k=(v[i]-y[i])/dy;
            int flag=1;
            for(int j=0;j<3;j++){
                if(x[(j+k)%3]+k*dx!=u[j])flag=0;
                if(y[(j+k)%3]+k*dy!=v[j])flag=0;
            }
            f|=flag;
        }
        dx1=x[1]-x[0],dx2=x[2]-1[x];
        dy1=y[1]-y[0],dy2=y[2]-y[1];
        if(!dx2||!dy2){
            if(!dx1||!dy1){
                dx2=x[0]-x[2];
                dy2=y[0]-y[2];
            }else{
                swap(dx1,dx2);
                swap(dy1,dy2);
            }
        }
        for(int i=0;i<3;i++){
            int flag=1;
            k1=-((v[0]-y[i])*dx2-(u[0]-x[i])*dy2)/(dx1*dy2-dx2*dy1);
            k2=-dx1*k1/dx2+(u[0]-x[i])/dx2;
            if((k1+k2)%3!=i)flag=0;
            for(int j=0;j<3;j++){
                if(x[(j+k1+k2)%3]+k1*dx1+k2*dx2!=u[j])flag=0;
                if(y[(j+k1+k2)%3]+k1*dy1+k2*dy2!=v[j])flag=0;
            }
            f|=flag;
        }
        x[0]=x[1]+x[2]-x[0];
        y[0]=y[1]+y[2]-y[0];
        for(int i=0;i<3;i++){
            dx=x[(i+1)%3]-x[i];
            dy=y[(i+1)%3]-y[i];
            if(dx)k=(u[i]-x[i])/dx;
            else k=(v[i]-y[i])/dy;
            int flag=1;
            for(int j=0;j<3;j++){
                if(x[(j+k)%3]+k*dx!=u[j])flag=0;
                if(y[(j+k)%3]+k*dy!=v[j])flag=0;
            }
            f|=flag;
        }
        dx1=x[1]-x[0],dx2=x[2]-1[x];
        dy1=y[1]-y[0],dy2=y[2]-y[1];
        if(!dx2||!dy2){
            if(!dx1||!dy1){
                dx2=x[0]-x[2];
                dy2=y[0]-y[2];
            }else{
                swap(dx1,dx2);
                swap(dy1,dy2);
            }
        }
        for(int i=0;i<3;i++){
            int flag=1;
            k1=-((v[0]-y[i])*dx2-(u[0]-x[i])*dy2)/(dx1*dy2-dx2*dy1);
            k2=-dx1*k1/dx2+(u[0]-x[i])/dx2;
            if((k1+k2)%3!=i)flag=0;
            for(int j=0;j<3;j++){
                if(x[(j+k1+k2)%3]+k1*dx1+k2*dx2!=u[j])flag=0;
                if(y[(j+k1+k2)%3]+k1*dy1+k2*dy2!=v[j])flag=0;
            }
            f|=flag;
        }
        if(f)cout<<"yes\n";
        else cout<<"no\n";
    }
    return 0;
}
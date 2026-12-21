#include<bits/stdc++.h>
#define reg register
#define int long long
inline int read(){
    reg int x=0,k=1; reg char ch=getchar();
    while (ch<'0'||ch>'9') (ch=='-')&&(k=-1),ch=getchar();
    while ('0'<=ch&&ch<='9') x=x*10+ch-48,ch=getchar();
    return x*k;
}
int x[3],y[3],u[3],v[3];
int x_[3],y_[3],u_[3],v_[3],FFF;
inline void cpy(){
    for (reg int i=0;i<3;i++) x_[i]=x[i],y_[i]=y[i];
    for (reg int i=0;i<3;i++) u_[i]=u[i],v_[i]=v[i];
}
inline void check(){
    // for (reg int i=0;i<3;i++) std::cerr<<x_[i]<<" "<<y_[i]<<"\n";
    // for (reg int i=0;i<3;i++) std::cerr<<u_[i]<<" "<<v_[i]<<"\n";
    for (reg int i=0;i<3;i++){
        if (i!=0){
            x_[i]-=x_[0],y_[i]-=y_[0];
        }
        u_[i]-=x_[0],v_[i]-=y_[0];
    }
    x_[0]=y_[0]=0;
    for (reg int i=1;i<3;i++){
        if (x_[i]-u_[i]!=x_[0]-u_[0]) return;
        if (y_[i]-v_[i]!=y_[0]-v_[0]) return;
    }
    // std::cerr<<"qwq\n";
    reg int A=x_[1]+x_[2],B=3*x_[2],C=u_[0];
    reg int X=y_[1]+y_[2],Y=3*y_[2],Z=v_[0];
    // std::cerr<<"<< "<<A<<" "<<B<<" "<<C<<"\n";
    // std::cerr<<"<< "<<X<<" "<<Y<<" "<<Z<<"\n";
    reg int p=A*Y-B*X,p1=B*Z-C*Y,p2=A*Z-C*X;
    if (p!=0){
        // std::cerr<<"<<<< "<<p1<<" "<<p2<<" "<<p<<"\n";
        if (p1%p) return;
        if (p2%p) return;
    }else{
        reg int g=std::__gcd(A,B);
        if (g!=0&&C%g) return;
    }
    FFF=1;
}
signed main(){
    for (reg int _=read();_--;){
        FFF=0;
        for (reg int i=0;i<3;i++) x[i]=read(),y[i]=read();
        for (reg int i=0;i<3;i++) u[i]=read(),v[i]=read();
        cpy(); check();
        for (reg int a=0;a<3;a++){
            cpy();
            x_[a]=x_[(a+1)%3]+x_[(a+2)%3]-x_[a];
            y_[a]=y_[(a+1)%3]+y_[(a+2)%3]-y_[a];
            check();
        }
        for (reg int a=0;a<3;a++) for (reg int b=0;b<3;b++){
            cpy();
            x_[a]=x_[(a+1)%3]+x_[(a+2)%3]-x_[a];
            y_[a]=y_[(a+1)%3]+y_[(a+2)%3]-y_[a];
            x_[b]=x_[(b+1)%3]+x_[(b+2)%3]-x_[b];
            y_[b]=y_[(b+1)%3]+y_[(b+2)%3]-y_[b];
            check();
        }
        puts(FFF?"Yes":"No");
    }
    return 0;
}

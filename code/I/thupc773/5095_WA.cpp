#include<cstdio>
#include<algorithm>
using namespace std;
int T;
long long x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3,x1_,x2_,y1_,y2_;
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld",&x1,&y1,&x2,&y2,&x3,&y3,&u1,&v1,&u2,&v2,&u3,&v3);
        bool f=true;

        x2-=x1,y2-=y1;
        x3-=x1,y3-=y1;
        u1-=x1,v1-=y1;
        u2-=x1,v2-=y1;
        u3-=x1,v3-=y1;
        x1=y1=0;
        x1_=x2+x3;
        x2_=x3*2-x2;
        y1_=y2+y3;
        y2_=y3*2-y2;
        if((u1*y1_-v1*x1_)%(x2_*y1_-x1_*y2_))f=false;
        if((u1*y2_-v1*x2_)%(x1_*y2_-x2_*y1_))f=false;

        swap(x2,x1);
        swap(y2,y1);
        swap(u1,u2);
        swap(v1,v2);
        x2-=x1,y2-=y1;
        x3-=x1,y3-=y1;
        u1-=x1,v1-=y1;
        u2-=x1,v2-=y1;
        u3-=x1,v3-=y1;
        x1=y1=0;
        x1_=x2+x3;
        x2_=x3*2-x2;
        y1_=y2+y3;
        y2_=y3*2-y2;
        if((u1*y1_-v1*x1_)%(x2_*y1_-x1_*y2_))f=false;
        if((u1*y2_-v1*x2_)%(x1_*y2_-x2_*y1_))f=false;

        swap(x3,x1);
        swap(y3,y1);
        swap(u1,u3);
        swap(v1,v3);
        x2-=x1,y2-=y1;
        x3-=x1,y3-=y1;
        u1-=x1,v1-=y1;
        u2-=x1,v2-=y1;
        u3-=x1,v3-=y1;
        x1=y1=0;
        x1_=x2+x3;
        x2_=x3*2-x2;
        y1_=y2+y3;
        y2_=y3*2-y2;
        if((u1*y1_-v1*x1_)%(x2_*y1_-x1_*y2_))f=false;
        if((u1*y2_-v1*x2_)%(x1_*y2_-x2_*y1_))f=false;
        
        if(f)printf("Yes\n");
        else printf("No\n");
    }
    return 0;
}
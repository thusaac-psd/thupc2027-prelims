#include<bits/stdc++.h>
typedef long long ll;
using namespace std;
const int maxn=2e6+5;
struct node{
    ll x,y;
    node(){}
    node(ll x_,ll y_):x(x_),y(y_){}
    node operator - (const node &a)const{
        return node(x-a.x,y-a.y);
    }
    node operator + (const node &a)const{
        return node(x+a.x,y+a.y);
    }
    bool operator ==(const node &a)const{
        return x==a.x&&y==a.y;
    }
}p1,p2,p3,q1,q2,q3,O,i,j;
inline ll cross(const node a,const node b){
    return a.x*b.y-a.y*b.x;
}
bool change(node &p,node O=::O,node i=::i,node j=::j){
    p=p-O;
    /*
    x*i.x+y*j.x=p.x
    x*i.y+y*j.y=p.y
    */
    // printf("change (%lld,%lld)\n",p.x,p.y);
    ll tmp1=cross(p,i),tmp2=cross(j,i);
    if(tmp1%tmp2!=0)return false;
    ll tmp3=cross(p,j),tmp4=cross(i,j);
    // printf("%lld/%lld\n",tmp3,tmp4);
    if(tmp3%tmp4!=0)return false;
    p=node(tmp3/tmp4,tmp1/tmp2);
    return true;
}
inline void MyDearMoments(){
    scanf("%lld%lld%lld%lld%lld%lld",&p1.x,&p1.y,&p2.x,&p2.y,&p3.x,&p3.y);
    scanf("%lld%lld%lld%lld%lld%lld",&q1.x,&q1.y,&q2.x,&q2.y,&q3.x,&q3.y);
    if(cross(q2-q1,q3-q1)==0){
        puts("No");
        return;
    }
    O=p1,i=p2-p1,j=p3-p2;
    change(p1),change(p2),change(p3);
    // printf("(%lld,%lld) (%lld,%lld) (%lld,%lld)\n",p1.x,p1.y,p2.x,p2.y,p3.x,p3.y);
    if(!change(q1)){puts("No");return;}
    if(!change(q2)){puts("No");return;}
    if(!change(q3)){puts("No");return;}
    // printf("(%lld,%lld) (%lld,%lld) (%lld,%lld)\n",q1.x,q1.y,q2.x,q2.y,q3.x,q3.y);
    int i=((q1.x+q1.y)%3+3)%3+1;
    int j=((q2.x+q2.y)%3+3)%3+1;
    int k=((q3.x+q3.y)%3+3)%3+1;
    if(i!=1||j!=2||k!=3){puts("No");return;}
    if(q2-q1==node(1,0)&&q3-q1==node(0,-1)){puts("Yes");return;}
    if(q2-q1==node(1,0)&&q3-q1==node(1,1)){puts("Yes");return;}
    if(q2-q1==node(0,1)&&q3-q1==node(-1,0)){puts("Yes");return;}
    if(q2-q1==node(0,1)&&q3-q1==node(1,1)){puts("Yes");return;}
    if(q2-q1==node(-1,-1)&&q3-q1==node(-1,0)){puts("Yes");return;}
    if(q2-q1==node(-1,-1)&&q3-q1==node(0,-1)){puts("Yes");return;}
    puts("No");
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--)MyDearMoments();
    return 0;
}
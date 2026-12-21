#include<cstdio>
struct node{
    long long x,y;
    void in(){
        scanf("%lld%lld",&x,&y);
    }
}p[3],q[3];
void solve(node &a,node &b,node &c){
    a={b.x+c.x-a.x,b.y+c.y-a.y};
}
node operator-(node a,node b){return{a.x-b.x,a.y-b.y};}
bool chk(node a,node b){return a.x!=b.x||a.y!=b.y;}
void solve(node &A,node &B,node &C,long long &x,long long &y){
    long long a=A.x,b=B.x,c=C.x,d=A.y,e=B.y,f=C.y;
    long long delta=a*e-b*d,XX=c*e-b*f,YY=a*f-d*c;
    if((XX%delta==0)&&(YY%delta==0)){
        x=XX/delta,y=YY/delta;
    }
    else x=0,y=1;
}
bool chk(){
    node A=p[1]-p[0],B=p[2]-p[0],AA=q[1]-q[0],BB=q[2]-q[0],C=q[0]-p[0];
    if(chk(A,AA)||chk(B,BB))return 0;
    long long x,y;
    solve(A,B,C,x,y);
    return (x+y)%2==0;
}
void Main(){
    for(int i=0;i<3;i++)p[i].in();
    for(int i=0;i<3;i++)q[i].in();
    bool ans=chk();
    solve(p[2],p[0],p[1]);
    ans|=chk();
    solve(p[2],p[0],p[1]);
    solve(p[0],p[1],p[2]);
    ans|=chk();
    solve(p[0],p[1],p[2]);
    solve(p[1],p[0],p[2]);
    ans|=chk();
    solve(p[2],p[0],p[1]);
    ans|=chk();
    solve(p[2],p[0],p[1]);
    solve(p[0],p[1],p[2]);
    ans|=chk();
    puts(ans?"Yes":"No");
}
int main(){
    int t;
    scanf("%d",&t);
    while(t--)Main();
}
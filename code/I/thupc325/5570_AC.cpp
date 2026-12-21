#include<bits/stdc++.h>
using namespace std;
#define ll long long
struct dot{
    int x,y;
}p[4],q[4];
dot operator+(dot P,dot Q){
    return {P.x+Q.x,P.y+Q.y};
}
dot operator-(dot P,dot Q){
    return {P.x-Q.x,P.y-Q.y};
}
ll operator^(dot P,dot Q){
    return 1ll*P.x*Q.y-1ll*P.y*Q.x;
}
bool chk(dot O,dot P,dot Q){
    ll x1=(O^Q),y1=(P^Q);
    if(x1%y1!=0)return 0;
    ll x2=(O^P),y2=(Q^P);
    if(x2%y2!=0)return 0;
    ll z1=((x1/y1)%3+3)%3,z2=((x2/y2)%3+3)%3;
    // printf("#%d %d %d %d\n",O.x,O.y,x1/y1,x2/y2);
    return z1==z2;
}
void solve(){
    for(int i=1;i<=3;i++){
        scanf("%d %d",&p[i].x,&p[i].y);
    }
    for(int i=1;i<=3;i++){
        scanf("%d %d",&q[i].x,&q[i].y);
    }
    if(abs((p[2]-p[1])^(p[3]-p[1]))!=abs((q[2]-q[1])^(q[3]-q[1]))){
        printf("No\n");
        return;
    }
    if(!chk(q[1]-p[1],p[2]-p[1],p[3]-p[1])){
        printf("No\n");
        return;
    }
    if(!chk(q[2]-p[2],p[1]-p[2],p[3]-p[2])){
        printf("No\n");
        return;
    }
    if(!chk(q[3]-p[3],p[1]-p[3],p[2]-p[3])){
        printf("No\n");
        return;
    }
    printf("Yes\n");
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--)solve();
    return 0;
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

1
0 0 2 0 0 2
2 2 4 2 2 4
*/
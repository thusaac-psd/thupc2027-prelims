#include<bits/stdc++.h>
using namespace std;
#define ll long long
struct node{
    int x,y;
}A,B,C,a,b,c;
node operator -(node x,node y){return (node){x.x-y.x,x.y-y.y};}
ll operator ^(node x,node y){return 1ll*x.x*y.y-1ll*x.y*y.x;}
bool check(node x,node y,node u){
    ll p,q;
    ll s1=u^y,s2=x^y;
    if(s1%s2)return 0;
    p=s1/s2;
    s1=u^x,s2=y^x;
    if(s1%s2)return 0;
    q=s1/s2;
    // printf("p=%lld q=%lld\n",p,q);
    return (p-q)%3==0;
}
void solve(){
    scanf("%d%d%d%d%d%d",&A.x,&A.y,&B.x,&B.y,&C.x,&C.y);
    scanf("%d%d%d%d%d%d",&a.x,&a.y,&b.x,&b.y,&c.x,&c.y);
    if(check(B-A,C-A,a-A)&&check(A-B,C-B,b-B)&&check(A-C,B-C,c-C))
        if(abs((B-A)^(C-A))==abs((b-a)^(c-a)))return puts("Yes"),void();
    puts("No");
}
int main(){
    int _;scanf("%d",&_);
    while(_--)solve();
    return 0;
}
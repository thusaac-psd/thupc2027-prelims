#include<bits/stdc++.h>
using namespace std;
#define int long long
struct node{
    int x,y;
};
node operator+(const node&a,const node&b){
    return node{a.x+b.x,a.y+b.y};
}
node operator-(const node&a,const node&b){
    return node{a.x-b.x,a.y-b.y};
}
int cross(node a,node b){
    return a.x*b.y-a.y*b.x;
}
int t;
node a1,a2,a3,b1,b2,b3;
bool check0(node a,node b,node c){
    int a1=cross(a,b),a2=cross(b,a),b1=cross(c,b),b2=cross(c,a);
    if(b1%a1||b2%a2) return false;
    if(((b1/a1)-(b2/a2))%3) return false;
    return true;
}
bool check(){
    if(!check0(a2-a1,a3-a1,b1-a1)) return false;
    if(!check0(a1-a2,a3-a2,b2-a2)) return false;
    if(!check0(a1-a3,a2-a3,b3-a3)) return false;
    return true;
}
signed main(){
    cin>>t;
    while(t--){
        cin>>a1.x>>a1.y>>a2.x>>a2.y>>a3.x>>a3.y>>b1.x>>b1.y>>b2.x>>b2.y>>b3.x>>b3.y;
        if(check()) cout<<"yes\n";
        else cout<<"no\n";
    }
    return 0;
}
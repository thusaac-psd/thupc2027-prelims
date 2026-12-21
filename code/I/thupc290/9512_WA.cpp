#include<iostream>
#define endl '\n'
using namespace std;
using ll=long long;
// constexpr int MAX_DEPTH=18;
constexpr int MAX_DEPTH=10;
int t;
ll u1,v1,u2,v2,u3,v3;
bool flag;
void dfs(ll x1,ll y1,ll x2,ll y2,ll x3,ll y3,int x){
    if(x1==u1 and y1==v1 and x2==u2 and y2==v2 and x3==u3 and y3==v3){flag=true; return;}
    if(flag or !x) return;
    dfs(x2+x3-x1,y2+y3-y1,x2,y2,x3,y3,x-1);
    dfs(x1,y1,x1+x3-x2,y1+y3-y2,x3,y3,x-1);
    dfs(x1,y1,x2,y2,x1+x2-x3,y1+y2-y3,x-1);
}
int main(){
    cin>>t;
    while(t--){
        flag=false;
        ll x1,y1,x2,y2,x3,y3; cin>>x1>>y1>>x2>>y2>>x3>>y3>>u1>>v1>>u2>>v2>>u3>>v3;
        for(int d=0;d<=MAX_DEPTH and !flag;d++) dfs(x1,y1,x2,y2,x3,y3,d);
        cout<<(flag?"Yes":"No")<<endl;
    }
    return 0;
}
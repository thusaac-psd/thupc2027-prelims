#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>
#include<utility>
using namespace std;
#define int long long
#define endl '\n'
namespace yyh{
    int x1,y1,x2,y2,x3,y3;
    int u1,v1,u2,v2,u3,v3;
    struct node{
        int x1,y1,x2,y2,x3,y3;
    };
    pair<int,int>fan(pair<int,int>x,pair<int,int>y,pair<int,int>z){
        return {x.first+y.first-z.first,x.second+y.second-z.second};
    }
    vector<node>get(node x){
        vector<node>g;
        g.push_back(x);
        for(int i=1;i<=5;i++){
            if(i&1){
                pair<int,int>k=fan({x.x1,x.y1},{x.x3,x.y3},{x.x2,x.y2});
                x.x2=k.first;x.y2=k.second;
                g.push_back(x);
            }else{
                pair<int,int>k=fan({x.x2,x.y2},{x.x3,x.y3},{x.x1,x.y1});
                x.x1=k.first;x.y1=k.second;
                g.push_back(x);
            }
        }
        return g;
    }
    bool check(node x,node y){
        int ax=x.x1-x.x3,ay=x.y1-x.y3,bx=x.x2-x.x3,by=x.y2-x.y3,dx=y.x3-x.x3,dy=y.y3-x.y3,r1=ax*by-ay*bx,c1=dx*by-dy*bx,c2=ax*dy-ay*dx;
        if(y.x1-x.x1!=dx||y.y1-x.y1!=dy||y.x2-x.x2!=dx||y.y2-x.y2!=dy){
            return false;
        }
        if(r1==0){
            return false;
        }
        if(c1%r1!=0||c2%r1!=0){
            return false;
        }
        return (c1/r1-c2/r1)%3==0;
    }
    pair<int,int>calc(node x){
        vector<node>g=get(x);
        node t=g[2];
        pair<int,int>k=fan({t.x1,t.y1},{t.x2,t.y2},{t.x3,t.y3});
        node tt=g[5];
        return {k.first-tt.x3,k.second-tt.y3};
    }
    void solve(){
        cin>>x1>>y1>>x2>>y2>>x3>>y3;
        cin>>u1>>v1>>u2>>v2>>u3>>v3;
        for(int i=1;i<=3;i++){
            swap(x2,x3);
            swap(y2,y3);
            swap(x1,x2);
            swap(y1,y2);
            swap(u2,u3);
            swap(v2,v3);
            swap(u1,u2);
            swap(v1,v2);
            vector<node>g=get((node){x1,y1,x2,y2,x3,y3});
            for(auto t:g)
                if(check(t,{u1,v1,u2,v2,u3,v3})){
                    cout<<"Yes\n";
                    return;
                }
        }
        cout<<"No\n";
    }
    signed main(){
        int t;
        cin>>t;
        while(t--)solve();
        return 0;
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    yyh::main();
    // cerr<<"Time: "<<(double)clock()<<"ms";
    return 0;
}
/*
1
0 0 1 0 0 1
1 0 2 0 1 1

*/

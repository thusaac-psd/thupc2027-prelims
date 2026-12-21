#include <bits/stdc++.h>
using namespace std;
using ll = __int128_t;

struct node{
    ll x,y;
    node friend operator - (const node &a,const node &b){
        return (node){b.x-a.x,b.y-a.y};
    }
    bool friend operator < (const node &a,const node &b){
        if(a.x==b.x) return a.y<b.y;
        return a.x<b.x;
    }
};

node xla[4],xlb[4];


int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

    //freopen("_.in","r",stdin);

    int t;
    cin>>t;

    while(t--){
        bool ans=true;

        node a,b,c;
        node na,nb,nc;

        long long aa,bb,cc,dd,ee,ff;
        cin>>aa>>bb>>cc>>dd>>ee>>ff;
        a.x=aa , a.y=bb , b.x=cc , b.y=dd , c.x=ee , c.y=ff;
        cin>>aa>>bb>>cc>>dd>>ee>>ff;
        na.x=aa , na.y=bb , nb.x=cc , nb.y=dd , nc.x=ee , nc.y=ff;

        

        xla[0] = b-a;
        xla[1] = c-b;
        xla[2] = a-c;

        xlb[0] = nb-na;
        xlb[1] = nc-nb;
        xlb[2] = na-nc;

        sort(xla,xla+3); sort(xlb,xlb+3);
        for(int i=0;i<=2;i++){
            if(xla[i].x != xlb[i].x || xla[i].y!=xlb[i].y){
                ans=false;
                break;
            }
        }


        node u=b-a;
        node v=c-a;
        node w=na-a;

        ll A=w.x*v.y - w.y*v.x;
        ll B=u.x*w.y - u.y*w.x;

        ll C=u.x*v.y - u.y*v.x;

        if(A%C!=0 || B%C!=0){
            ans=false;
        }else if( (A/C-B/C)%3!=0) ans=false;
        
        if(ans==false) cout<<"No\n";
        else cout<<"Yes\n";
        
    }

    return 0;
}
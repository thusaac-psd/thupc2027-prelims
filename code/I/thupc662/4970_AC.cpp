#include<iostream>
#include<algorithm>
#define int long long
using namespace std;
struct node{
    int x,y;
};
node x[3];
node y[3],ry[3],ty[3];
int t;
int p[3],q[3];
int check(){
    int dx=ry[0].x-x[0].x,dy=ry[0].y-x[0].y;
    for(int i=1;i<3;i++){
        int cx=ry[i].x-x[i].x;
        int cy=ry[i].y-x[i].y;
        if(dx!=cx||dy!=cy) return 0;
    }
    //cout<<"here: ";
    int px=x[1].x-x[0].x,py=x[1].y-x[0].y;
    int qx=x[2].x-x[0].x,qy=x[2].y-x[0].y;
    int num=px*qy-py*qx;
    int r1=dx*qy-dy*qx;
    int r2=dx*py-dy*px;
    if(r1%num) return 0;
    if(r2%num) return 0;
    int re=((r1/num)%3+(r2/num)%3)%3;
    //cout<<re<<"\n";
    //for(int i=0;i<3;i++) cout<<p[]
    for(int i=0;i<3;i++){
        if((p[i]-re+3)%3!=i) return 0;
    }
    return 1;
}
void solve(){
    do{
        for(int i=0;i<3;i++) ry[i]=y[p[i]];
        for(int i=0;i<3;i++) ty[i]=x[i];
        if(check()){
            cout<<"Yes\n";
            return;
        }
        for(int j=0;j<3;j++){
            int cx=0,cy=0;
            for(int k=0;k<3;k++){
                x[k]=ty[k];
                cx+=x[k].x;
                cy+=x[k].y;
            }
            x[j].x=cx-2*ty[j].x;
            x[j].y=cy-2*ty[j].y;
            if(check()){
                cout<<"Yes\n";
                return;
            }
        }
        //break;
    }while(next_permutation(p,p+3));
    cout<<"No\n";
}
signed main(){
    cin>>t;
    while(t--){
        cin>>x[0].x>>x[0].y>>x[1].x>>x[1].y>>x[2].x>>x[2].y;
        cin>>y[0].x>>y[0].y>>y[1].x>>y[1].y>>y[2].x>>y[2].y;
        for(int i=0;i<3;i++) p[i]=i;
        solve();
    }
    return 0;
}
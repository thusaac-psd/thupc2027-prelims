#include<bits/stdc++.h>
#define int long long
#define mp make_pair
const int inf=1e18;
using namespace std;
pair<int,int> slope(int x1,int y1,int x2,int y2,int x,int y){
    int p1=abs(x*y2-x2*y)%abs(x1*y2-x2*y1);
    int p2=abs(x1*y-x*y1)%abs(x1*y2-x2*y1);
    if(p1||p2)return mp(inf,inf);
    else return mp((x*y2-x2*y)/(x1*y2-x2*y1),(x1*y-x*y1)/(x1*y2-x2*y1));
}
bool check(int x1,int y1,int x2,int y2,int x3,int y3,int x4,int y4,int x5,int y5,int x6,int y6){
    //AB=A'B' AC=A'C'
    if(x1-x2!=x4-x5||y1-y2!=y4-y5||x1-x3!=x4-x6||y1-y3!=y4-y6)return 0;
    int delx=x4-x1,dely=y4-y1;
    int b1x=x2-x1,b1y=y2-y1,b2x=x3-x1,b2y=y3-y1;
    pair<int,int> v=slope(b1x,b1y,b2x,b2y,delx,dely);
    if(v==mp(inf,inf))return 0;
    int a=v.first,b=v.second;
    // cout<<a<<' '<<b<<endl;
    return abs(a-b)%3==0;
}
void solve(){
    int x1,y1,x2,y2,x3,y3,x4,y4,x5,y5,x6,y6;
    cin>>x1>>y1>>x2>>y2>>x3>>y3>>x4>>y4>>x5>>y5>>x6>>y6;
    if(check(x1,y1,x2,y2,x3,y3,x4,y4,x5,y5,x6,y6)){
        cout<<"Yes\n";
        return;
    }
    mt19937 rnd(time(0));
    for(int i=1;i<=200;i++){
        int r=rnd()%3;
        if(r==1){
            x1=x2+x3-x1;y1=y2+y3-y1;
        }else if(r==2){
            x2=x1+x3-x2;y2=y1+y3-y2;
        }else{
            x3=x1+x2-x3;y3=y1+y2-y3;
        }
        if(check(x1,y1,x2,y2,x3,y3,x4,y4,x5,y5,x6,y6)){
            cout<<"Yes\n";
            return;
        }
    }
    
    cout<<"No\n";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin>>t;
    while(t--){
        solve();
    }
    return 0;
}
#include<iostream>
#define int long long
const int c[6][4]={
    {1,0,0,1},
    {0,-1,-1,0},
    {-1,1,0,1},
    {1,0,1,-1},
    {-1,1,-1,0},
    {0,-1,1,-1}
};
int x[3],y[3],a[3],b[3];
void solve(){
    for(int i=0;i<3;i++)std::cin>>x[i]>>y[i];
    for(int i=0;i<3;i++)std::cin>>a[i]>>b[i];
    int ux=x[1]-x[0],uy=y[1]-y[0];
    int vx=x[2]-x[0],vy=y[2]-y[0];
    int Ux=a[1]-a[0],Uy=b[1]-b[0];
    int Vx=a[2]-a[0],Vy=b[2]-b[0];
    bool ok=0;
    for(int i=0;i<6;i++){
        if(Ux==c[i][0]*ux+c[i][1]*vx&&
           Uy==c[i][0]*uy+c[i][1]*vy&&
           Vx==c[i][2]*ux+c[i][3]*vx&&
           Vy==c[i][2]*uy+c[i][3]*vy){
            ok=1;
            break;
        }
    }
    if(!ok){
        std::cout<<"No\n";
        return;
    }
    int d=ux*vy-uy*vx;
    int wx=a[0]-x[0],wy=b[0]-y[0];
    int p=wx*vy-wy*vx;
    int q=ux*wy-uy*wx;
    if(p%d||q%d||(p/d-q/d)%3){
        std::cout<<"No\n";
        return;
    }
    std::cout<<"Yes\n";
}
signed main(){
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    int T;
    std::cin>>T;
    while(T--)solve();
    return 0;
}
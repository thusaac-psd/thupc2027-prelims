#include<bits/stdc++.h>
#define X first
#define Y second
#define pii pair<int,int>
#define int long long
using namespace std;
pair<int,int> st[4],ed[4],vst[3],ved[3];
void solve(){
    cin>>st[0].X>>st[0].Y>>st[1].X>>st[1].Y>>st[2].X>>st[2].Y;
    cin>>ed[0].X>>ed[0].Y>>ed[1].X>>ed[1].Y>>ed[2].X>>ed[2].Y;
    st[3]=st[0],ed[3]=ed[0];
    pair<int,int> vec={st[1].X-st[0].X,st[1].Y-st[0].Y};
    int flag=0;
    for(int i=0;i<=2;++i){
        int j=(i+1)%3;
        if(pii{ed[j].X-ed[i].X,ed[j].Y-ed[i].Y}==vec){
            if(flag){
                cout<<"No\n";
                return;
            }
            flag=1;
            int k=(i+2)%3;
            if(pii{ed[k].X-ed[i].X,ed[k].Y-ed[i].Y}!=pii{st[2].X-st[0].X,st[2].Y-st[0].Y}&&
            pii{ed[k].X-ed[i].X,ed[k].Y-ed[i].Y}!=pii{st[1].X-st[2].X,st[1].Y-st[2].Y}){
                cout<<"No\n";
                return;
            }
            int delx=ed[i].X-st[0].X,dely=ed[i].Y-st[0].Y;
            int x_2=st[2].X-st[1].X,y_2=st[2].Y-st[1].Y;
            int x_3=st[0].X-st[2].X,y_3=st[0].Y-st[2].Y;
            int lambda=(delx*y_2-dely*x_2)/(x_3*y_2-x_2*y_3);
            // cout<<"lambda="<<lambda<<"\n";
            if((delx*y_2-dely*x_2)%(x_3*y_2-x_2*y_3)){
                cout<<"No\n";
                return;
            }
            int mu;
            if(x_2!=0){
                mu=(delx-lambda*x_3)/x_2;
                if((delx-lambda*x_3)%x_2){
                    cout<<"No\n";
                    return;
                }
            }
            else{
                // cout<<delx<<" "<<lambda<<" "<<x_2<<" "<<y_3<<"\n";
                if((delx-lambda*x_3)!=0||y_2==0){
                    cout<<"No\n";
                    return;
                }
                mu=(dely-lambda*y_3)/y_2;
                if((dely-lambda*y_3)%y_2){
                    cout<<"No\n";
                    return;
                }
            }
            int tar=((lambda+mu)%3+3)%3;
            if(tar==i){
                cout<<"Yes\n";
                return;
            }else{
                cout<<"No\n";
                return;
            }
        }
    }
    cout<<"No\n";
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T;
    cin>>T;
    while(T--)solve();
}
#include<bits/stdc++.h>
#define X first
#define Y second
#define int __int128
#define pii pair<__int128,__int128>
using namespace std;
pair<int,int> st[4],ed[4];
pair<signed,signed> aux1[4],aux2[4];
void solve(){

    cin>>aux1[0].X>>aux1[0].Y>>aux1[1].X>>aux1[1].Y>>aux1[2].X>>aux1[2].Y;
    cin>>aux2[0].X>>aux2[0].Y>>aux2[1].X>>aux2[1].Y>>aux2[2].X>>aux2[2].Y;
    for(int i=0;i<=2;++i)st[i]=aux1[i],ed[i]=aux2[i];
    pair<int,int> vec={st[1].X-st[0].X,st[1].Y-st[0].Y};
    int flag=0;
    for(int i=0;i<=2;++i){
        int j=(i+1)%3;
        if(pii{ed[j].X-ed[i].X,ed[j].Y-ed[i].Y}==vec){
            // if(flag){
            //     cout<<"No\n";
            //     return;
            // }
            // flag=1;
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
    signed T;
    cin>>T;
    while(T--)solve();
}
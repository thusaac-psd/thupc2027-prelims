#include<bits/stdc++.h>
using namespace std;
#define int long long
const int T=60;
inline void pre(){

}
int a[T+10][T+10];
queue<int> g[T+10][T+10];
int n;
int b[T+10][T+10],nd[T+10][T+10];
int dn[T+10][T+10],lef[T+10][T+10];
inline void MAIN(){
    for(int i=0;i<=T+5;i++) for(int j=0;j<=T+5;j++) 
        a[i][j]=0,b[i][j]=0,nd[i][j]=0,dn[i][j]=0,lef[i][j]=0; 
    for(int i=0;i<=T+5;i++) for(int j=0;j<=T+5;j++){
        while(!g[i][j].empty()) g[i][j].pop();
    } 
    cin>>n;
    int k=0;
    int tot=0;
    bool f=1;
    for(int i=1;i<=n;i++){
        int t;cin>>t;tot+=t;
        int cnt2=0,cnt3=0;
        while(t%2==0) t/=2,cnt2++;
        while(t%3==0) t/=3,cnt3++;
        if(i==1) k=t;
        else{
            if(k!=t){
                f=0;
                continue;
            }
        }
        a[cnt2][cnt3]++;
        g[cnt2][cnt3].push(i);
    }
    if(!f){
        cout<<"No\n";
        return;
    }
    if(tot%k){
        cout<<"No\n";
        return;
    }
    tot/=k;
    int cnt2=0,cnt3=0;
    while(tot%2==0) cnt2++,tot/=2;
    while(tot%3==0) cnt3++,tot/=3;
    if(tot!=1){
        cout<<"No\n";
        return;
    }
    b[cnt2][cnt3]=1;
    for(int i=cnt2;i>=0;i--){
        for(int j=0;j<=cnt3;j++){
            if(a[i][j]+nd[i][j]>b[i][j]){
                nd[i][j+1]=(a[i][j]+nd[i][j]-b[i][j]+2)/3;
            }
        }
        if(nd[i][cnt3+1]>0){
            cout<<"No\n";
            return;
        }
        for(int j=cnt3;j>=0;j--){
            b[i][j]-=a[i][j];
            if(nd[i][j]){
                dn[i][j]=nd[i][j];
                b[i][j]-=nd[i][j];
                b[i][j-1]+=nd[i][j]*3;
            }
        }
        if(i==0){
            for(int j=0;j<=cnt3;j++) if(b[0][j]>0){
            cout<<"No\n";
             return;
            }
        }
        else for(int j=0;j<=cnt3;j++) b[i-1][j]+=b[i][j]*2,lef[i][j]=b[i][j];
    }
    
    cout<<"Yes\n";
    int cnt=0;
    for(int i=0;i<=cnt2;i++) for(int j=0;j<=cnt3;j++) cnt+=(dn[i][j+1])+(lef[i+1][j]);
    /*
    for(int i=0;i<=cnt2;i++){
        for(int j=0;j<=cnt3;j++){
            cout<<b[i][j]<<" ";
        }
        cout<<'\n';
    }
    */
   /*
    for(int i=0;i<=cnt2;i++){
        for(int j=0;j<=cnt3;j++){
            cout<<dn[i][j]<<" ";
        }
        cout<<'\n';
    }
    for(int i=0;i<=cnt2;i++){
        for(int j=0;j<=cnt3;j++){
            cout<<lef[i][j]<<" ";
        }
        cout<<'\n';
    }
    */
    cout<<cnt<<'\n';
    //return;
    for(int i=0;i<=cnt2;i++){
        for(int j=0;j<=cnt3;j++){
            int tim;
            tim=dn[i][j+1];
            if(tim) while(tim--){
                cout<<3<<" ";
                int lst=g[i][j].front();
                for(int k=1;k<=3;k++){
                    /*
                    if(g[i][j].size()==0){
                     cout<<"NOO";
                     return;
                    }
                    */
                    lst=min(lst,g[i][j].front());
                    cout<<g[i][j].front()<<" ";
                    g[i][j].pop();
                }
                cout<<'\n';
                g[i][j+1].push(lst);
            }
            tim=lef[i+1][j];
            /*
            if(tim<0){
                cout<<"No";
                return;
            }
            */
            if(tim) while(tim--){
                cout<<2<<" ";
                int lst=g[i][j].front();
                for(int k=1;k<=2;k++){
                    /*
                    if(g[i][j].size()==0){
                    cout<<"i = "<<i<<'\n';
                    cout<<"j = "<<j<<'\n';
                    return;
                    }
                    */
                    lst=min(lst,g[i][j].front());
                    cout<<g[i][j].front()<<" ";
                    g[i][j].pop();
                }
                cout<<'\n';
                g[i+1][j].push(lst);
            }
        }
    }
}
signed main(){
    pre();
    int t;cin>>t;
    while(t--) MAIN();
    return 0;
}
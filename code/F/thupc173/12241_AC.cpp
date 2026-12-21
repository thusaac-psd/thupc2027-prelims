#include <bits/stdc++.h>
using namespace std;
long long a[200005];
vector<int>ve[125][125];
int Down[125][125],Right[125][125],cnt[125][125],nd[125][125];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--){
        int n=24;
        cin>>n;
        for(int i=0;i<125;i++){
            for(int j=0;j<125;j++){
                ve[i][j].clear();
            }
        }
        long long tot=0;
        for(int i=1;i<=n;i++){
            a[i]=1;
            cin>>a[i];
            tot+=a[i];
        }
        memset(nd,0,sizeof(nd));
        bool ok=1;
        for(int i=1;i<=n;i++){
            if(tot%a[i]){
                ok=0;
            }else{
                long long x=tot/a[i];
                int X=0,Y=0;
                while(x%2==0){
                    X++;
                    x/=2;
                }
                while(x%3==0){
                    Y++;
                    x/=3;
                }
                if(x!=1){
                    ok=0;
                }
                nd[X][Y]++;
                ve[X][Y].push_back(i);
            }
        }
        memset(cnt,0,sizeof(cnt));
        memset(Down,0,sizeof(Down));
        memset(Right,0,sizeof(Right));
        cnt[0][0]=1-nd[0][0];
        int tt=0;
        while(ok){
            int X=-1,Y=-1;
            for(int i=0;i<=120;i++){
                for(int j=120;j>=0;j--){
                    if(cnt[i][j]){
                        X=i;
                        Y=j;
                        goto here;
                    }
                }
            }
            here:;
            if(X==-1&&Y==-1){
                break;
            }
            bool valid=0;
            for(int j=Y+1;j<=60;j++){
                if(nd[X][j]){
                    valid=1;
                }
            }
            int i=X,j=Y;
            tt++;
            if(tt>n){
                ok=0;
            }
            if(valid){
                cnt[i][j+1]+=3;
                if(j+1>60)ok=0;
                Right[i][j]++;
                int mn=min(nd[i][j+1],cnt[i][j+1]);
                cnt[i][j+1]-=mn;
                nd[i][j+1]-=mn;
                if(cnt[i][j+1]>n){
                    ok=0;
                }
            }else{
                if(i+1>60)ok=0;
                cnt[i+1][j]+=2;
                Down[i][j]++;
                int mn=min(nd[i+1][j],cnt[i+1][j]);
                cnt[i+1][j]-=mn;
                nd[i+1][j]-=mn;
                if(cnt[i+1][j]>n){
                    ok=0;
                }
            }
            cnt[i][j]--;
        }
        if(ok){
            cout<<"Yes\n";
            cout<<tt<<'\n';
            for(int i=60;i>=0;i--){
                for(int j=60;j>=0;j--){
                    sort(ve[i+1][j].rbegin(),ve[i+1][j].rend());
                    while(Down[i][j]){
                        Down[i][j]--;
                        ve[i][j].push_back(ve[i+1][j].back());
                        cout<<2<<' '<<ve[i+1][j].back()<<' ';
                        ve[i+1][j].pop_back();
                        cout<<ve[i+1][j].back()<<'\n';
                        ve[i+1][j].pop_back();
                    }
                    sort(ve[i][j+1].rbegin(),ve[i][j+1].rend());
                    while(Right[i][j]){
                        Right[i][j]--;
                        ve[i][j].push_back(ve[i][j+1].back());
                        cout<<3<<' '<<ve[i][j+1].back()<<' ';
                        ve[i][j+1].pop_back();
                        cout<<ve[i][j+1].back()<<' ';
                        ve[i][j+1].pop_back();
                        cout<<ve[i][j+1].back()<<'\n';
                        ve[i][j+1].pop_back();
                    }
                }
            }
        }else{
            cout<<"No\n";
        }
    }
}
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+9;
ll n,s,t,a[N],sum,f[109][109],r[109][109];
vector<ll> ans[109][109];
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
    sum=s=t=0;
    for(int i=1;i<=n;i++) sum+=a[i];
    while(sum%2==0) sum/=2,s++;
    while(sum%3==0) sum/=3,t++;
    for(int i=0;i<=s;i++)
        for(int j=0;j<=t;j++){
            f[i][j]=r[i][j]=0;
            ans[i][j].clear();
        }
    for(int i=1;i<=n;i++)
        if(a[i]%sum!=0){
            cout<<"No"<<endl;
            return;
        }
        else{
            a[i]/=sum;
            ll ss=0,tt=0;
            while(a[i]%2==0) ss++,a[i]/=2;
            while(a[i]%3==0) tt++,a[i]/=3;
            f[ss][tt]++;
            ans[ss][tt].push_back(i);
        }
    /*
    for(int i=0;i<=s;i++){
        for(int j=0;j<=t;j++) cout<<f[i][j]<<' ';
        cout<<endl;
    }
    */

    for(int i=0;i<s;i++){
        for(int j=t;j>=1;j--){
            if(f[i][j]<0){
                ll c=-f[i][j]*3;
                r[i][j-1]+=c;
                f[i][j-1]-=c;
                f[i][j]+=c/3;
            }
            while(f[i][j]%2!=0){
                r[i][j-1]+=3;
                f[i][j-1]-=3;
                f[i][j]+=1;
            }
        }
        if(f[i][0]<0 || f[i][0]%2!=0){
            cout<<"No"<<endl;
            return;
        }
        for(int j=t;j>=0;j--){
            f[i+1][j]+=f[i][j]/2;
        }
    }
    for(int j=0;j<t;j++){
        if(f[s][j]%3!=0){
            cout<<"No"<<endl;
            return;
        }
        f[s][j+1]+=f[s][j]/3;
        r[s][j]=f[s][j];
    }
    cout<<"Yes"<<endl;
    /*
    for(int i=0;i<=s;i++){
        for(int j=0;j<=t;j++){
            cout<<ans[i][j].size()<<' '<<f[i][j]<<' '<<r[i][j]<<endl;
        }
    }
    */
    ll cnt=0;

    for(int i=0;i<=s;i++){
        for(int j=0;j<=t;j++){
            if(f[i][j]!=0 && i!=s) cnt+=f[i][j]/2;
            if(r[i][j]!=0) cnt+=r[i][j]/3;
        }
    }

    cout<<cnt<<endl;

    for(int i=0;i<=s;i++){
        for(int j=0;j<=t;j++){
            //cout<<ans[i][j].size()<<' '<<f[i][j]<<' '<<r[i][j]<<endl;

            sort(ans[i][j].begin(),ans[i][j].end());

            while(f[i][j]!=0 && i!=s){
                f[i][j]-=2;
                
                cout<<"2 "<<ans[i][j].back()<<' ';
                ans[i][j].pop_back();
                cout<<ans[i][j].back()<<endl;
                ans[i+1][j].push_back(ans[i][j].back());
                ans[i][j].pop_back();
                
                
            }
            while(r[i][j]!=0){
                r[i][j]-=3;
                
                

                cout<<"3 "<<ans[i][j].back()<<' ';
                ans[i][j].pop_back();
                cout<<ans[i][j].back()<<' ';
                ans[i][j].pop_back();
                cout<<ans[i][j].back()<<endl;
                ans[i][j+1].push_back(ans[i][j].back());
                ans[i][j].pop_back();
            }
        }
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int T; cin>>T;
    while(T--) solve();
    return 0;
}
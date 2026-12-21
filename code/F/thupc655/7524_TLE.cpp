#include<bits/stdc++.h>
using namespace std;
#define pb emplace_back
#define fi first
#define se second
#define mp make_pair
#define pb emplace_back
#define L(i,j,k) for(int i=(j);i<=(k);i++)
typedef long long ll;
const int N=1e6+100;
ll a[N];
int u[N],v[N];
int main(){
    int _;cin>>_;
    while(_--){
        int n;cin>>n;
        L(i,1,n)cin>>a[i];
        ll s=0;
        L(i,1,n)s+=a[i];
        int U=0,V=0;
        L(i,1,n)u[i]=v[i]=0;
        while(s%2==0){
            s/=2;U++;
        }
        while(s%3==0){
            s/=3;V++;
        }
        L(i,1,n)while(a[i]%2==0){
            a[i]/=2;u[i]++;
        }
        L(i,1,n)while(a[i]%3==0){
            a[i]/=3;v[i]++;
        }
        bool as=1;
        L(i,1,n)if(a[i]!=s||u[i]>U||v[i]>V)as=0;
        if(!as){
            cout<<"No\n";
            continue;
        }
        queue<int> b[70][70];
        L(i,0,U)L(j,0,V)while(b[i][j].size())b[i][j].pop();
        L(i,1,n)b[u[i]][v[i]].push(i);
        vector<vector<int> > ans;
        L(i,0,U-1){
            int cnt[70]={};
            for(int j=V;j>=0;j--){
                if(cnt[j]>n){
                    as=0;break;
                }
                int bb=b[i][j].size();
                int tt=0;
                if(bb<3*cnt[j])tt=3*cnt[j]-bb;
                else if((bb-3*cnt[j])&1)tt=1;
                if(j)cnt[j-1]=tt;
                else if(tt) as=0;
            }
            if(!as)break;
            L(j,0,V){
                assert(cnt[j]>=0&&3*cnt[j]<=b[i][j].size());
                while(cnt[j]--){
                    vector<int> x(3);
                    L(k,0,2){
                        x[k]=b[i][j].front();b[i][j].pop();
                    }
                    sort(x.begin(),x.end());
                    b[i][j+1].push(x[0]);
                    ans.pb(x);assert(ans.size()<n);
                }
                assert(b[i][j].size()%2==0);
                while(b[i][j].size()){
                    vector<int> x(2);
                    L(k,0,1){
                        x[k]=b[i][j].front();b[i][j].pop();
                    }
                    sort(x.begin(),x.end());
                    b[i+1][j].push(x[0]);
                    ans.pb(x);assert(ans.size()<n);
                }
            }
        }
        if(as){
            int i=U;
            L(j,0,V-1){
                assert(b[i][j].size()%3==0);
                while(b[i][j].size()){
                    vector<int> x(3);
                    L(k,0,2){
                        x[k]=b[i][j].front();b[i][j].pop();
                    }
                    sort(x.begin(),x.end());
                    b[i][j+1].push(x[0]);
                    ans.pb(x);assert(ans.size()<n);
                }
            }
        }
        cout<<(as?"Yes\n":"No\n");
        if(as){
            cout<<ans.size()<<"\n";
            for(auto uu : ans){
                cout<<uu.size()<<" ";
                for(int vv : uu)cout<<vv<<" ";
                cout<<"\n";
            }
        }
    }
    return 0;
}
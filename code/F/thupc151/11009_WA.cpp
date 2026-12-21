#include<algorithm>
#include<array>
#include<iostream>
#include<vector>
using namespace std;
using ll=long long;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector<ll>a(n);
        ll m=0;
        for(ll&x:a){cin>>x;m+=x;}
        ll m0=m;
        int u=0,v=0;
        while(m0%2==0){m0/=2;++u;}
        while(m0%3==0){m0/=3;++v;}
        vector<vector<vector<int>>>b(u+1,vector<vector<int>>(v+1));
        vector<array<int,4>>c;
        bool f=true;
        for(int i=0;i<n;++i){
            ll x=a[i];int j=0,k=0;
            while(x%2==0){x/=2;++j;}
            while(x%3==0){x/=3;++k;}
            if(x!=m0||j>u||k>v)f=false;
            else b[j][k].push_back(i+1);
        }
        auto g=[&](int i,int j,int k){
            auto&w=b[i][j];
            array<int,4>op={k,0,0,0};
            for(int p=1;p<=k;++p){op[p]=w.back();w.pop_back();}
            int id=*min_element(op.begin()+1,op.begin()+k+1);
            c.push_back(op);
            b[i+(k==2)][j+(k==3)].push_back(id);
        };
        for(int i=0;i<u&&f;++i){
            vector<int>e(v+2),d(v+2);
            for(int j=0;j<v;++j){
                e[j+1]=(e[j]+(int)b[i][j].size())%2;
                if(e[j+1]){f=false;break;}
            }
            for(int j=v;j>=0;--j){
                ll x=max(0LL,3LL*d[j+1]-(ll)b[i][j].size());
                x+=(x%2!=e[j]);
                if(x>n){f=false;break;}
                d[j]=(int)x;
            }
            if(!f||d[0]){f=false;break;}
            for(int j=0;j<v;++j){
                for(int z=0;z<d[j+1];++z)g(i,j,3);
                while(!b[i][j].empty())g(i,j,2);
            }
        }
        for(int j=0;j<v&&f;++j){
            if(b[u][j].size()%3)f=false;
            else while(!b[u][j].empty())g(u,j,3);
        }
        if(!f||b[u][v].size()!=1){cout<<"No\n";continue;}
        cout<<"Yes\n"<<c.size()<<'\n';
        for(auto&op:c){
            cout<<op[0];
            for(int j=1;j<=op[0];++j)cout<<' '<<op[j];
            cout<<'\n';
        }
    }
}
#include<iostream>
#include<vector>
#include<algorithm>
#include<array>
using namespace std;
using ll=long long;
int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T;cin>>T;
    while(T--){
        int n;cin>>n;
        vector<ll>a(n);ll s=0;
        for(auto&x:a)cin>>x,s+=x;
        int u=0,v=0;
        while(s%2==0)s/=2,u++;
        while(s%3==0)s/=3,v++;
        vector<vector<vector<int>>>b(u+1,vector<vector<int>>(v+1));
        vector<array<int,4>>c;
        bool f=1;
        for(int i=0;i<n;i++){
            ll x=a[i];int p=0,q=0;
            while(x%2==0)x/=2,p++;
            while(x%3==0)x/=3,q++;
            if(x!=s||p>u||q>v)f=0;
            else b[p][q].push_back(i+1);
        }
        auto g=[&](int i,int j,int k){
            auto&w=b[i][j];
            array<int,4>o={k,0,0,0};
            int z=1e9;
            for(int p=1;p<=k;p++)o[p]=w.back(),w.pop_back(),z=min(z,o[p]);
            c.push_back(o);
            b[i+(k==2)][j+(k==3)].push_back(z);
        };
        for(int i=0;i<u&&f;i++){
            vector<int>e(v+2,0),d(v+2,0);
            for(int j=0;j<v;j++){
                e[j+1]=(e[j]+b[i][j].size())%2;
            }
            if(e[v+1])f=0; // 还原原图行为(虽然恒为假)
            if(!f)break;
            for(int j=v;j>=0;j--){
                ll x=max(0LL,3LL*d[j+1]-(ll)b[i][j].size());
                x+=(x%2!=e[j]);
                if(x>n)f=0;
                d[j]=x;
            }
            if(!f||d[0])f=0;
            if(!f)break;
            for(int j=0;j<v;j++){
                for(int z=0;z<d[j+1];z++)g(i,j,3);
                while(!b[i][j].empty())g(i,j,2);
            }
        }
        for(int j=0;j<v&&f;j++){
            if(b[u][j].size()%3)f=0;
            else while(!b[u][j].empty())g(u,j,3);
        }
        if(!f||b[u][v].size()!=1)cout<<"No\n";
        else{
            cout<<"Yes\n"<<c.size()<<'\n';
            for(auto&o:c){
                for(int i=0;i<=o[0];i++)cout<<o[i]<<" \n"[i==o[0]];
            }
        }
    }
}
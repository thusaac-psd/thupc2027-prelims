#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
using namespace std;
using ll = long long;
void no(){cout<<"No\n";}

void solve(){

    int n;cin>>n;
    vector<ll> a(n + 1);
    ll s{};
    using pii = pair<ll,ll>;
    priority_queue<pii,vector<pii>,greater<pii>> pq;
    for(int i=1;i<=n;++i){
        cin>>a[i];
        s += a[i];
        pq.push({a[i],i});
    }
    
    for(int i=1;i<=n;++i){
        ll tmp = s / a[i];
        while(tmp%2==0)tmp/=2;
        while(tmp%3==0)tmp/=3;
        
        if(tmp > 1)return no();
    }
    vector<vector<int>> ans;
    while(pq.size()){
        auto [u,idx] = pq.top();
        
        pq.pop();
        vector<int> vec;
        vec.push_back(idx);
        
        while(pq.size() && u == pq.top().first){
            auto [_,id] = pq.top();pq.pop();
            vec.push_back(id);
        }
        // cout<<u<<" "<<vec.size()<<"\n";
        if(pq.size() && vec.size() == 1)return no();        
        if(vec.size() == 1)break;
        
        auto func = [&](int T) {
            vector<int> tmp;
            int t = T;
            while(t--){
                tmp.push_back(vec.back());
                vec.pop_back();
            }
            reverse(tmp.begin(),tmp.end());
            ans.push_back(tmp);
            pq.push({T * u,tmp[0]});
        };
        
        while(vec.size() % 2 == 1){
            if(s % (3 * u))return no();
            func(3);
        }
        while(vec.size() % 3){
            if(s % (2 * u))return no();
            func(2);
        }
        
        if(s%(2 * u) == 0){
            while(vec.size())func(2);
        }else if((s%(3*u))==0){
            while(vec.size())func(3);
        }else{
            return no();
        }
    }
    cout<<"Yes\n";
    cout<<ans.size()<<"\n";
    for(auto V:ans){
        cout<<V.size()<<" ";
        for(auto u:V)cout<<u<<" ";
        cout<<'\n';
    }
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    int t;cin>>t;while(t--)
    solve();
}
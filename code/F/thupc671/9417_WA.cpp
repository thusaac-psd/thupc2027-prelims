#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
const int N=2e5+10;
int n,m,p[N],q[N];
int sum,a[N],b[N];
map<int,set<int>> mp;
set<int> s;
struct node{int k,a,b,c;};
vector<node> ans;
void solve(){
    mp.clear(),s.clear(),ans.clear(),sum=0;
    cin>>n;
    for(int i=1,x;i<=n;i++){
        cin>>a[i];
        b[i]=a[i],sum+=a[i];
        p[i]=q[i]=0;
        while(b[i]%2==0) b[i]/=2,p[i]++;
        while(b[i]%3==0) b[i]/=3,q[i]++;
        mp[a[i]].insert(i);
        s.insert(a[i]);
    }
    m=b[1];
    for(int i=1;i<=n;i++){
        if(b[i]!=m){
            cout<<"No"<<endl;
            return;
        }
    }
    while(1){
        int x=*s.begin();
        s.erase(s.begin());
        if(x==sum){
            cout<<"Yes"<<endl;
            cout<<ans.size()<<endl;
            for(auto [k,a,b,c]:ans){
                if(k==2) cout<<k<<" "<<a<<" "<<b<<endl;
                else cout<<k<<" "<<a<<" "<<b<<" "<<c<<endl;
            }
            return;
        }
        set<int> id=mp[x];
        if(id.size()==1){
            cout<<"No"<<endl;
            return;
        }
        int cnt=2*id.size()%3;
        if(2*x!=sum){
            while(mp[2*x].size()+cnt==1&&2*(cnt+3)<=id.size()) 
                cnt+=3;
        }
        while(mp[x].size()){
            if(cnt){
                int a=*mp[x].begin();mp[x].erase(mp[x].begin());
                int b=*mp[x].begin();mp[x].erase(mp[x].begin());
                ans.push_back({2,a,b,0});
                mp[2ll*x].insert(a),s.insert(2ll*x);
                cnt--;
            }
            else{
                int a=*mp[x].begin();mp[x].erase(mp[x].begin());
                int b=*mp[x].begin();mp[x].erase(mp[x].begin());
                int c=*mp[x].begin();mp[x].erase(mp[x].begin());
                ans.push_back({3,a,b,c});
                mp[3ll*x].insert(a),s.insert(3ll*x);
            }
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T;cin>>T;
    while(T--) solve();
    return 0;
}
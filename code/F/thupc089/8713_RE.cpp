#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int T,n,a[N],s;
map<int,vector<int>>mp;
vector<array<int,4>>ans;
struct opt{int o,x,y,z;};
void meg(int w,int x,int y){
    if(x>y)swap(x,y);
    // cout<<x<<' '<<y<<'\n';
    ans.push_back({2ll,x,y,0ll});
    mp[w*2].push_back(x);
}void meg(int w,int x,int y,int z){
    if(x>y)swap(x,y);
    if(x>z)swap(x,z);
    if(y>z)swap(y,z);
    // cout<<x<<' '<<y<<' '<<z<<'\n';
    ans.push_back({3ll,x,y,z});
    mp[w*3].push_back(x);
}void solve(){
    mp.clear(),ans.clear();
    cin>>n;s=0;
    for(int i=1;i<=n;++i)
        cin>>a[i],s+=a[i];
    for(int i=1;i<=n;++i){
        if(s%a[i]){cout<<"No\n";return;}
        int t=s/a[i];
        while(t%2==0)t/=2;
        while(t%3==0)t/=3;
        if(t!=1){cout<<"No\n";return;}
        mp[a[i]].push_back(i);
    }bool ps=1;
    while(mp.size()&&ps){
        int w=mp.begin()->first;
        vector<int> id=move(mp.begin()->second);
        mp.erase(mp.begin());
        int m=id.size();
        // cout<<w<<' '<<m<<'\n';
        // for(int v:id)cout<<v<<' ';cout<<'\n';
        if(w>s||s%w!=0){ps=0;break;}
        if(w==s){
            if(m!=1||!mp.empty())ps=0;
            break;
        }int t=s/w,c2=(t%2==0),c3=(t%3==0);
        if(!c2&&!c3){ps=0;break;}
        if(c2&&!c3){
            if(m%2){ps=0;break;}
            for(int i=0;i<m;)
                meg(w,id[i++],id[i++]);
        }else if(c3&&!c2){
            if(m%3){ps=0;break;}
            for(int i=0;i<m;)
                meg(w,id[i++],id[i++],id[i++]);
        }else{
            if(m==1){ps=0;break;}
            int i=m;
            if(mp[w*2].size()==1)
                meg(w,id[--i],id[--i]);
            if(i%3==1){
                if(i==1){ps=0;break;}
                meg(w,id[--i],id[--i]);
                meg(w,id[--i],id[--i]);
            }if(i%3==2){
                meg(w,id[--i],id[--i]);
            }
            for(;i>0;)
                meg(w,id[--i],id[--i],id[--i]);
        }
    }if(!ps){cout<<"No\n";return;}
    cout<<"Yes\n";
    for(auto[o,x,y,z]:ans){
        if(o==2)cout<<2<<' '<<x<<' '<<y<<'\n';
        else cout<<3<<' '<<x<<' '<<y<<' '<<z<<'\n';
    }
}signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(cin>>T;T;--T)solve();
    return 0;
}
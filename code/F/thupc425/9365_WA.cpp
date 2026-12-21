#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int long long
inline ll read(){
    ll w=0,f=1;
    char ch=getchar();
    while(ch<'0' || '9'<ch){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while('0'<=ch && ch<='9'){
        w=(w<<3)+(w<<1)+(ch^48);
        ch=getchar();
    }
    return w*f;
}
inline void write(ll x){
    if(x<0){
        putchar('-');
        x=-x;
    }
    if(x>=10) write(x/10);
    putchar(x%10+'0');
}
struct node{
    int d;
    vector<int> idx;
};
inline void solve(){
    int n=read();
    vector<ll> a(n+1);
    ll sum=0;
    for(int i=1;i<=n;i++) a[i]=read(),sum+=a[i];
    map<ll,priority_queue<int,vector<int>,greater<int>>> mp;
    for(int i=1;i<=n;i++) mp[a[i]].push(i);
    vector<node> ans;
    while(mp.size()>1 || (mp.size()==1 && mp.begin()->second.size()>1)){
        auto it=mp.begin();
        ll v=it->first;
        auto& q=it->second;
        int c=q.size();
        if(c==1){
            puts("No");
            return;
        }
        vector<int> vec;
        while(!q.empty()){
            vec.push_back(q.top());
            q.pop();
        }
        int ptr=0;
        if(c%3==2){
            bool f=(!mp.count(2*v) || mp[2*v].size()%2==0);
            if(c>=8 && f){
                for(int i=0;i<4;i++){
                    //cerr<<ptr<<' '<<vec.size()<<' '<<c<< '\n';
                    ans.push_back({2,{vec[ptr],vec[ptr+1]}});
                    mp[2*v].push(vec[ptr]);ptr+=2;c-=2;
                }
            }else{
                ans.push_back({2,{vec[ptr],vec[ptr+1]}});
                mp[2*v].push(vec[ptr]);ptr+=2;c-=2;
            }
        }else if(c%3==1){
            if(mp.count(2*v) && mp[2*v].size()==3 && c>=10){
                for(int i=0;i<5;i++){
                    ans.push_back({2,{vec[ptr],vec[ptr+1]}});
                    mp[2*v].push(vec[ptr]);ptr+=2,c-=2;
                }
            }else{
                ans.push_back({2,{vec[ptr],vec[ptr+1]}});
                mp[2*v].push(vec[ptr]);
                ans.push_back({2,{vec[ptr+2],vec[ptr+3]}});
                mp[2*v].push(vec[ptr+2]);
                ptr+=4,c-=4;
            }
        }else{
            if(mp.count(2*v) && mp[2*v].size()==1 && c>=6){
                ans.push_back({2,{vec[ptr],vec[ptr+1]}});
                mp[2*v].push(vec[ptr]);
                ans.push_back({2,{vec[ptr+2],vec[ptr+3]}});
                mp[2*v].push(vec[ptr+2]);
                ans.push_back({2,{vec[ptr+4],vec[ptr+5]}});
                mp[2*v].push(vec[ptr+4]);ptr+=6;c-=6;
            }
        }
        while(c>0){
            ans.push_back({3,{vec[ptr],vec[ptr+1],vec[ptr+2]}});
            mp[3*v].push(vec[ptr]);ptr+=3,c-=3;
        }
        mp.erase(it);
    }
    if(mp.size()==1 && mp.begin()->second.size()==1){
        puts("Yes");
        write(ans.size());putchar('\n');
        for(auto now:ans){
            write(now.d);
            for(auto to:now.idx) putchar(' '),write(to);
            putchar('\n');
        }
    }else puts("No");
}
signed main(){
    cin.tie(0);cout.tie(0);
    int t=read();
    while(t--) solve();
    return 0;
}
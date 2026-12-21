using namespace std;
# include<bits/stdc++.h>
# define int long long
void NO(){cout<<"No\n";}
void YES(){cout<<"Yes\n";}
int n;
int a[200020];
vector<int>v[100];
int p[100][100];
struct aqua{
    int x,d,cs;
    friend bool operator <(aqua a,aqua b){
        return a.x<b.x;
    }
};
void solve(){
    cin>>n;
    int g=0;
    for(int i=1;i<=n;i++) cin>>a[i],g=__gcd(g,a[i]);
    std::priority_queue<pair<int,int>,vector<pair<int,int>>, std::greater<pair<int,int>>>q;
    int S = 0;
    for(int i=1;i<=n;i++){
        a[i]/=g;
        q.emplace(a[i],i);
        S+=a[i];
        int c2=0,c3=0;
        while(a[i]%2==0)a[i]/=2,c2++;
        while(a[i]%3==0)a[i]/=3,c3++;
        v[c3].emplace_back(c2);
        if(a[i]!=1) return NO();
    }
    int Sc2=0,Sc3=0;
    while(S%2==0)S/=2,Sc2++;
    while(S%3==0)S/=3,Sc3++;
    vector<aqua>ans;
    for(int i=0;i<Sc3;i++){
        vector<pair<int,int> >ve;
        std::sort(v[i].begin(),v[i].end());
        int las=-1,cnt=0;
        for(auto x:v[i]){
            if(las==x){
                cnt++;
            }else{
                if(cnt) ve.emplace_back(las,cnt);
                las=x,cnt=1;
            }
        }
        if(cnt) ve.emplace_back(las,cnt);
        if(ve.empty()) continue;
        std::sort(ve.begin(),ve.end(),std::greater<pair<int,int>>());
        int now=0;
        for(int j=0;j<ve.size();j++){
            // cerr<<"now j"<<' '<<now<<' '<<ve[j].first<<' '<<i<<' '<<ve[j].second<<endl;
            if(j && now){
                int las = ve[j-1].first;
                for(int k=las;k>ve[j].first;k--) ans.push_back({p[k-1][i],2,now}),now<<=1;
            }
            // cerr<<"now j"<<' '<<now<<' '<<ve[j].first<<' '<<i<<' '<<ve[j].second<<endl;
            int t = min(now,ve[j].second);
            now -= t;ve[j].second -= t;
            // cerr<<"now j"<<' '<<now<<' '<<ve[j].first<<' '<<i<<' '<<ve[j].second<<endl;
            if(ve[j].second){
                int U = ((ve[j].second+2)/3);
                ans.push_back({p[ve[j].first][i],3,U});
                now = U*3 - ve[j].second;
                // cerr<<"U:"<<U<<endl;
                while(U--) v[i+1].push_back(ve[j].first);
            }
        }
        if(now) return NO();
    }
    vector<pair<int,int> >ve;
    std::sort(v[Sc3].begin(),v[Sc3].end());
    int las=-1,cnt=0;
    for(auto x:v[Sc3]){
        if(las==x){
            cnt++;
        }else{
            if(cnt) ve.emplace_back(las,cnt);
            las=x,cnt=1;
        }
    }
    if(cnt) ve.emplace_back(las,cnt);
    // for(auto [a,b]:ve)cerr<<a<<' '<<b<<endl;
    if(ve.empty()) return NO();
    std::sort(ve.begin(),ve.end(),std::greater<pair<int,int>>());
    int now=0;
    while(1){
        auto [a,ct] = ve.back();
        if(ct%2){
            if(ct==1) break;
            return NO();
        }
        ve.pop_back();
        ans.push_back({p[a][Sc3],2,ct/2});
        if(ve.size() && ve.back().first == a+1){
            ve.back().second += ct / 2;
        }else{
            ve.push_back({a+1,ct/2});
        }
    }
    // cerr<<"!!"<<endl;
    // for(auto [a,b]:ve)cerr<<a<<' '<<b<<endl;
    if(ve.size()==1 && ve.back().second==1 && ve.back().first==Sc2);
    else return NO();
    std::sort(ans.begin(),ans.end());
    vector<vector<int>>av;
    for(auto _:ans){
        int x=_.x,d=_.d,cs=_.cs;
        // cerr<<"!!!"<<x<<' '<<d<<' '<<cs<<endl;
        while(cs--){
            vector<int>__;
            for(int i=0;i<d;i++){
                // cerr<<q.top().first<<' '<<q.top().second<<'\n';
                __.push_back(q.top().second);
                q.pop();
            }
            // cerr<<endl;
            av.push_back(__);
            q.emplace(x*d,__[0]);
            // cerr<<x*d<<"!"<<endl;
        }
    }
    YES();
    cout<<av.size()<<'\n';
    for(int i=0;i<av.size();i++){
        cout<<av[i].size()<<' ';
        for(auto x:av[i]) cout<<x<<' ';
        cout<<'\n';
    }
}
void clear(){
    for(int i=0;i<60;i++) v[i].clear();
}
# undef int
int main(){
    p[0][0]=1;
    for(int i=0;i<100;i++){
        if(i) p[i][0] = p[i-1][0]*2;
        for(int j=1;j<100;j++){
            p[i][j] = p[i][j-1]*3;
        }
    }
    ios::sync_with_stdio(0),cin.tie(0);
    int t;cin>>t;while(t--)
    solve(),clear();
    return 0;
}/*

2
3
1 2 3
8
1 1 1 2 2 2 3 6

1
9
9 3 3 9 12 6 9 9 12

*/
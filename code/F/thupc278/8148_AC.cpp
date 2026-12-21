#include<bits/stdc++.h>
#define int long long
using namespace std;
using i64=long long;
constexpr int N=1000010;
int n;
int a[N],b[N];
pair<int,int>c[N];
vector<int>vec[70][70];
void solve(){
    cin>>n;
    a[n+1]=0;
    for(int i=1;i<=n;i++)cin>>a[i],a[n+1]+=a[i];
    for(int i=1;i<=n+1;i++){
        c[i]={0,0};
        b[i]=a[i];
        while(b[i]%3==0)b[i]/=3,c[i].first++;
        while(b[i]%2==0)b[i]/=2,c[i].second++;
    }
    for(int i=1;i<=n+1;i++){
        if(b[i]!=b[1]){
            cout<<"No\n";
            return;
        }
    }
    for(int i=1;i<=n;i++){
        if(c[i].first>c[n+1].first||c[i].second>c[n+1].second){
            cout<<"No\n";
            return;
        }
    }
    for(int i=0;i<=65;i++)for(int j=0;j<=65;j++)vec[i][j].clear();
    for(int i=1;i<=n;i++)vec[c[i].first][c[i].second].push_back(i);
    // for(int i=0;i<=c[n+1].first;i++){
    //     for(int j=0;j<=c[n+1].second;j++){
    //         cerr<<vec[i][j].size()<<" ";
    //     }
    //     cerr<<"\n";
    // }
    vector<vector<int> >ans;
    for(int i=0;i<c[n+1].first;i++){
        int now=-1;// 需要援助的点
        bool flag=true;// 是否清空
        for(int j=c[n+1].second;j>=0;j--){
            if(!flag){
                // 援助
                while((int)vec[i][j].size()>=2){
                    int x=vec[i][j].back();vec[i][j].pop_back();
                    int y=vec[i][j].back();vec[i][j].pop_back();
                    if(x>y)swap(x,y);
                    ans.push_back({x,y});
                    vec[i][j+1].push_back(x);
                    int t=j+1;
                    while(t<now&&vec[i][t].size()==2){
                        int x=vec[i][t].back();vec[i][t].pop_back();
                        int y=vec[i][t].back();vec[i][t].pop_back();
                        if(x>y)swap(x,y);
                        ans.push_back({x,y});
                        vec[i][t+1].push_back(x);
                        t++;
                    }
                    if(t==now){
                        while(now>j&&vec[i][now].size()%3==0)now--;
                        if(now==j)break;
                    }
                }
            }
            if((now==j||now==-1)&&vec[i][j].size()%3==0){
                now=-1;
                flag=true;
            }
            else if(flag==true&&vec[i][j].size()%3!=0){
                now=j;
                flag=false;
            }
            // cerr<<vec[i][j].size()<<" ";
        }
        // cerr<<"\n";
        for(int j=0;j<=c[n+1].second;j++){
            // cerr<<vec[i][j].size()<<" ";
            if(vec[i][j].size()%3!=0){
                cout<<"No\n";
                return;
            }
            while(!vec[i][j].empty()){
                vector<int>r={0,0,0};
                r[0]=vec[i][j].back();vec[i][j].pop_back();
                r[1]=vec[i][j].back();vec[i][j].pop_back();
                r[2]=vec[i][j].back();vec[i][j].pop_back();
                sort(r.begin(),r.end());
                ans.push_back(r);
                vec[i+1][j].push_back(r[0]);
            }
        }
        // cerr<<"\n";
    }
    // 到了最高层，直接从左往右做
    int i=c[n+1].first;
    for(int j=0;j<c[n+1].second;j++){
        if(vec[i][j].size()%2){
            cout<<"No\n";
            return;
        }
        while(!vec[i][j].empty()){
            int x=vec[i][j].back();vec[i][j].pop_back();
            int y=vec[i][j].back();vec[i][j].pop_back();
            if(x>y)swap(x,y);
            ans.push_back({x,y});
            vec[i][j+1].push_back(x);
        }
    }
    cout<<"Yes\n";
    cout<<ans.size()<<"\n";
    for(auto &v:ans){
        cout<<v.size()<<" ";
        for(auto &x:v)cout<<x<<" ";
        cout<<"\n";
    }
    return;
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int Tc=1;
    cin>>Tc;
    while(Tc--)solve();
    return 0;
}
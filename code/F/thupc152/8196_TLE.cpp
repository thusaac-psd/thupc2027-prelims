#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5,M=444;
int T,n,a[N],tot,f[N][M],tms=0;
map<int,int>mp,vis;vector<int>key;vector<int>v[M];
inline void calc(int x){if(vis.count(x))return;key.push_back(x),vis[x]=1;if(x%2==0)calc(x/2);if(x%3==0)calc(x/3);}
inline bool solve(int val,int cnt){
    if(cnt>n)return false;
    int qwq=lower_bound(key.begin(),key.end(),val)-key.begin()+1;
    if(f[qwq][cnt]==tms)return true;
    if(mp[val]>=cnt){f[qwq][cnt]=tms;return true;}
    if(val%2!=0&&val%3!=0)return false;cnt-=mp[val];
    if(val%2!=0){
        if(solve(val/3,cnt*3)){f[qwq][cnt]=tms;return true;}
        else return false;
    }else if(val%3!=0){
        if(solve(val/2,cnt*2)){f[qwq][cnt]=tms;return true;}
        else return false;
    }else{
        for(int i=0;i<=cnt-mp[val];i++){
            if(solve(val/2,i*2)&&solve(val/3,(cnt-i)*3))
                {f[qwq][cnt]=tms;return true;}
        }return false;
    }
}
inline void print(int val,int cnt){
    cnt-=mp[val];if(cnt<=0)return;
    if(val%2!=0){
        print(val/3,cnt*3);int tms=cnt;
        while(tms--){
            cout<<3<<' ';int x=lower_bound(key.begin(),key.end(),val/3)-key.begin()+1,mn=2e9;
            cout<<v[x].back()<<' ',mn=min(mn,v[x].back());v[x].pop_back();
            cout<<v[x].back()<<' ',mn=min(mn,v[x].back());v[x].pop_back();
            cout<<v[x].back()<<' ',mn=min(mn,v[x].back());v[x].pop_back();cout<<'\n';
            int y=lower_bound(key.begin(),key.end(),val)-key.begin()+1;v[y].push_back(mn);
        }
    }else if(val%3!=0){
        print(val/2,cnt*2);int tms=cnt;
        while(tms--){
            cout<<2<<' ';int x=lower_bound(key.begin(),key.end(),val/2)-key.begin()+1,mn=2e9;
            cout<<v[x].back()<<' ',mn=min(mn,v[x].back());v[x].pop_back();
            cout<<v[x].back()<<' ',mn=min(mn,v[x].back());v[x].pop_back();cout<<'\n';
            int y=lower_bound(key.begin(),key.end(),val)-key.begin()+1;v[y].push_back(mn);
        }
    }else{
        for(int i=0;i<=cnt-mp[val];i++){
            if(solve(val/2,i*2)&&solve(val/3,(cnt-i)*3)){
                print(val/2,i*2),print(val/3,(cnt-i)*3);
                int tms1=i;while(tms1--){
                    cout<<2<<' ';int x=lower_bound(key.begin(),key.end(),val/2)-key.begin()+1,mn=2e9;
                    cout<<v[x].back()<<' ',mn=min(mn,v[x].back());v[x].pop_back();
                    cout<<v[x].back()<<' ',mn=min(mn,v[x].back());v[x].pop_back();cout<<'\n';
                    int y=lower_bound(key.begin(),key.end(),val)-key.begin()+1;v[y].push_back(mn);
                }
                int tms2=cnt-i;while(tms2--){
                    cout<<3<<' ';int x=lower_bound(key.begin(),key.end(),val/3)-key.begin()+1,mn=2e9;
                    cout<<v[x].back()<<' ',mn=min(mn,v[x].back());v[x].pop_back();
                    cout<<v[x].back()<<' ',mn=min(mn,v[x].back());v[x].pop_back();
                    cout<<v[x].back()<<' ',mn=min(mn,v[x].back());v[x].pop_back();cout<<'\n';
                    int y=lower_bound(key.begin(),key.end(),val)-key.begin()+1;v[y].push_back(mn);                    
                }
            }
        }
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>T;
    while(T--){
        cin>>n;tot=0;mp.clear(),vis.clear();tms++;key.clear();for(int i=1;i<=400;i++)v[i].clear();
        for(int i=1;i<=n;i++)cin>>a[i],tot+=a[i],mp[a[i]]++;
        calc(tot);sort(key.begin(),key.end());
        bool ok=1;for(auto [val,cnt]:mp){
            int qaq=lower_bound(key.begin(),key.end(),val)-key.begin()+1,qwq=key[qaq-1];
            if(qwq!=val)ok=0;
        }if(!ok){cout<<"No\n";continue;}
        for(int i=1;i<=n;i++){
            int qwq=lower_bound(key.begin(),key.end(),a[i])-key.begin()+1;
            v[qwq].push_back(i);
        }
        if(solve(tot,1))cout<<"Yes\n",print(tot,1);
        else cout<<"No\n";
    }
    return 0;
}
/*
2
8
1 1 1 2 2 2 3 6
8
1 1 1 2 2 2 3 6
*/
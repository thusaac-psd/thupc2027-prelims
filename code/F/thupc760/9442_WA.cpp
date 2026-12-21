#include<bits/stdc++.h>
using ll=long long;
using ull=unsigned long long;
using namespace std;
const int N=1e6+5;
int T,n;
struct node{
    int a;
    vector<int> v;
};
ll ai;
vector<node> ans;
int main(){
    ios::sync_with_stdio(0),cin.tie(0);
    // freopen("test.in","r",stdin);
    // freopen("test.out","w",stdout);
    cin>>T;
    while(T--){
        cin>>n;
        map<long long,vector<int>> mp;
        ans.clear();
        for(int i=1;i<=n;++i){
            cin>>ai;
            mp[ai].emplace_back(i);
        }
        bool flag=1;
        while(mp.size()>1||(mp.size()==1&&mp.begin()->second.size()>1)){
            auto it=mp.begin();
            ll ta=it->first;
            vector tv=it->second;
            mp.erase(it);
            int vs=tv.size();
            if(vs==1){flag=0;break;}
            int sz2=0,sz3=0;
            if(mp.count(ta*2))sz2=mp[ta*2].size();
            if(mp.count(ta*3))sz3=mp[ta*3].size();
            // int besta=-1,bestb=-1;
            int amn=0;
            while((vs-amn*2)%3!=0)amn++;
            int amx=vs/2;
            while((vs-amx*2)%3!=0)amx--;
            int besta=0,bestb=0;
            if(mp.count(ta*2)){
                besta=amx;
                bestb=(vs-2*amx)/3;
            }
            else{
                besta=amn;
                bestb=(vs-2*amn)/3;
            }


            // for(int tav=amn;tav<=amx;tav+=3){
            //     int tbv=(vs-2*tav)/3;
            //     if(sz2+tav!=-1&&sz3+tbv!=-1){
            //         besta=tav;
            //         bestb=tbv;
            //         break;
            //     }
            // }
            // if(besta==-1){
            //     flag=0;
            //     break;
            // }
            int p=0;
            for(int i=0;i<besta;++i){
                int t1=tv[p],t2=tv[p+1];
                int tmn=min(t1,t2),tmx=max(t1,t2);
                ans.push_back({2,{tmn,tmx}});
                mp[ta*2].emplace_back(tmn);
                p+=2;
            }
            for(int i=0;i<bestb;++i){
                int t1=tv[p],t2=tv[p+1],t3=tv[p+2];
                int tmn=min(t1,min(t2,t3)),tmx=max(t1,max(t2,t3)),tmid=t1+t2+t3-tmn-tmx;
                ans.push_back({3,{tmn,tmid,tmx}});
                mp[ta*3].emplace_back(tmn);
                p+=3;
            }



            // bool c2=mp.count(ta*2),c3=mp.count(ta*3);
            // if(vs%2==0&&(vs%6!=0||(!c3&&c2))){
            //     for(int i=0;i<vs;i+=2){
            //         int t1=tv[i],t2=tv[i+1];
            //         int tmn=min(t1,t2),tmx=max(t1,t2);
            //         ans.push_back({2,{tmn,tmx}});
            //         mp[ta*2].emplace_back(tmn);
            //     }
            // }
            // else if(vs%3==0){
            //     if(vs%6==3&&!c3&&c2){
            //         int t1=tv[0],t2=tv[1],t3=tv[2];
            //         int tmn=min(t1,min(t2,t3)),tmx=max(t1,max(t2,t3)),tmid=t1+t2+t3-tmn-tmx;
            //         ans.push_back({3,{tmn,tmid,tmx}});
            //         mp[ta*3].emplace_back(tmn);
            //         for(int i=3;i<vs;i+=2){
            //             t1=tv[i],t2=tv[i+1];
            //             tmn=min(t1,t2),tmx=max(t1,t2);
            //             ans.push_back({2,{tmn,tmx}});
            //             mp[ta*2].emplace_back(tmn);
            //         }  
            //     }
            //     else for(int i=0;i<vs;i+=3){
            //         int t1=tv[i],t2=tv[i+1],t3=tv[i+2];
            //         int tmn=min(t1,min(t2,t3)),tmx=max(t1,max(t2,t3)),tmid=t1+t2+t3-tmn-tmx;
            //         // cout<<"#"<<tmn<<' '<<tmid<<' '<<tmx<<'\n';
            //         ans.push_back({3,{tmn,tmid,tmx}});
            //         mp[ta*3].emplace_back(tmn);
            //     }
            // }
            // else{//3+ 2k
            //     int t1=tv[0],t2=tv[1],t3=tv[2];
            //     int tmn=min(t1,min(t2,t3)),tmx=max(t1,max(t2,t3)),tmid=t1+t2+t3-tmn-tmx;
            //     ans.push_back({3,{tmn,tmid,tmx}});
            //     mp[ta*3].emplace_back(tmn);
            //     for(int i=3;i<vs;i+=2){
            //         t1=tv[i],t2=tv[i+1];
            //         tmn=min(t1,t2),tmx=max(t1,t2);
            //         ans.push_back({2,{tmn,tmx}});
            //         mp[ta*2].emplace_back(tmn);
            //     }
            // }
            
        }
        if(!flag){
            cout<<"No"<<'\n';
        }
        else{
            cout<<"Yes"<<'\n'<<ans.size()<<'\n';
            for(int i=0;i<ans.size();++i){
                cout<<ans[i].a<<' ';
                for(int j=0;j<ans[i].v.size();++j){
                    cout<<ans[i].v[j]<<' ';
                }
                cout<<'\n';
            }
        }
    }
    return 0;
}
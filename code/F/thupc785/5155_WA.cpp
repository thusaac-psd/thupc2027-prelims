#include<bits/stdc++.h>

using namespace std;

#define LL long long

int T;

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>T;
    while(T--){
        int n;
        cin>>n;
        vector<LL>a(n+1);
        LL S=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            S+=a[i];
        }
        bool can=1;
        for(int i=1;i<=n;i++){
            if(S%a[i]!=0){
                can=0;
                break;
            }
            LL d=S/a[i];
            while(d%2==0){
                d/=2;
            }
            while(d%3==0){
                d/=3;
            }
            if(d!=1){
                can=0;
                break;
            }
        }
        if(!can){
            cout<<"No\n";
            continue;
        }
        map<LL,deque<int>>mp;
        set<LL>st;
        for(int i=1;i<=n;i++){
            mp[a[i]].push_back(i);
            st.insert(a[i]);
        }
        vector<pair<int,vector<int>>>ct;
        bool ok=1;
        while(!st.empty()&&ok){
            LL v=*st.begin();
            st.erase(st.begin());
            auto it=mp.find(v);
            if(it==mp.end()||it->second.empty()){
                continue;
            }
            auto&dq=it->second;
            if(v==S){
                if(dq.size()==1){
                }
                else{
                    ok=0;
                }
                break;
            }
            if(dq.size()==1){
                ok=0;
                break;
            }
            LL cnt=dq.size();
            int am=0,bm=0;
            auto it2=mp.find(2*v);
            if(it2!=mp.end()&&it2->second.size()==1&&2*v!=S){
                am=1;
            }
            auto it3=mp.find(3*v);
            if(it3!=mp.end()&&it3->second.size()==1&&3*v!=S){
                bm=1;
            }
            LL R=cnt-2LL*am-3LL*bm;
            if(R<0||R==1){
                ok=0;
                break;
            }
            LL ap,bp;
            if(R%2==0){
                ap=R/2;
                bp=0;
            }
            else{
                ap=(R-3)/2;
                bp=1;
            }
            LL a=am+ap;
            LL b=bm+bp;
            for(LL i=0;i<a;i++){
                int x=dq.front();
                dq.pop_front();
                int y=dq.front();
                dq.pop_front();
                int bd=min(x,y);
                ct.push_back({2,{x,y}});
                LL nv=2*v;
                mp[nv].push_back(bd);
                if(!st.count(nv)){
                    st.insert(nv);
                }
            }
            for(LL i=0;i<b;i++){
                int x=dq.front();
                dq.pop_front();
                int y=dq.front();
                dq.pop_front();
                int z=dq.front();
                dq.pop_front();
                int bd=min({x,y,z});
                ct.push_back({3,{x,y,z}});
                LL nv=3*v;
                mp[nv].push_back(bd);
                if(!st.count(nv)){
                    st.insert(nv);
                }
            }
            mp.erase(it);
        }
        if(!ok){
            cout<<"No\n";
        }
        else{
            cout<<"Yes\n";
            cout<<ct.size()<<'\n';
            for(auto&op:ct){
                cout<<op.first;
                for(int id:op.second){
                    cout<<' '<<id;
                }
                cout<<'\n';
            }
        }
    }
    return 0;
}
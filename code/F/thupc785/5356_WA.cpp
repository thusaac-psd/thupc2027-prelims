#include<bits/stdc++.h>

using namespace std;

#define LL long long

int T;
LL S;
map<LL,deque<int>> mp;
set<LL> st;
vector<pair<int,vector<int>>> res;

void add(LL v,int id){
    if(mp[v].empty()){
        st.insert(v);
    }
    mp[v].push_back(id);
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>T;
    while(T--){
        int n;
        cin>>n;
        vector<LL> a(n+1);
        S=0;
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
        mp.clear();
        st.clear();
        res.clear();
        for(int i=1;i<=n;i++){
            add(a[i],i);
        }
        bool ok=1;
        while(!st.empty()&&ok){
            LL v=*st.begin();
            st.erase(st.begin());
            auto it=mp.find(v);
            if(it==mp.end()||it->second.empty()){
                continue;
            }
            auto&dq=it->second;
            LL c=dq.size();
            if(v==S){
                if(c!=1){
                    ok=0;
                }
                break;
            }
            if(c==1){
                ok=0;
                break;
            }
            LL w2=2*v,w3=3*v;
            LL c2=0,c3=0;
            auto it2=mp.find(w2);
            if(it2!=mp.end()){
                c2=it2->second.size();
            }
            auto it3=mp.find(w3);
            if(it3!=mp.end()){
                c3=it3->second.size();
            }
            LL aa=-1,bb=-1;
            if(w2==S){
                if(c>=2&&(c-2)%3==0){
                    LL b0=(c-2)/3;
                    bool fg=1;
                    if(w3!=S){
                        if(c3==0&&b0==1){
                            fg=0;
                        }
                        if(c3==1&&b0==0){
                            fg=0;
                        }
                    }else{
                        if(c3+b0!=1){
                            fg=0;
                        }
                    }
                    if(fg){
                        aa=1;
                        bb=b0;
                    }
                }
            }else if(w3==S){
                if(c>=3&&(c-3)%2==0){
                    LL a0=(c-3)/2;
                    bool fg=1;
                    if(w2!=S){
                        if(c2==0&&a0==1){
                            fg=0;
                        }
                        if(c2==1&&a0==0){
                            fg=0;
                        }
                    }else{
                        if(c2+a0!=1){
                            fg=0;
                        }
                    }
                    if(fg){
                        aa=a0;
                        bb=1;
                    }
                }
            }else{
                for(LL b0=c/3;b0>=0;b0--){
                    if((c-3*b0)%2!=0){
                        continue;
                    }
                    LL a0=(c-3*b0)/2;
                    if(a0<0){
                        continue;
                    }
                    bool fg=1;
                    if(w2!=S){
                        if(c2==0&&a0==1){
                            fg=0;
                        }
                        if(c2==1&&a0==0){
                            fg=0;
                        }
                    }else{
                        if(c2+a0!=1){
                            fg=0;
                        }
                    }
                    if(w3!=S){
                        if(c3==0&&b0==1){
                            fg=0;
                        }
                        if(c3==1&&b0==0){
                            fg=0;
                        }
                    }else{
                        if(c3+b0!=1){
                            fg=0;
                        }
                    }
                    if(fg){
                        aa=a0;
                        bb=b0;
                        break;
                    }
                }
            }
            if(aa==-1){
                ok=0;
                break;
            }
            for(LL i=0;i<aa;i++){
                int x=dq.front();
                dq.pop_front();
                int y=dq.front();
                dq.pop_front();
                int id=min(x,y);
                res.push_back({2,{x,y}});
                add(w2,id);
            }
            for(LL i=0;i<bb;i++){
                int x=dq.front();
                dq.pop_front();
                int y=dq.front();
                dq.pop_front();
                int z=dq.front();
                dq.pop_front();
                int id=min({x,y,z});
                res.push_back({3,{x,y,z}});
                add(w3,id);
            }
            mp.erase(it);
        }
        if(!ok){
            cout<<"No\n";
        }else{
            cout<<"Yes\n";
            cout<<res.size()<<'\n';
            for(auto&op:res){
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
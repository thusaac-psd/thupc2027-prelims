#include <bits/stdc++.h>
using namespace std;
#define int long long
int n;
signed main(){
    cin>>n;
    if(n&1){
        cout<<(n+1>>1)<<'\n';
        for(int i=2;i<=n/2+2;i++){
            cout<<i<<" "<<i+n/2-1;
            if(i<=n/2+1)cout<<"\n";
        }
        cout<<endl;
        set<int>q;
        for(int i=1;i<=n;i++)q.insert(i);
        for(int i=2;i<=n/2+2;i++){
            char c;
            cin>>c;
            if(c=='1'){
                while((*q.begin())<i)q.erase(q.begin());
                while((*prev(q.end()))>=i+n/2)q.erase(prev(q.end()));
            }else{
                while(1){
                    auto it=q.lower_bound(i);
                    if(it!=q.end()&&(*it)<i+n/2){
                        q.erase(it);
                    }else break;
                }
            }
        }
        // assert(q.size()==1);
        cout<<(*q.begin());
    }else{
        cout<<n/2<<'\n';
        for(int i=2;i<=n/2+1;i++){
            cout<<i<<" "<<i+n/2-1;
            if(i<=n/2)cout<<"\n";
        }
        cout<<endl;
        set<int>q;
        for(int i=1;i<=n;i++)q.insert(i);
        for(int i=2;i<=n/2+1;i++){
            char c;
            cin>>c;
            if(c=='1'){
                while((*q.begin())<i)q.erase(q.begin());
                while((*prev(q.end()))>=i+n/2)q.erase(prev(q.end()));
            }else{
                while(1){
                    auto it=q.lower_bound(i);
                    if(it!=q.end()&&(*it)<i+n/2){
                        q.erase(it);
                    }else break;
                }
            }
        }
        // assert(q.size()==1);
        cout<<(*q.begin());
    }
}
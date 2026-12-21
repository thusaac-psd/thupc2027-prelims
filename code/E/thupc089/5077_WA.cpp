#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int lst[30],cnt[30],c[N];
vector < pair < int , int > > vec;
inline void solve(int k,int l,int r){
    int mid=(l+r)>>1; 
    if (l!=r) solve(k+1,l,mid);
    if (cnt[k]%4==1) lst[k]=l;
    if (cnt[k]%4==2) vec.push_back({lst[k],r}); 
    cnt[k]++;
    if (l!=r) solve(k+1,mid+1,r);
}
int main(){
    int n;cin>>n;
    vec.push_back({1,(n+1)>>1});
    solve(1,1,(n+1)>>1);
    solve(1,((n+1)>>1)+1,n);
    cout<<vec.size()<<endl;cout.flush();
    for (int i=0;i<vec.size();i++){
        int x=vec[i].first,y=vec[i].second;
        cout<<x<<' '<<y<<endl;cout.flush();
    }
    string str;cin>>str;
    str=str;
    for (int i=0;i<vec.size();i++){
        int x=vec[i].first,y=vec[i].second;
        if (str[i]=='1') c[x]+=1,c[y+1]-=1;
        else c[1]++,c[x]-=1,c[y+1]+=1;
    }
    for (int i=1;i<=n;i++){
        c[i]+=c[i-1];
        if (c[i]==vec.size()){
            cout<<i<<endl;cout.flush();
            return 0; 
        }
    } 
    return 0;
}
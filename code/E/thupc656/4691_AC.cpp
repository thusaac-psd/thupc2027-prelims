#include<bits/stdc++.h>
#define pii pair<int,int>
using namespace std;

vector<pii> q;

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n;
    cin>>n;
    int times=n/2+n%2;
    cout<<times<<"\n";
    cout<<1<<" "<<n/2<<endl;
    cout.flush();
    for(int i=n/2,j=n/2+1;(i>=1 && j<=n && (i!=1 || j!=n));i--,j++){
        q.push_back({i,j});
        cout<<i<<" "<<j<<endl;
        cout.flush();
    }
    char c;
    cin>>c;
    bool flag=c-'0';//0: 在右半边，1: 在左半边
    int fst=-1;
    for(int i=0;i<q.size();i++){
        cin>>c;
        if(c=='1' && fst==-1){
            fst=i;
        }
    }
    if(fst==-1){
        if(flag){
            cout<<1<<"\n";
        }else{
            cout<<n<<"\n";
        }
    }else{
        if(flag){
            cout<<q[fst].first<<"\n";
        }else{
            cout<<q[fst].second<<"\n";
        }
    }
    cout.flush();
    return 0;
}
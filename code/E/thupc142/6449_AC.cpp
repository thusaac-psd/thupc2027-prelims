#include<bits/stdc++.h>
#define mp make_pair
using namespace std;
typedef pair<int,int> pii;
const int N=1e5+10;
int n;
int cnt;
vector<pii>ans;
vector<pii>s[22];
char str[N];
set<int>st;
void del(int l,int r){
    auto it=st.lower_bound(l);
    while(it!=st.end()&&*it<=r){
        st.erase(it);
        it=st.lower_bound(l);
    }
}
void solve(){
    cin>>n;
    ans.clear();
    s[0].push_back(mp(1,n));
    pii tag=mp(0,0);
    ans.push_back(mp(1,(1+n)>>1));
    for(int i=0;i<=20;i++){
        if(s[i].empty())break;
        int j=0;
        if(tag!=mp(0,0)){
            int l=s[i][0].first,r=s[i][0].second;
            int mid=(l+r)>>1;
            ans.push_back(mp(mid+1,tag.second));
            tag=mp(0,0);
        }
        for(;j+1<s[i].size();j+=2){
            int l1=s[i][j].first,r1=s[i][j].second,l2=s[i][j+1].first,r2=s[i][j+1].second;
            int mid1=(l1+r1)>>1,mid2=(l2+r2)>>1;
            ans.push_back(mp(mid1+1,mid2));
        }
        if(i&&j<s[i].size()){
            int l=s[i][s[i].size()-1].first,r=s[i][s[i].size()-1].second;
            int mid=(l+r)>>1;
            tag=mp(l,mid);
        }
        for(j=0;j<s[i].size();j++){
            int l=s[i][j].first,r=s[i][j].second;
            int mid=(l+r)>>1;
            if(l^mid)s[i+1].push_back(mp(l,mid));
            if((mid+1)^r)s[i+1].push_back(mp(mid+1,r));
        }
    }
    if(tag!=mp(0,0))ans.push_back(tag);
    cout<<ans.size()<<endl;
    for(auto x:ans)cout<<x.first<<' '<<x.second<<endl;
    fflush(stdout);
    cin>>str;
    st.clear();
    for(int i=1;i<=n;i++)st.insert(i);
    for(int i=0;i<ans.size();i++){
        int l=ans[i].first,r=ans[i].second;
        if(str[i]=='0'){
            del(l,r);
        }else{
            del(1,l-1);
            del(r+1,n);
        }
    }
    cout<<*st.begin()<<endl;
    fflush(stdout);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t=1;
    // cin>>t;
    while(t--){
        solve();
    }
    return 0;
}
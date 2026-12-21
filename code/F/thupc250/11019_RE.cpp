#include<bits/stdc++.h>
#define int long long
using namespace std;
constexpr int N=2e5+1,Inf=0x3f3f3f3f3f3f3f3f;
int T,n,sum,ans;
array<int,3>a[N];
vector<array<int,4> >cons;
void clear(){
    ans=1,sum=0;
    for(int i=1;i<=n;i++)
        a[i][0]=a[i][1]=a[i][2]=0;
    cons.clear();
    return;
}
vector<int>calc(vector<int>vec){
    if(!ans)
        return vector<int>();
    int min2=Inf,min3=Inf;
    for(auto id:vec)
        min2=min(min2,a[id][1]),min3=min(min3,a[id][2]);
    for(auto id:vec)
        a[id][1]-=min2,a[id][2]-=min3;
    if(!min2&&!min3){
        ans=0;
        return vector<int>();
    }
    vector<int>ret,v2,v3,tmp;
    for(auto id:vec){
        if(!a[id][1]&&!a[id][2])
            ret.push_back(id);
        else if(!a[id][1])
            v3.push_back(id);
        else if(!a[id][2])
            v2.push_back(id);
        else
            tmp.push_back(id);
    }
    vec.swap(tmp);
    if(!vec.empty())
        vec=calc(vec);
    tmp.clear();
    for(auto id:vec){
        if(!a[id][1]&&!a[id][2])
            ret.push_back(id);
        else if(!a[id][1])
            v3.push_back(id);
        else if(!a[id][2])
            v2.push_back(id);
        else
            tmp.push_back(id);
    }
    if(!tmp.empty()){
        assert(0);
        ans=0;
        return vector<int>();
    }
    if(!v2.empty())
        v2=calc(v2);
    if(!v3.empty())
        v3=calc(v3);
    for(auto id:v2)
        if(!a[id][1]&&!a[id][2])
            ret.push_back(id);
        else{
            ans=0;
            assert(0);
        }
    for(auto id:v3)
        if(!a[id][1]&&!a[id][2])
            ret.push_back(id);
        else{
            ans=0;
            assert(0);
        }
    if(!ans)
        return vector<int>();
    while(min3&&ret.size()%3==0){
        tmp.clear();
        for(int j=0;j<ret.size();j+=3){
            cons.push_back({3,ret[j],ret[j+1],ret[j+2]});
            tmp.push_back(min({ret[j],ret[j+1],ret[j+2]}));
        }
        ret.swap(tmp);
        min3--;
    }
    while(min2&&ret.size()%2==0){
        tmp.clear();
        for(int j=0;j<ret.size();j+=2){
            cons.push_back({2,ret[j],ret[j+1],0});
            tmp.push_back(min(ret[j],ret[j+1]));
        }
        ret.swap(tmp);
        min2--;
    }
    for(auto id:ret)
        a[id][1]+=min2,a[id][2]+=min3;
    return ret;
}
void task(){
    clear();
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i][0];
        sum+=a[i][0];
    }
    for(int i=1,val;i<=n;i++){
        if(sum%a[i][0]){
            cout<<"No\n";
            return;
        }
        val=sum/a[i][0];
        while(val%2==0)
            a[i][1]++,val/=2;
        while(val%3==0)
            a[i][2]++,val/=3;
        if(val!=1){
            cout<<"No\n";
            return;
        }
    }
    vector<int>tmp;
    for(int i=1;i<=n;i++)
        tmp.push_back(i);
    calc(tmp);
    if(!ans){
        cout<<"No\n";
        return;
    }
    cout<<"Yes\n"<<cons.size()<<'\n';
    for(auto arr:cons){
        cout<<arr[0]<<' ';
        for(int i=1;i<=arr[0];i++)
            cout<<arr[i]<<" \n"[i==arr[0]];
    }
    return;
}
string program(){
    cin.tie(nullptr)->ios::sync_with_stdio(0);
    for(cin>>T;T;T--)
        task();
    return"H17";
}
string H17=program();
signed main(){
    return 0;
}
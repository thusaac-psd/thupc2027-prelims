#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<algorithm>
using namespace std;
int t;
int n;
const int N=200010;
long long a[N];
struct aa{
    int num,x,y,z;
};
int tot,st[N];
pair<int,int> Ask(long long &x){
    int num3=0,num2=0;
    while(x%2==0){
        num2++;
        x/=2;
    }
    while(x%3==0){
        num3++;
        x/=3;
    }
    return make_pair(num2,num3);
}
void solve(){
    cin>>n;
    priority_queue<pair<long long,int> >q;
    long long sum=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        sum+=a[i];
        q.push(make_pair(-a[i],i));
    }
    vector<aa>ans;
    while((int)q.size()!=1){
        long long md=q.top().first;
        int cnt=0;
        while(q.size()&&q.top().first==md){
            cnt++;
            st[cnt]=q.top().second;
            q.pop();
        }
        md=-md;
        long long u=sum/md;
        pair<int,int> num0=Ask(u);
        //cout<<md<<" "<<cnt<<" "<<num0.first<<" "<<num0.second<<endl;
        if(u!=1||cnt==1){
            cout<<"No\n";
            return;
        }
        int num2=num0.first,num3=num0.second;
        aa w;
        if(!num2){
            if(cnt%3){
                cout<<"No\n";
                return;
            }
            w.num=3;
            for(int i=1;i<=cnt;i+=3){
                sort(st+i,st+i+3);
                q.push(make_pair(-md*3,st[i]));
                w.x=st[i],w.y=st[i+1],w.z=st[i+2];
                ans.push_back(w);
            }
        }
        else if(!num3){
            if(cnt%2){
                cout<<"No\n";
                return;
            }
            w.num=2;
            for(int i=1;i<=cnt;i+=2){
                sort(st+i,st+i+2);
                q.push(make_pair(-md*2,st[i]));
                w.x=st[i],w.y=st[i+1];
                ans.push_back(w);
            }
        }
        else{
            if(cnt%2){
                w.num=3;
                for(int i=1;i<=1;i+=3){
                    sort(st+i,st+i+3);
                    q.push(make_pair(-md*3,st[i]));
                    w.x=st[i],w.y=st[i+1],w.z=st[i+2];
                    ans.push_back(w);
                }
                w.num=2;
                for(int i=4;i<=cnt;i+=2){
                    sort(st+i,st+i+2);
                    q.push(make_pair(-md*2,st[i]));
                    w.x=st[i],w.y=st[i+1];
                    ans.push_back(w);
                }
            }
            else{
                if(cnt%2){
                    cout<<"No\n";
                    return;
                }
                w.num=2;
                for(int i=1;i<=cnt;i+=2){
                    sort(st+i,st+i+2);
                    q.push(make_pair(-md*2,st[i]));
                    w.x=st[i],w.y=st[i+1];
                    ans.push_back(w);
                }
            }
        }
    }
    cout<<"Yes\n";
    for(auto w:ans){
        cout<<w.num<<" "<<w.x<<" "<<w.y;
        if(w.num==3)cout<<" "<<w.z<<"\n";
        else cout<<"\n";
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>t;
    while(t--)solve();
    return 0;
}
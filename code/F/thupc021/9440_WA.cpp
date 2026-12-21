#include<bits/stdc++.h>
#define int long long
using namespace std;
int n;
int a[300005];
int sum;
int cnt2,cnt3;
struct node{
    int d,x,y,z;
};
vector<node> ans;
int get(int x){
    while(x%2==0){
        x/=2;
    }
    while(x%3==0){
        x/=3;
    }
    return x;
}
bool sol(int cnt){
    ans.clear();
    map<int,vector<int>> e;
    for(int i=1;i<=n;i++){
        e[a[i]].push_back(i);
    }
    for(auto &it:e){
        int x=it.first;
        vector<int> &v=it.second;
        int ccnt=v.size();
        if(x==sum){
            return ccnt==1;
        }
        int sheng=sum/x;
        if(sheng%2!=0&&sheng%3!=0){
            return 0;
        }
        int cnt2=0;
        int cnt3=0;
        if(sheng%2==0&&sheng%3==0){
            if(cnt==0){
                if(ccnt%2==0){
                    cnt2=ccnt/2;
                }else{
                    if(ccnt<3){
                        return 0;
                    }
                    cnt2=(ccnt-3)/2;
                    cnt3=1;
                }
            }else{
                int r=ccnt%3;
                if(r==0){
                    cnt3=ccnt/3;
                }else if(r==1){
                    if(ccnt<4){
                        return 0;
                    }
                    cnt3=(ccnt-4)/3;
                    cnt2=2;
                }else{
                    cnt3=(ccnt-2)/3;
                    cnt2=1;
                }
            }
        }else if(sheng%2==0){
            if(ccnt%2!=0){
                return 0;
            }
            cnt2=ccnt/2;
        }else{
            if(ccnt%3!=0){
                return 0;
            }
            cnt3=ccnt/3;
        }
        int pos=0;
        for(int j=1;j<=cnt2;j++){
            int x1=v[pos++];
            int x2=v[pos++];
            ans.push_back({2,x1,x2,0});
            e[2*x].push_back(min(x1,x2));
        }
        for(int j=1;j<=cnt3;j++){
            int x1=v[pos++];
            int x2=v[pos++];
            int x3=v[pos++];
            ans.push_back({3,x1,x2,x3});
            e[3*x].push_back(min(x1,min(x2,x3)));
        }
        v.clear();
    }
    return 0;
}
signed main(){
    int T;
    cin>>T;
    while(T--){
        cin>>n;
        sum=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            sum+=a[i];
        }
        bool flag=1;
        for(int i=1;i<=n;i++){
            if(sum%a[i]!=0){
                flag=0;
                break;
            }
            if(get(sum/a[i])!=1){
                flag=0;
                break;
            }
        }
        if(flag==0){
            cout<<"no\n";
            continue;
        }
        if(sol(0)||sol(1)){
            cout<<"yes\n";
            cout<<ans.size()<<"\n";
            for(auto x:ans){
                cout<<x.d<<" "<<x.x<<" "<<x.y;
                if(x.d==3){
                    cout<<" "<<x.z;
                }
                cout<<"\n";
            }
            continue;
        }
        cout<<"no\n";
        
    }
    return 0;
}
#include<bits/stdc++.h>
using namespace std;
#define int long long
bool check(int x){
    while(x%2==0) x/=2;
    while(x%3==0) x/=3;
    return x==1;
}
int t,n,a[200005],s;
struct node{
    int op,x,y,z;
};
signed main(){
    cin>>t;
    while(t--){
        cin>>n;
        s=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            s+=a[i];
        }
        bool flag=1;
        for(int i=1;i<=n;i++)
            if(!check(s/a[i])||s%a[i]) flag=0;
        if(!flag) cout<<"no\n";
        else{
            vector<node>op;
            map<int,vector<int> >mp;
            for(int i=1;i<=n;i++) mp[a[i]].push_back(i);
            for(auto it=mp.begin();it!=mp.end()&&(it->first)<s;it++){
                int w=it->first,t=0,d=0;
                vector<int>id=it->second;
                if(id.size()==1){
                    flag=0;
                    break;
                }if(s%(w*2)!=0){
                    if(id.size()%3!=0){
                        flag=0;
                        break;
                    }t=id.size()/3;
                }else if(s%(w*3)!=0){
                    if(id.size()%2!=0){
                        flag=0;
                        break;
                    }d=id.size()/2;
                }else{
                    if(id.size()%2==0) d=id.size()/2;
                    else if(id.size()%3==0) t=id.size()/3;
                    else t=1,d=(id.size()-3)/2;
                }
                int pos=0;
                for(int i=1;i<=t;i++){
                    op.push_back(node{3,id[pos],id[pos+1],id[pos+2]});
                    mp[3*w].push_back(min(id[pos],min(id[pos+1],id[pos+2])));
                    pos+=3;
                }
                for(int i=1;i<=d;i++){
                    op.push_back(node{2,id[pos],id[pos+1]});
                    mp[2*w].push_back(min(id[pos],id[pos+1]));
                    pos+=2;
                }
            }
            if(!flag) cout<<"no\n";
            else{
                cout<<"yes\n";
                cout<<op.size()<<"\n";
                for(auto d:op){
                    cout<<d.op<<" "<<d.x<<" "<<d.y<<" ";
                    if(d.op==3) cout<<d.z;
                    cout<<"\n";
                }
            }
        }
    }
    return 0;
}
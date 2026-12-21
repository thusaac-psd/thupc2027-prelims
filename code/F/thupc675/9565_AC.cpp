#include <bits/stdc++.h>

using namespace std;

#define int long long 

struct mc{
    int x,y,z;
};

const int N=2e5+100,INF=4e18;
int t;
int n,a[N];
vector<int> f[60][60];
int A,B;
vector<mc> ans;

int find(int x,int y){
    if(y>B)
        return 0;
    auto &v=f[x][y];
    if(!v.empty()){
        int i=v.back();
        v.pop_back();
        return i;
    }
    int op[3]={0,0,0};
    for(int i=0;i<3;++i){
        op[i]=find(x,y+1);
        if(!op[i])
            return 0;
    }
    sort(op,op+3);
    ans.push_back({op[0],op[1],op[2]});
    return op[0];
}

signed main(){
    cin>>t;
    while(t--){
        for(int i=0;i<60;++i){
            for(int j=0;j<60;++j)
                f[i][j].clear();
        }
        ans.clear();
        cin>>n;
        int mi=INF;
        for(int i=1;i<=n;++i){
            cin>>a[i];
            mi=min(mi,a[i]);
        }
        while(mi%2==0)
            mi/=2;
        while(mi%3==0)
            mi/=3;
        bool st=0;
        int sum=0;
        for(int i=1;i<=n;++i){
            if(a[i]%mi!=0){
                cout<<"No\n";
                st=1;
                break;
            }
            a[i]/=mi;
            sum+=a[i];
        }
        if(st)
            continue;
        A=B=0;
        while(sum%2==0){
            sum/=2;
            ++A;
        }
        while(sum%3==0){
            sum/=3;
            ++B;
        }
        if(sum!=1){
            cout<<"No\n";
            continue;
        }
        for(int i=1;i<=n;++i){
            int x=0,y=0;
            while(a[i]%2==0){
                a[i]/=2;
                ++x;
            }
            while(a[i]%3==0){
                a[i]/=3;
                ++y;
            }
            f[A-x][B-y].push_back(i);
        }
        for(int i=A;i>0;--i){
            for(int j=0;j<=B;++j){
                while(!f[i][j].empty()){
                    int x=find(i,j),y=find(i,j);
                    if(!y){
                        st=1;
                        break;
                    }
                    if(x>y)
                        swap(x,y);
                    ans.push_back({x,y,0});
                    f[i-1][j].push_back(x);
                }
            }
            if(st)
                break;
        }
        //cout<<"!!"<<st<<endl;
        if(st || find(0,0)==0){
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
        cout<<ans.size()<<'\n';
        for(int i=0;i<ans.size();++i){
            if(ans[i].z==0)
                cout<<"2 "<<ans[i].x<<" "<<ans[i].y<<"\n";
            else
                cout<<"3 "<<ans[i].x<<" "<<ans[i].y<<" "<<ans[i].z<<"\n";
        }
    }
    return 0;
}
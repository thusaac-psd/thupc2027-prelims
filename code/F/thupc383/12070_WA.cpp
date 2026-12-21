#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+100;
const int INF=2e18;
int n,a[N*4];
struct node{
    int id,v;
}b[N],b1[N];
inline bool cmp(const node &x,const node &y){
    return x.v<y.v;
}
int c[N];
// int sum[N],sum1[N];
map<int,int> mp,vis;
map<int,vector<int>> vis1;
/*
我们可以从小到大去做
你可以发现一个性质
如果从小到大去做的话优先考虑*2的情况
因为一个数/3<一个数/2
然后？
不对，我之前都在想什么
我们直接先考虑*2的需不需要
然后在考虑*3的需不需要
因为他们要是再往下走的话会在x*6相遇
不难发现不论如何怎么合并（有解的前提下）他们的总和是不变的
我们只需要考虑后面的第1/2步怎么走即可
*/
vector<pair<pair<int,int>,int>> tmp;
inline void work(int fir,int &sec,int pt,int val){
    if (val==0) return;
    while (sec-val<=(int)vis1[fir].size()-pt){
        // if (!vis1[fir].size()) break;
        int i=vis1[fir].back();
        vis1[fir].pop_back();
        // if (!vis1[fir].size()) break;
        int j=vis1[fir].back();
        vis1[fir].pop_back();
        int kl=-INF;
        if (pt==3){
            kl=vis1[fir].back();
            vis1[fir].pop_back();
        }
        if (i>j) swap(i,j);
        if (j>kl&&pt==3) swap(j,kl);
        if (i>j) swap(i,j); 
        tmp.push_back({{i,j},kl});
        vis1[fir*pt].push_back(i);
    }
    sec-=val;
}
inline void solve(){
    mp.clear();tmp.clear();
    vis.clear();vis1.clear();
    cin>>n;
    int sumtot=0;
    for (int i=1;i<=n;++i){
        cin>>a[i];sumtot+=a[i];
        b[i].id=i;
        b[i].v=a[i];
        c[i]=a[i];
        mp[a[i]]++;
        vis1[a[i]].push_back(i);
    }
    stable_sort(b+1,b+1+n,cmp);
    stable_sort(c+1,c+1+n);
    int tot=unique(c+1,c+1+n)-c-1;
    for (int i=1;i<=n;++i) b[i].v=lower_bound(c+1,c+1+tot,b[i].v)-c;
    for (auto v:mp){
        if (v.first==sumtot){
            cout<<"Yes\n";
            break;
        }
        if (v.second<2){
            cout<<"No\n";
            return;
        }
        int sum1=0,sum2=0;
        if (v.first*2<=sumtot){
            if (mp.count(v.first*2)){
                sum1=mp[v.first*2];
            }
        }
        if (v.first*2<=sumtot)
        if (mp.count(v.first*3)){
            sum2=mp[v.first*3];
        }
        int val=v.second/6;
        int tag=0;
        if (!(v.first&1)){
            if (mp.count(v.first*3/2)){
                tag=mp.count(v.first*3/2);
            }
        }
        if (val)
        if ((sum1&&!sum2)||(sum2>=2&&sum1<2)){
            sum1+=val*3;
            work(v.first,v.second,2,val*6);
        }else if (!sum1&&sum2||(sum1>=2&&sum2<=1)){
            sum2+=val*2;
            work(v.first,v.second,3,val*6);
        }else {
            if (!tag){
                // if (sum1&&sum1<2&&sum2&&sum2<2){
                    int tmpp=v.second/5;
                    if (tmpp&1){
                        sum1+=(tmpp/2+1);
                        work(v.first,v.second,2,(tmpp/2+1)*5);
                        sum2+=(tmpp/2);
                        work(v.first,v.second,3,((tmpp/2)*5));
                    }else{
                        sum1+=tmpp/2;
                        work(v.first,v.second,2,(tmpp/2)*5);
                        sum2+=tmpp/2;
                        work(v.first,v.second,3,((tmpp/2)*5));
                    }
                // }
            }else{
                if (tag<4){
                    sum2+=1;
                    work(v.first,v.second,3,3);
                    val=v.second/6;
                }
                sum1+=val*3;
                work(v.first,v.second,2,val*6);
            }
        }
        if (v.second==5){
            sum1+=1;
            work(v.first,v.second,2,2);
            sum2+=1;
            work(v.first,v.second,3,3);
        }else if (v.second==4){
            sum1+=2;
            work(v.first,v.second,2,4);
        }else if (v.second==3){
            sum2+=1;
            work(v.first,v.second,3,3);
        }else{
            sum1+=1;
            work(v.first,v.second,2,2);
        }
        if (sum1) mp[v.first*2]=sum1;
        if (sum2) mp[v.first*3]=sum2;
        if (v.second){
            cout<<"No\n";
            return;
        }
        if (sum1&&v.first*2>sumtot){
            cout<<"No\n";
            return;
        }
        if (sum2&&v.first*3>sumtot){
            cout<<"No\n";
            return;
        }
    }
    cout<<tmp.size()<<"\n";
    for (auto v:tmp){
        if (v.second==-2e18){
            cout<<2<<" "<<v.first.first<<" "<<v.first.second<<"\n";
        }else{
            cout<<3<<" "<<v.first.first<<" "<<v.first.second<<" "<<v.second<<"\n";
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int T;cin>>T;
    while (T--) solve();
    return 0;
}
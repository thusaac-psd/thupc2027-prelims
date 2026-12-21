#include<bits/stdc++.h>
using namespace std;

struct node{
    int l,r;
};
vector<node> que;
string s;

node res;
void get_que(int l,int r){
    if(r-l>=3){
        int mid=(l+r)>>1;
        int midl=(l+mid)>>1,midr=(mid+1+r)>>1;
        que.push_back((node){midl+1,midr});
        get_que(l,mid),get_que(mid+1,r);
    }else if(r-l==2){
        if(res.l==-1){
            res=(node){l,l+1};
        }else{
            que.push_back((node){res.r,l});
            res.l=-1;
        }
    }
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(0);
    int n;
    cin>>n;
    if(n==1){
        cout<<"0\n";
        cout.flush();
        cout<<"1\n";
        cout.flush();
    }else{
        int mid=(n+1)/2;
        que.push_back((node){1,mid});
        res=(node){-1,0};
        get_que(1,n);
        if(res.l!=-1) que.push_back((node){res.l,res.l});
        cout<<que.size()<<'\n';
        for(int i=0;i<que.size();i++){
            cout<<que[i].l<<" "<<que[i].r<<"\n";
        }
        cout.flush();
        cin>>s;
        int l=1,r=n;
        for(int i=0;i<que.size();i++){
            int p=max(que[i].l,l),q=min(que[i].r,r);
            if(p>q) continue;
            if(s[i]=='0'){
                if(p==l) l=q+1;
                else r=p-1;
            }else{
                l=p,r=q;
            }
        }
        cout<<l<<endl;
    }
}
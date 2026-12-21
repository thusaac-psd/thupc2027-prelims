#include<bits/stdc++.h>
using namespace std;
long long n,q,c[100001],t[100001],notnum=0,tot=0;
bool is[10001];
long long sleep(){
    memset(is,0,sizeof(is));
    long long time=0,num=0;
    while(num<n){
        long long cnt=0;
        for(long long i=1;i<=n;i++){
            if((t[i]==time || num>=c[i]) && !is[i]){
                cnt++;
                is[i] = 1;
            }
        }
        if(cnt!=0){
            num += cnt;
        }
        else{
            time++;
        }
    }
    return time;
}
int main(){

    cin>>n>>q;
    for(long long i=1;i<=n;i++){
        cin>>c[i]>>t[i];
        if(t[i]==-1){
            notnum++;
        }
        if(c[i]>n){
            tot++;
        }
    }
    cout<<sleep()<<endl;
    while(q--){
        long long id,cc,tt;
        cin>>id>>cc>>tt;
        if(t[id]!=-1 && tt==-1){
            notnum++;
        }
        else if(t[id]==-1 && tt!=-1){
            notnum--;
        }
        if(c[id]<=n && cc>n){
            tot++;
        }
        else if(c[id]>n && cc<=n){
            tot--;
        }
        c[id] = cc;
        t[id] = tt;
        if(notnum==n || tot==n){
            cout<<-1<<endl;
            continue;
        }
        cout<<sleep()<<endl;
    }

    return 0;
}

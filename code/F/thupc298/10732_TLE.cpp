#include<bits/stdc++.h>
using namespace std;
long long t,n,h,a[200005],ne,suo;
unordered_map<long long,int> m;
unordered_map<long long,priority_queue<int> >wz;
deque<long long> q,ds,dss;
void dfs(){
    stack<long long> p;
    while(m.count(q.front())&&m[q.front()]>0){
        m[q.front()]--;
        p.push(q.front());
        q.pop_front();
        ne--;
    }
    if(ne==0)return;
    long long l=q.front();
    q.pop_front();
    if(l*2<=suo&&q.size()+2<=ne){
        ds.push_back(l*2);
        dss.push_back(2);
        q.push_back(l*2);
        q.push_back(l*2);
        dfs();
        if(ne==0)return;
        q.pop_back();
        q.pop_back();
        ds.pop_back();
        dss.pop_back();
    }
    if(l*3<=suo&&q.size()+3<=ne){
        ds.push_back(l*3);
        dss.push_back(3);
        q.push_back(l*3);
        q.push_back(l*3);
        q.push_back(l*3);
        dfs();
        if(ne==0)return;
        q.pop_back();
        q.pop_back();
        q.pop_back();
        ds.pop_back();
        dss.pop_back();
    }
    q.push_front(l);
    while(p.size()){
        q.push_back(p.top());
        m[p.top()]++;
        p.pop();
        ne++;
    }
}
int main(){
    cin>>t;
    while(t--&&cin>>n){
        m.clear();wz.clear();q.clear();ds.clear();dss.clear();
        h=0,ne=n,suo=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            h+=a[i];
        }
        for(int i=1;i<=n;i++){
            if(h%a[i]!=0){
                h=-1;
                break;
            }
            a[i]=h/a[i];
            m[a[i]]++;
            wz[a[i]].push(-i);
            suo=max(suo,a[i]);
        }
        if(h==-1){
            cout<<-1<<endl;
            continue;
        }
        q.push_back(1);
        dfs();
        if(ne==0){
            cout<<"Yes"<<endl;
            while(!ds.empty()) {
                long long nw=ds.back(),cnt=dss.back();ds.pop_back();dss.pop_back();
                cout<<cnt<<" ";
                int k=0;
                for(int j=1;j<=cnt;j++) {
                    long long pos=-wz[nw].top();wz[nw].pop();
                    if(j==1) k=pos;
                    cout<<pos<<" ";
                }
                wz[nw/cnt].push(-k);
                cout<<endl;
            }
        }
        else cout<<"No"<<endl;
    }
    return 0;
}
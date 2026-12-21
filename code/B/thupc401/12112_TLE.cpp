#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define pb push_back
const int M=200050;
const int N=15000005;

int n;
string song[M];
vector<int>vec[N];
char letter[N];
bool finish[N];
int fail[N],dep[N],order[N];
int nodes,startnode;
int targets;

//u->tail N+u->front
bool seen[2*N];
stack<int >st;


inline int child(int u,char c){
    for(int v:vec[u]){
        if(letter[v]==c){
            return v;
        }
    }
    return 0;
}

inline void visit(int x){
    if(seen[x])return ;
    seen[x]=true;
    st.push(x);
}

inline void build(){
    for(int u=0;u<=nodes;u++){
        vec[u].clear();
        finish[u]=false;
        seen[u]=seen[N+u]=false;
    }
    nodes=targets=0;
    for(int i=1;i<=n;i++){
        int u=0;
        for(char c:song[i]){
            int v=child(u,c);
            if(v==0){
                v=++nodes;
                vec[u].pb(v);
                letter[v]=c;
                dep[v]=dep[u]+1;
            }
            u=v;
        }
        if(!finish[u])targets++;
        finish[u]=true;
        if(i==1)startnode=u;

    }
    order[0]=0;
    int tail=1;
    for(int i=0;i<tail;i++){
        int u=order[i];
        for(int v:vec[u]){
            fail[v]=0;
            if(u){
                int f=fail[u];
                while(f&&(!child(f,letter[v]))){
                    f=fail[f];
                }
                
                fail[v]=child(f,letter[v]);
            }
            order[tail++]=v;
        }
    }
}

int solve(){
    build();
    visit(startnode);
    int step=0;
    for(int i=nodes;i>0;i--){
        int u=order[i];
        int score=dep[u];
        if(seen[u]){
            visit(N+u);
        }
        while(st.size()){
            int x=st.top();
            st.pop();
            if(x<N){
                if(fail[x]!=0){
                    visit(fail[x]);
                    
                }
                if(dep[x]>=score)visit(N+x);

            }
            else {
                x-=N;
                if(finish[x]){
                    step++;
                    visit(x);
                }
                for(int v:vec[x]){
                    visit(N+v);
                }
            }
        }
        if(step==targets) return score;
    }
    return 0;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>song[i];
    }
    int ans=solve();
    for(int i=1;i<=n;i++){
        reverse(song[i].begin(),song[i].end());
    }
    cout<<min(ans,solve())<<'\n';
    return 0;
}
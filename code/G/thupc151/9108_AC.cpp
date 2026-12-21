#include <iostream>
#include <algorithm>
using namespace std;
struct E{int u,v,w;};
bool S(const E&a,const E&b){return a.w>b.w;}
char*R(int n,int*h,int*t,int*x,int*q,int s){
    char*V=new char[n]();
    for(int i=0;i<s;++i)V[q[i]]=1;
    int a=0,b=s;
    while(a<b){
        int u=q[a++];
        for(int i=h[u];i!=-1;i=x[i]){
            int v=t[i];
            if(!V[v]){
                V[v]=1;
                q[b++]=v;
            }
        }
    }
    return V;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    cin>>n>>m;
    E*e=new E[m];
    int*g=new int[n];fill(g,g+n,-1);
    int*r=new int[n];fill(r,r+n,-1);
    int*t=new int[2*m];
    int*x=new int[2*m];
    int c=0;
    for(int i=0;i<m;++i){
        int u,v,w;
        cin>>u>>v>>w;
        --u;--v;
        e[i]={u,v,w};
        t[c]=v;x[c]=g[u];g[u]=c++;
        t[c]=u;x[c]=r[v];r[v]=c++;
    }
    int s,k;
    cin>>s>>k;
    int*q=new int[k];
    for(int i=0;i<k;++i){
        cin>>q[i];
        --q[i];
    }
    int*F=new int[n];
    F[0]=s-1;
    char*A=R(n,g,t,x,F,1);
    int*B=new int[k+n];
    for(int i=0;i<k;++i)B[i]=q[i];
    char*C=R(n,r,t,x,B,k);
    int*p=new int[n];
    int*z=new int[n];
    for(int i=0;i<n;++i){
        p[i]=i;
        z[i]=1;
    }
    int d=q[0];
    for(int i=0;i<k;++i)p[q[i]]=d;
    sort(e,e+m,S);
    long long a=0;
    for(int i=0;i<m;++i){
        int u=e[i].u,v=e[i].v,w=e[i].w;
        if(A[u]&&C[v]){
            while(p[u]!=u){p[u]=p[p[u]];u=p[u];}
            while(p[v]!=v){p[v]=p[p[v]];v=p[v];}
            if(u==v)a+=w;
            else{
                if(z[u]>z[v])swap(u,v);
                p[u]=v;
                z[v]+=z[u];
            }
        }
    }
    cout<<a<<'\n';
    return 0;
}
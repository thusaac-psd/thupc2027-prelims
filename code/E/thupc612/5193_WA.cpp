#include<bits/stdc++.h>
const int maxn=1e5+10;
int m;
char s[maxn];
std::vector<std::pair<int,int>> vec;
int mp[maxn*4];
bool f[maxn*4];
void build(int x,int l,int r){
    if(l==r) return;
    int mid=(l+r)>>1;
    if(!mp[x]){
        mp[x]=vec.size();
        f[x]=1;
        vec.push_back({l,mid});
    }
    int lmid=(l+mid)>>1;
    int rmid=(mid+1+r)>>1;
    mp[x*2]=vec.size();
    mp[x*2+1]=vec.size();
    f[x*2+1]=1;
    if(r-l+1>2) vec.push_back({lmid+1,rmid});
    build(x*2,l,mid);
    build(x*2+1,mid+1,r);
}
int find(int x,int l,int r){
    if(l==r) return l;
    int mid=(l+r)>>1;
    if(((s[mp[x]]-'0')^f[x])==1){
        return find(x*2+1,mid+1,r);
    }else{
        return find(x*2,l,mid);
    }
}
int main(){
    scanf("%d",&m);
    build(1,1,m);
    printf("%d\n",(int)vec.size());
    for(auto _:vec){
        printf("%d %d\n",_.first,_.second);
    }
    fflush(stdout);
    scanf("%s",s);
    printf("%d",find(1,1,m));
    fflush(stdout);
    return 0;
}
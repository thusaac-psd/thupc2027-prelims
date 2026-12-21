#include<bits/stdc++.h>
#define ll long long
using namespace std;
namespace IOfast{
    char bufin[1<<20],*fs,*ft;
    char getc(){
        return (fs==ft&&(ft=(fs=bufin)+fread(bufin,1,1<<20,stdin)),fs==ft)?EOF:*fs++;
    }
    template<class T>
    void read(T& x){
        x=0;
        char ch=getc();
        int f=1;
        while(ch<48||ch>57){
            if(ch=='-') f=-1;
            ch=getc();
        }
        while(ch>=48&&ch<=57) x=(x<<3)+(x<<1)+(ch^48),ch=getc();
        x*=f;
    }
    void read(char *s){
        do s[0]=getc();
        while(s[0]<33||s[0]>126);
        int len=0;
        while((s[len+1]=getc())>=33&&s[len+1]<=126) ++len;
        s[len+1]=0;
    }
    template<class T,class ...Args>
    void read(T &x,Args& ...args){
        read(x);
        read(args...);
    }
    char bufout[1<<21];
    int fp=-1;
    __attribute((destructor)) void flush(){
        fwrite(bufout,1,fp+1,stdout);
        fp=-1;
    }
    int Num[50];
    template<class T>
    void write(T x){
        int len=0;
        do Num[++len]=x%10;
        while(x/=10);
        do bufout[++fp]=Num[len]+'0';
        while(--len);
        if(fp&(1<<20)) flush();
    }
    void write(const char *s){
        for(int i=0;s[i];i++) bufout[++fp]=s[i];
        if(fp&(1<<20)) flush();
    }
    void write(char *s){
        for(int i=0;s[i];i++) bufout[++fp]=s[i];
        if(fp&(1<<20)) flush();
    }
    void write(char ch){
        bufout[++fp]=ch;
        if(fp&(1<<20)) flush();
    }
    template<class T,class ...Args>
    void write(T x,Args ...args){
        write(x);
        write(args...);
    }
}
using IOfast::read;
using IOfast::write;
struct vec{
    int x,y;
    void Input(){        
        read(x,y);
    }
    friend vec operator +(const vec& x,const vec& y){
        return {x.x+y.x,x.y+y.y};
    }
    friend vec operator -(const vec& x,const vec& y){
        return {x.x-y.x,x.y-y.y};
    }
    friend bool operator ==(const vec& x,const vec& y){
        return x.x==y.x&&x.y==y.y;
    }
    friend bool operator <(const vec& x,const vec& y){
        return x.x==y.x?x.y<y.y:x.x<y.x;
    }
    friend ll operator *(const vec& x,const vec& y){
        return 1ll*x.x*y.y-1ll*x.y*y.x;
    }
};
vec p[3],q[3];
bool check(){
    if(p[1]-p[0]==q[1]-q[0]&&p[2]-p[0]==q[2]-q[0]){
        ll a=(p[1]-p[0])*(p[2]-p[0]),b=(p[1]-p[0])*(q[0]-p[0]);
        assert(a!=0);
        if(b%a==0){
            ll y=b/a;
            a=(p[1]-p[0]).x,b=(q[0]-p[0]).x-(p[2]-p[0]).x*y;
            if(a!=0&&b%a==0){
                ll x=b/a;
                return (x%3+3)%3==(y%3+3)%3;
            }
            if(a==0&&b==0){
                ll x=0;
                return (x%3+3)%3==(y%3+3)%3;
            }
        }
    }
    return 0;
}
void solve(){
    for(int i=0;i<3;i++)
        p[i].Input();
    for(int i=0;i<3;i++)
        q[i].Input();
    if(check()){
        printf("Yes\n");
        return;
    }
    q[0]=q[1]+q[2]-q[0];
    if(check()){
        printf("Yes\n");
        return;
    }
    q[1]=q[0]+q[2]-q[1];
    if(check()){
        printf("Yes\n");
        return;
    }
    q[2]=q[0]+q[1]-q[2];
    if(check()){
        printf("Yes\n");
        return;
    }
    q[0]=q[1]+q[2]-q[0];
    if(check()){
        printf("Yes\n");
        return;
    }
    q[1]=q[0]+q[2]-q[1];
    if(check()){
        printf("Yes\n");
        return;
    }
    q[2]=q[0]+q[1]-q[2];
    if(check()){
        printf("Yes\n");
        return;
    }
    printf("No\n");
}
int main(){
    int t;
    cin>>t;
    for(;t;--t) solve();
}
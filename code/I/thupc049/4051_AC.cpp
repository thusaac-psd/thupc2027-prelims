#include<bits/stdc++.h>

#define int long long

int T;

std::pair<int,int> p[3];
std::pair<int,int> q[3];

void read(std::pair<int,int>& now){
    std::cin>>now.first>>now.second;
    return;
}
void sub(std::pair<int,int>& x,std::pair<int,int> y){
    x.first-=y.first;
    x.second-=y.second;
}

int a,b,c,d;
bool dec(std::pair<int,int>& x){
    int e=x.first,f=x.second;
    if((d*e-c*f)%(a*d-b*c)) return 0;
    x.first=(d*e-c*f)/(a*d-b*c);
    if((b*e-a*f)%(b*c-a*d)) return 0;
    x.second=(b*e-a*f)/(b*c-a*d);
    return 1;
}

int sig(std::pair<int,int> x){
    return ((x.first-x.second)%3+3)%3;
}

int f(std::pair<int,int> x,std::pair<int,int> y){
    return abs(x.first-y.first)+abs(x.second-y.second);
}
int sq(int x){
    return x*x;
}

int l(std::pair<int,int> x,std::pair<int,int> y){
    return sq(x.first-y.first)+sq(x.second-y.second);
}

signed main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(0),std::cout.tie(0);
    std::cin>>T;
    while(T--){
        read(p[0]),read(p[1]),read(p[2]);
        read(q[0]),read(q[1]),read(q[2]);
        sub(q[0],p[0]);
        sub(q[1],p[0]);
        sub(q[2],p[0]);
        sub(p[1],p[0]);
        sub(p[2],p[0]);
        p[0].first=p[0].second=0;
        a=p[1].first,b=p[1].second;
        c=p[2].first,d=p[2].second;
        if((!dec(q[0]))||(!dec(q[1]))||(!dec(q[2]))){
            std::cout<<"NO"<<'\n';
            continue;
        }
        if(sig(q[0])!=0||sig(q[1])!=1||sig(q[2])!=2){
            std::cout<<"NO"<<'\n';
            continue;
        }
        bool ok=false;
        if(f(q[0],q[1])+f(q[1],q[2])+f(q[2],q[0])!=4){
            std::cout<<"NO"<<'\n';
            continue;
        }
        if(l(q[0],q[1])+l(q[1],q[2])+l(q[2],q[0])!=4){
            std::cout<<"NO"<<'\n';
            continue;
        }
        std::cout<<"YES"<<'\n';
    }
    return 0;
}

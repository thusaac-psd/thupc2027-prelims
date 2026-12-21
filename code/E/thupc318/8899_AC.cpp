#include <bits/stdc++.h>

typedef long long ll;

using namespace std;

ll read() {
    ll ret=0,f=1;
    char c;
    c=getchar();
    while(c<'0'||c>'9') {
        if(c=='-') f=-1;
        c=getchar();
    }

    while(c>='0'&&c<='9') {
        ret=ret*10+(c-'0');
        c=getchar();
    }
    return ret*f;
}

struct seg{
    ll l,r;
};

const ll maxn=1e5+5;
ll arr[maxn];
vector<seg> vec;
ll n;

int main() {
    n=read();
    ll pos=1;
    if(n==2) {
        puts("1\n1 1");
        //sub
        int tmp;
        cin>>tmp;
        if(tmp) {
            puts("1");
        }else{
            puts("2");
        }
        return 0;
    }
    vec.push_back({1,2});
    pos=2;
    for(;pos+2<n;pos+=2) {
        vec.push_back({pos,pos+2});
    }
    if(pos+2==n) {
        vec.push_back({pos,pos+1});
    }else{
        vec.push_back({pos,pos});
    }
    std::cout<<vec.size()<<"\n";
    for(int i = 0;i < vec.size();i++) {
        std::cout<<vec[i].l<<" "<<vec[i].r<<"\n";
    }
    cout.flush();
    string s;
    cin>>s;
    ll tot=0;
    for(ll i=0;i<s.size();++i) {
        arr[i]=s[i]-'0';
        tot+=arr[i];
    }
    if(tot==1) {
        for(ll i=0;i<vec.size();++i) {
            if(!arr[i]) {
                continue;
            }
            if(vec[i].r-vec[i].l+1==3) {
                //中间的位置
                printf("%lld\n",vec[i].l+1);
                return 0;
            }
            if(vec[i].r-vec[i].l+1==2) {
                //中间的位置
                if(!i) {
                    puts("1");
                    return 0;
                }else{
                    printf("%lld\n",vec[i].r);
                    return 0;
                }
                return 0;
            }
            if(vec[i].r-vec[i].l+1==1) {
                printf("%lld\n",vec[i].r);
                return 0;
            }
        }
    }
    else if(tot == 2) {
        for(ll i = 0;i < vec.size();i++) {
            if(arr[i]) {
                std::cout<<vec[i].r<<"\n";
                return 0;
            }
        }
    }
    else{
        printf("%lld\n",n);
        return 0;
    }

    return 0; 
}
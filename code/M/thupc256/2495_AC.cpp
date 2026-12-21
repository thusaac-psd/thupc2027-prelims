#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline ll read(){
    ll n=0, f=1;
    char c=getchar();
    if(c=='-') f=-1;
    while(c<'0'||c>'9') {c=getchar(); if(c=='-') f=-1;}
    while(c<='9'&&c>='0') n=(n<<1)+(n<<3)+c-'0',c=getchar();
    return n*f;
}
int main(){
	puts("Mirror");

	return 0;
}
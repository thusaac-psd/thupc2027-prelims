#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=1e6+10;
char s[N]; ll t;
ll f(){
	scanf("%s",s);
	ll n=strlen(s),x=0;
	for(ll i=0;i<n;i++)
	x^=1<<s[i]-'a';
	return x;
}
int main(){
	scanf("%lld",&t);
	while(t--)
	printf("%lld",
	(ll)f()==f());
	return 0;
}
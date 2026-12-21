#include<iostream>
#include<string>
#define N 2000010
using namespace std;
long long cnt[N];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0); 
	long long t;
	cin>>t;
	while(t--){
		string s,t;
		for(int i=0;i<114;++i){
			cnt[i]=0;
		}
		cin>>s>>t;
		for(int i=0;s[i];++i){
			++cnt[s[i]-'a'];
		}
		for(int i=0;t[i];++i){
			--cnt[t[i]-'a'];
		}
		bool can=1;
		for(int i=0;i<26;++i){
			if(cnt[i]<0){
				cnt[i]=-cnt[i];
			} 
			if(cnt[i]%2!=0){
				can=0;
				break;
			}
		}
		cout<<can;
	}
	return 0;
} 
/*
10
a aaa
ab ba
abc ac
aa bb
a b
abc bca
abac cbbb
aabb ccdd
ac df
aaaa a
*/
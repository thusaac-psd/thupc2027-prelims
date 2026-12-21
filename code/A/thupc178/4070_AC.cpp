#include<bits/stdc++.h>
using namespace std;string s,t;
int main(){
	for(scanf("%*d");cin>>s>>t;){
		bool f=1;s+=t;for(int i='a';i<='z';i++)
			f&=~count(s.begin(),s.end(),i)&1;putchar(f^48);
	}
	return 0;
}
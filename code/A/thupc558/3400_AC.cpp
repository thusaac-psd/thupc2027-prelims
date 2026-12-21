#include<bits/stdc++.h>
using namespace std;
int tmeA[26],tmeB[26];
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin>>T;
	while(T--) {
		memset(tmeA,0,sizeof(tmeA));
		memset(tmeB,0,sizeof(tmeB));
		string A,B;
		cin>>A>>B;
		if(A.size()%2!=B.size()%2) {
			cout<<0;
			continue;
		}
		for(int i=0;i<A.size();i++)tmeA[A[i]-'a']++;
		for(int i=0;i<B.size();i++)tmeB[B[i]-'a']++;
		bool flag=true;
		for(int i=0;i<26;i++)if(tmeA[i]%2!=tmeB[i]%2)flag=false;
		cout<<flag;
	}
}
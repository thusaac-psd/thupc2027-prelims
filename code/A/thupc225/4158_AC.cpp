#include<bits/stdc++.h>
using namespace std;

int T;
string a,b;
int t[300];
int t2[300];

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		cin>>a>>b;
		for(int i=0;i<=25;i++)
			t[i]=t2[i]=0;
		if((int)(a.size()-b.size())%2){
			cout<<0;
			goto nxt;
		}
		for(auto x:a)t[x-'a']++;
		for(auto x:b)t2[x-'a']++;
		for(int i=0;i<=25;i++){
			if(t[i]%2!=t2[i]%2){
				cout<<0;
				goto nxt;
			}
		}
		cout<<1;
		nxt:;
	}
	return 0;
}
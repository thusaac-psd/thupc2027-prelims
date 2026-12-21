#include<bits/stdc++.h>
using namespace std;
int t,o;
string u,v;
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		cin>>u>>v,o=0;
		for(char &c:u) o^=1<<(c-'a');
		for(char &c:v) o^=1<<(c-'a');
		cout<<(o?0:1);
	}
	return 0;
}
#include <bits/stdc++.h>
using namespace std;
const int N=1000006;
char a[N],b[N],ans[100005];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t;
	cin>>t;
	for(int i=0;i<t;i++){
		cin>>a>>b;
		int x=0,y=0;
		for(int j=0;a[j];j++)x^=1<<(a[j]-'a');
		for(int j=0;b[j];j++)y^=1<<(b[j]-'a');
		if(x==y)ans[i]='1';
		else ans[i]='0';
	}
	ans[t]='\0';
	cout<<ans<<"\n";
	return 0;
}
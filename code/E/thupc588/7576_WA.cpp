#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,m,x[N],tot,b[20],sum;
pair<int,int> a[N];
string s;
bool book[N];
void ad(int st,int len,int c){//cout<<"*"<<st<<" "<<len<<endl;
	sum+=(1<<len);
	if(c) a[++tot]={st+(1<<(len-1)),st+(1<<(len-1))+(1<<len)-1},book[sum]=1;
	else if(len) a[++tot]={st,st+(1<<(len-1))-1};
	for(int j=len-1;j>=1;j--){
		for(int i=(1<<(j-1));i<=(1<<len);i+=(1<<(j+1)))
		a[++tot]={st+i,st+i+(1<<j)-1};
	}
}
int main(){
	cin>>n;
	int _=n;while(_)b[++b[0]]=(_&1),_>>=1;
	for(int i=b[0];i>=1;i--){
		if(b[i]){
			if(!book[sum] && sum+(1<<(i-1))<n) a[++tot]={sum+1,sum+(1<<(i-1))};
			ad(sum+1,i-1,(i>1? b[i-1]:0));
		}
	}
	cout<<tot<<"\n";
	for(int i=1;i<=tot;i++) cout<<a[i].first<<" "<<a[i].second<<"\n";
	cout.flush();
	cin>>s;
	for(int i=1;i<=tot;i++){
		if(s[i-1]=='1') ++x[a[i].first],--x[a[i].second+1];
		else ++x[1],--x[a[i].first],++x[a[i].second+1];
	}
	for(int i=1;i<=n;i++){
		x[i]+=x[i-1];
		if(x[i]==tot){cout<<i<<endl;return 0;}
	}
	return 0;
}
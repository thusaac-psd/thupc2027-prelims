#include<bits/stdc++.h>
using namespace std;
string a,b;
int x[1000005],y[1000005];
int xx[35],yy[35];
int l,r;
stack<char> s;
void sl(){
	cin>>a>>b;
	for(int i=0;i<a.size();i++){
		if(!s.empty() && i!=a.size()-1 && s.top()==a[i+1]){
			int x=i+1;
			while(!s.empty() && x<a.size() && s.top()==a[x]){
//				cout<<i<<" "<<x<<'\n';
				s.pop();
				x++;
			}
			x--;
			s.push(a[i]);
			i=x;
		}
		else{
			s.push(a[i]);
		}
	}
	l=0;
	while(!s.empty()){
//		cout<<s.top()<<'\n';
		x[++l]=s.top()-'a'+1;
		s.pop();
	}
	for(int i=0;i<b.size();i++){
		if(!s.empty() && i!=b.size()-1 && s.top()==b[i+1]){
			int x=i+1;
			while(!s.empty() && x<b.size() && s.top()==b[x]){
				s.pop();
				x++;
			}
			x--;
			s.push(b[i]);
			i=x;
		}
		else{
			s.push(b[i]);
		}
	}
	r=0;
	while(!s.empty()){
		y[++r]=s.top()-'a'+1;
		s.pop();
	}
	sort(x+1,x+1+l);
	sort(y+1,y+1+r);
//	for(int i=1;i<=l;i++){
//		cout<<x[i];
//	} 
//	cout<<'\n';
//	for(int i=1;i<=r;i++){
//		cout<<y[i];
//	}
//	cout<<'\n';
	if(l!=r){
		cout<<0;
		return ; 
	}
	for(int i=1;i<=26;i++){
		xx[i]=yy[i]=0;
	} 
	for(int i=1;i<=l;i++){
		xx[x[i]]++;
		yy[y[i]]++;
	}
	int ll=0,rr=0;
	for(int i=1;i<=26;i++){
		if(xx[i]!=yy[i]){
			if(xx[i]==1 || yy[i]==1){
				cout<<0;
				return ;
			}
			if(xx[i]==2){
				ll++;
			}
			if(yy[i]==2){
				rr++;
			}
		}
	}
	if(ll!=rr){
		cout<<0;
		return ;
	}
	cout<<1;
	return ;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0); 
	int t;
	cin>>t;
	while(t--){
		sl();
	}
	return 0;
}
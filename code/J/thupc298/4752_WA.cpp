#include<bits/stdc++.h> 
using namespace std;
char c;
long long t,n,a[300005];
queue<long long> q;
void ll(){
	for(int i=1;i<=n-2;i++){
		if(a[i]==1){
			q.push(i+1);
			q.push(i+2);
		}
	}
}
void rr(){
	for(int i=n;i>=3;i--){
		if(a[i]==1){
			q.push(i-1);
			q.push(i-2);
		}
	}
}
int main(){
	cin>>t;
	while(t--&&cin>>n){
		for(int i=1;i<=n;i++){
			cin>>c;
			a[i]=c-'0';
		}
		if((a[1]==1||a[2]==1)&&(a[n]==1||a[n-1]==1)){
			if(a[1]==1&&a[2]==1){
				a[1]=a[2]=0;
				rr();
				q.push(1);
			}
			else if(a[n]==1&&a[n-1]==1){
				a[n]=a[n-1]=0;
				ll();
				q.push(n-1);
			}
			else if(a[1]==1&&n>=4&&a[2]==0&&a[3]==0&&a[4]==0){
				a[1]=0;
				rr();
				q.push(3);
				q.push(1);
				q.push(3);
			}
			else if(a[n]==1&&n>=4&&a[n-2]==0&&a[n-3]==0&&a[n-1]==0){
				a[n]=0;
				ll();
				q.push(n-2);
				q.push(n);
				q.push(n-2);
			}
			else if(a[2]==1&&n>=5&&a[5]==0&&a[3]==0&&a[4]==0){
				a[2]=0;
				rr();
				q.push(4);
				q.push(3);
				q.push(3);
				q.push(4);
			}
			else if(a[n-1]==1&&n>=5&&a[n-2]==0&&a[n-3]==0&&a[n-4]==0){
				a[n-1]=0;
				ll();
				q.push(n-3);
				q.push(n-2);
				q.push(n-2);
				q.push(n-3);
			}
			else{
				cout<<-1;
				continue;
			}
		}
		else if(a[1]==1||a[2]==1)ll();
		else rr();
		if(q.size()>n-1){
			cout<<-1<<endl;
			while(q.size())q.pop();
		}
		else{
			cout<<q.size()<<endl;
			while(q.size()){
				cout<<q.front()<<" ";
				q.pop();
			}
			cout<<endl;
		}
	}
	return 0;
}
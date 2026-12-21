#include<bits/stdc++.h>
#define I_don_t_want_to_AFO int main()
#define I_want_to_study_OI_forever return 0;
using namespace std;
struct node{
	int x,y,len;
	int id;
	bool operator<(const node& b)const{
		if(x==b.x)return y<b.y;
		else return x<b.x;
	}
	bool operator==(const node& b)const{
		return len==b.len;
	}
	void build(node a,node b){
		x=a.x-b.x;
		y=a.y-b.y;
		len=x*x+y*y;
	}
}a[3],b[3],la[3],lb[3],na[3],nb[3],nla[3],nlb[3];
bool cmp(node a,node b){
	return a.len<b.len;
}
bool ll(node a,node b){
	return a.x==b.x;
}
int get(int x){
	if(x==0)return 3;
	else return x; 
}
void solve(){
	for(int i=1;i<=3;i++){
		cin>>a[i].x>>a[i].y;
		a[i].id=i; 
	}
	la[1].build(a[1],a[1]);
	la[1].id=1;
	la[2].build(a[2],a[1]);
	la[2].id=2;
	la[3].build(a[3],a[1]);
	la[3].id=3;
	sort(la+1,la+4,cmp);
	
	for(int i=1;i<=3;i++){
		cin>>b[i].x>>b[i].y;
		b[i].id=1;
	}
	lb[1].build(b[1],b[1]);
	lb[1].id=1;
	lb[2].build(b[2],b[1]);
	lb[2].id=2;
	lb[3].build(b[3],b[1]);
	lb[3].id=3;
	sort(lb+1,lb+4,cmp);
	
	
	for(int i=1;i<=3;i++){
		if(la[i]==lb[i]){
			
		}else{
			cout<<"1No";
			return;
		}
	}
	
	
	bool op=0;
	int hi=max({a[1].y,a[2].y,a[3].y})-min({a[1].y,a[2].y,a[3].y}),wi=max({a[1].x,a[2].x,a[3].x})-min({a[1].x,a[2].x,a[3].x});
	sort(a+1,a+4);
	sort(b+1,b+4);
	for(int i=1;i<=3;i++){
		if(((a[i].x-b[i].x)%wi!=0)||((a[i].y-b[i].y)%hi!=0)){
			op=1;
		}
	}
	if(op==0){
		int sum=abs(abs(a[1].x-b[1].x)/wi-abs(a[1].y-b[1].y)/hi),k;
		
		cout<<sum<<" "<<a[1].id<<" "<<b[1].id;
		k=(a[1].id+sum)%3;
		if(k==0)k=3;
		if(k==b[1].id[2].id){
			cout<<"Yes";
			return;
		}
	}
	
	
	int xx=a[2].x+a[3].x-a[1].x,yy=a[2].y+a[3].y-a[1].y,id=a[1].id;
	na[1]={a[2].x+a[3].x-a[1].x,a[2].y+a[3].y-a[1].y,(a[2].x+a[3].x-a[1].x)*(a[2].x+a[3].x-a[1].x)+(a[2].y+a[3].y-a[1].y)*(a[2].y+a[3].y-a[1].y),a[1].id};
	na[2]={a[2].x,a[2].y,0,a[2].id};
	na[3]={a[3].x,a[3].y,0,a[3].id};
	nla[1].build(na[1],na[1]);
	nla[1].id=1;
	nla[2].build(na[2],na[1]);
	nla[2].id=2;
	nla[3].build(na[3],na[1]);
	nla[3].id=3;
	sort(nla+1,nla+4,cmp);
	
	for(int i=1;i<=3;i++){
		nb[i].x=b[i].x;
		nb[i].y=b[i].y;
		nb[i].id=1;
	}
	nlb[1].build(nb[1],nb[1]);
	nlb[1].id=1;
	nlb[2].build(nb[2],nb[1]);
	nlb[2].id=2;
	nlb[3].build(nb[3],nb[1]);
	nlb[3].id=3;
	sort(nlb+1,nlb+4,cmp);
	
	
	
	bool op1=0;
	hi=max({na[1].y,na[2].y,na[3].y})-min({na[1].y,na[2].y,na[3].y}),wi=max({na[1].x,na[2].x,na[3].x})-min({na[1].x,na[2].x,na[3].x});
//	cout<<wi<<" "<<hi<<"\n";
	sort(na+1,na+4);
	sort(nb+1,nb+4);
	for(int i=1;i<=3;i++){
		if(((na[i].x-nb[i].x)%wi!=0)||((na[i].y-nb[i].y)%hi!=0)){
			op1=1;
		}
	}
	if(op==0){
		int sum=abs(xx-nb[3].x)/wi+abs(xx-nb[3].y)/hi,k;
//		cout<<sum<<" "<<id<<" "<<nb[3].id<<"\n";
		k=(id+sum)%3;
		if(k==0)k=3;
		if(k==nb[3].id){
			cout<<"Yes";
			return;
		}
	}
	
	cout<<"No\n";
	
	
	
}
/*
1
0 0 2 0 0 2
2 2 2 0 0 2
7
 0 0 1 0 0 1
 0 0 1 0 0 1
 0 0 1 0 0 1
 1 1 1 0 0 1
 0 0 1 0 0 1
 1 0 2 0 1 1
 0 0 2 0 0 2
 2 2 2 0 0 2
 0 0 2 0 0 2
 1 1 3 1 1 3
 0 0 2 0 0 2
 2 2 4 2 2 4
 0 0 2 0 0 2
 0 0 0 2 2 0

*/
I_don_t_want_to_AFO{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int _=1;
	cin>>_;
	while(_--){
		solve();
		cout<<"\n";
	}
	I_want_to_study_OI_forever
}


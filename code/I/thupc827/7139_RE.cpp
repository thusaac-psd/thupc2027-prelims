#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int inf=1e9;
int x[10],y[10];
int len1[50],len2[50];
int tx[10][10];
int ty[10][10];
bool vis[10][10];
int id[5];
int get(int a,int b){
	return 1ll*(x[a]-x[b])*(x[a]-x[b])+1ll*(y[a]-y[b])*(y[a]-y[b]);
}
bool check(int x,int y,int xx,int yy,int xxx,int yyy){
	//cout<<"Ck "<<x<<" "<<y<<" "<<xx<<" "<<yy<<" "<<xxx<<" "<<yyy<<"\n"; 
	int lamda;
	if((xxx-x)%(xx-x)==0){
		lamda=(xxx-x)/(xx-x);
	}
	else return 0;
	if((yyy-y)%(yy-y)==0){
		return (yyy-y)==lamda*(yy-y);
	}
	else return 0;
}
int dc(int a,int b,int c){
	return a+b-c;
}
void sol(){
	for(int i=1;i<=3;i++) for(int j=4;j<=6;j++) vis[i][j]=0; 
	for(int i=1;i<=6;i++){
		cin>>x[i]>>y[i];
	}
	int tot=0;
	for(int i=1;i<=3;i++){
		for(int j=i+1;j<=3;j++){
			len1[++tot]=get(i,j);
			len2[tot]=get(i+3,j+3);
		}
	}
	sort(len1+1,len1+1+tot),sort(len2+1,len2+1+tot);
	for(int i=1;i<=tot;i++){
		if(len1[i]!=len2[i]) {
			cout<<"No\n";
			return ;
		}
	}
	int lx,ly,nx,ny;
	for(int i=1;i<=3;i++){
		if(i==1) lx=x[2],ly=y[2],nx=x[3],ny=y[3];
		if(i==2) lx=x[1],ly=y[1],nx=x[3],ny=y[3];
		if(i==3) lx=x[1],ly=y[1],nx=x[2],ny=y[2];
		for(int j=1;j<=6;j++){
			tx[i][j]=dc(lx,nx,x[i]);
			ty[i][j]=dc(ly,ny,y[i]);
			lx=dc(nx,x[i],lx);
			ly=dc(ny,y[i],ly);
			swap(lx,nx),swap(ly,ny);
		}
		for(int j=4;j<=6;j++){
			for(int k=1;k<=6;k++){
				vis[i][j]|=check(x[i],y[i],tx[i][k],ty[i][k],x[j],y[j]);
				//cout<<"i j "<<i<<" "<<j<<" "<<vis[i][j]<<"\n";
			}
		}
	} 
	if(vis[1][4]&&vis[2][5]&&vis[3][6]){
		cout<<"Yes\n";
		return ;
	}  
	
	cout<<"No\n";
	return ;
} 
signed main(){
	int T;
	cin>>T;
	while(T--){
		sol();
	}
}
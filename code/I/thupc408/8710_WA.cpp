#include<bits/stdc++.h>
using namespace std;
double mp[111][111];
double ans[111];
bool calc()
{
	int n = 2;
    for(int i=1;i<=n;i++){
        int r=i;
        for(int j=i+1;j<=n;j++)
            if(fabs(mp[r][i])<fabs(mp[j][i]))
                r=j;//find_the_biggest_number_of_the_first_column（at present) 
        
        if(i!=r)swap(mp[i],mp[r]);//对换一行或一列,属于找最大当前系数的其中一步。（这样就可以只处理当前行的系数啦！） 
        double div=mp[i][i];
        for(int j=i;j<=n+1;j++)
            mp[i][j]/=div;
        for(int j=i+1;j<=n;j++){
            div=mp[j][i];
            for(int k=i;k<=n+1;k++)
                mp[j][k]-=mp[i][k]*div;
        }
    }
    ans[n]=mp[n][n+1];
    for(int i=n-1;i>=1;i--){
        ans[i]=mp[i][n+1];
        for(int j=i+1;j<=n;j++)
            ans[i]-=(mp[i][j]*ans[j]);
    }//回带操作
	double k1 = ans[1], k2 = ans[2];
	if (floor(k1) != k1 || floor(k2) != k2 || ((int)floor(k1) + 3000000000)%3!=((int)floor(k2) + 3000000000)%3) return 0;
	return 1;
}//https://www.luogu.com.cn/article/uys2oiuh

void solve(){
	int x1,y1,x2,y2,x3,y3;
	int u1,v1,u2,v2,u3,v3;
	cin>>x1>>y1>>x2>>y2>>x3>>y3;
	cin>>u1>>v1>>u2>>v2>>u3>>v3;
	int dx1=x1-x2,dy1=y1-y2;
	int dx2=x1-x3,dy2=y1-y3;
	int du1=u1-u2,dv1=v1-v2;
	int du2=u1-u3,dv2=v1-v3;
//	cout<<dx1<<' '<<dy1<<'\n';
//	cout<<dx2<<' '<<dy2<<'\n';
//	cout<<du1<<' '<<dv1<<'\n';
//	cout<<du2<<' '<<dv2<<'\n';
	bool flag=0;
	if(dx1==du1 && dy1==dv1 && dx2==du2 && dy2==dv2)flag=1;
	if(dx1==-du2 && dy1==-dv2 && dx2==-du1 && dy2==-dv1)flag=1;
	if(dx1==du1 && dy1==dv1 && dx2==du1-du2 && dy2==dv1-dv2)flag=1;
	if(dx1==-du2 && dy1==-dv2 && dx2==du1-du2 && dy2==dv1-dv2)flag=1;
	if(dx1==du2-du1 && dy1==dv2-dv1 && dx2==-du1 && dy2==-dv1)flag=1;
	if(dx1==du2-du1 && dy1==dv2-dv1 && dx2==du2 && dy2==dv2)flag=1;
	/*
	1
	1 1 2 0 0 0
	1 1 2 2 3 1
	*/
	//right?
	//cout<<flag<<'\n';
	if(flag){
		int nx,ny;
		nx=x1-u1,ny=y1-v1;
		//dx1,dy1,dx2,dy2?
		mp[1][1]=dx1,mp[1][2]=dx2,mp[1][3]=nx;
		mp[2][1]=dy1,mp[2][2]=dy2,mp[2][3]=ny;
		flag&=calc();
		nx=x2-u2,ny=y2-v2;
		mp[1][1]=dx1,mp[1][2]=dx2,mp[1][3]=nx;
		mp[2][1]=dy1,mp[2][2]=dy2,mp[2][3]=ny;
		flag&=calc();
		nx=x3-u3,ny=y3-v3;
		mp[1][1]=dx1,mp[1][2]=dx2,mp[1][3]=nx;
		mp[2][1]=dy1,mp[2][2]=dy2,mp[2][3]=ny;
		flag&=calc();
	}
	if(!flag)cout<<"No\n";
	else cout<<"Yes\n";
	//the shape won't change?!
	//how to confirm?
	//above can 
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int _;
	cin>>_;
	while(_--)solve(); 
    return 0;
}
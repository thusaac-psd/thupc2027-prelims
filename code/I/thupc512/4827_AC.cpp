#include<iostream>
int main()
{
	std::cin.tie(0)->sync_with_stdio(0);
	int t;
	std::cin>>t;
	while(t--)
	{
		struct poi{int x,y;}p[6];
		for(int i=0;i<6;i++)
			std::cin>>p[i].x>>p[i].y;
		const long long a=0ll+p[0].x+p[1].x-2*p[2].x,b=0ll+p[0].y+p[1].y-2*p[2].y,c=0ll+p[0].x+p[2].x-2*p[1].x,d=0ll+p[0].y+p[2].y-2*p[1].y,e=a*d-b*c;
		int per[3]{3,4,5};
		bool f=1;
		for(int i=0;i<3&&f;i++)
			if(((p[i+3].x-p[i].x)*b-(p[i+3].y-p[i].y)*a)%e||((p[i+3].x-p[i].x)*d-(p[i+3].y-p[i].y)*c)%e)
				f=0;
			else
				f=p[i+3].x-p[(i+1)%3+3].x==p[i].x-p[(i+1)%3].x&&p[i+3].y-p[(i+1)%3+3].y==p[i].y-p[(i+1)%3].y||p[i+3].x-p[(i+1)%3+3].x==p[(i+1)%3].x-p[(i+2)%3].x&&p[i+3].y-p[(i+1)%3+3].y==p[(i+1)%3].y-p[(i+2)%3].y||p[i+3].x-p[(i+1)%3+3].x==p[(i+2)%3].x-p[i].x&&p[i+3].y-p[(i+1)%3+3].y==p[(i+2)%3].y-p[i].y;
		std::cout<<(f?"Yes\n":"No\n");
	}
	return 0;
}
#include <cstdio>
int T;
int x1,x2,x3,y1,y2,y3;
int u1,u2,u3,v1,v2,v3;
long long tx[5],ty[5];
long long tu[5],tv[5];
int main() {
    scanf("%d",&T);
    while(T-->0) {
        scanf("%d%d%d%d%d%d",&x1,&y1,&x2,&y2,&x3,&y3);
        scanf("%d%d%d%d%d%d",&u1,&v1,&u2,&v2,&u3,&v3);
        // long long tx1=x3-x1, ty1=y3-y1;
        tx[1]=x3-x1; ty[1]=y3-y1;
        // long long tx2=x1-x2, ty2=y1-y2;
        tx[2]=x1-x2; ty[2]=y1-y2;
        // long long tx3=x2-x3, ty3=y2-y3;
        tx[3]=x2-x3; ty[3]=y2-y3;
        // long long tu1=u3-u1, tv1=v3-v1;
        tu[1]=u3-u1; tv[1]=v3-v1;
        // long long tu2=u1-u2, tv2=v1-v2;
        tu[2]=u1-u2; tv[2]=v1-v2;
        // long long tu3=u2-u3, tv3=v2-v3;
        tu[3]=u2-u3; tv[3]=v2-v3;

        for(int i=1;i<=3;i++) {
            for(int j=i;j<=3;j++) {
                int flag=0;
                if(tx[i]==tx[j]) {
                    flag=ty[i]>ty[j];
                } else {
                    flag=tx[i]>tx[j];
                }
                if(flag) {
                    long long t1=tx[i],t2=ty[i];
                    tx[i]=tx[j]; ty[i]=ty[j];
                    tx[j]=t1; ty[j]=t2;
                }
            }
        }
        for(int i=1;i<=3;i++) {
            for(int j=i;j<=3;j++) {
                int flag=0;
                if(tu[i]==tu[j]) {
                    flag=tv[i]>tv[j];
                } else {
                    flag=tu[i]>tu[j];
                }
                if(flag) {
                    long long t1=tu[i],t2=tv[i];
                    tu[i]=tu[j]; tv[i]=tv[j];
                    tu[j]=t1; tv[j]=t2;
                }
            }
        }

        if(tx[1]==tu[1]&&tx[2]==tu[2]&&tx[3]==tu[3]
        && ty[1]==tv[1]&&ty[2]==tv[2]&&ty[3]==tv[3]) {
            // tx[1]-tx[2]; ty[1]-ty[2];
            // tx[2]-tx[3]; ty[2]-ty[3];
            // u1-x1; v1-y1;
            long long ax=tx[1]-tx[2], ay=ty[1]-ty[2];
            long long bx=tx[2]-tx[3], by=ty[2]-ty[3];
            long long cx=u1-x1, cy=v1-y1;

            long long m = ax*by - ay*bx;
            if(m<0) {
                m=-m;
            }

            long long t1=ax*cy - ay*cx;
            long long t2=cx*by - cy*bx;

            if(t1%m==0&&t2%m==0) {
                printf("YES\n");
            } else {
                printf("NO\n");
            }
        } else {
            printf("NO\n");
        }
    }
    return 0;
}
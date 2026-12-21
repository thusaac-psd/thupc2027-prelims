# Your code here
def check(x,y,p,q):
    if a[x]-a[y]==a[p]-a[q] and b[x]-b[y]==b[p]-b[q]:
        return 1
    return 0

def g(x,y,z):
    a[x]=a[y]-a[z]
    b[x]=b[y]-b[z]

def solve(ax,ay,az):
    if check(1,2,ax,ay)==0 or check(1,3,ax,az)==0:
        return 0
    g(7,1,2)
    g(8,1,3)
    g(0,1,ax)
    d=a[7]*b[8]-a[8]*b[7]
    p=b[8]*a[0]-a[8]*b[0]
    q=a[7]*b[0]-a[0]*b[7]
    x=p//d
    y=q//d
    if (x*d==p and y*d==q):
        s=0
        if(x>0):
            s+=x
        else: 
            s-=x*2
        if(y>0):
            s+=y*2
        else: 
            s-=y
        s%=3
        s+=3
        s%=3
        if((1+s)%3+3==ax):
            return 1
        else: 
            return 0
    else: 
        return 0

T=int(input())
for _ in range(T):
    a=[0]*100
    b=[0]*100
    info1=list(map(int,input().split()))
    info2=list(map(int,input().split()))
    for i in range(1,4):
        a[i]=info1[i*2-2]
        b[i]=info1[i*2-1]
    for i in range(1,4):
        a[i+3]=info2[i*2-2]
        b[i+3]=info2[i*2-1]

    if solve(4,5,6) or solve(5,6,4) or solve(6,4,5):
        print("YES")
        continue
    a[1]=a[2]+a[3]-a[1]
    b[1]=b[2]+b[3]-b[1]
    if solve(4,5,6) or solve(5,6,4) or solve(6,4,5):
        print("YES")
        continue
    print("NO")
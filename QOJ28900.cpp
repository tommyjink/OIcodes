#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=5e5+10,INF=1e18;
int n,k,r;
double f[N][3][3][3];
double ans=-INF;
struct node
{
    int x,y;
}p[N];
double dis(int i,int j)
{
    return sqrt((p[i].x-p[j].x)*(p[i].x-p[j].x)+(p[i].y-p[j].y)*(p[i].y-p[j].y));
}
double w(int i,int j,int k)
{
    return dis(i,j)+dis(j,k)+dis(i,k);
}
bool cmp(node i,node j)
{
    return (i.y-p[1].y)*(j.x-p[1].x)>(j.y-p[1].y)*(i.x-p[1].x);
}
void chk(double &x,double y){x=max(x,y);}
void solve(int x,int y,int z)
{
    for(int i=1;i<=k;i++)
        for(int a=r;a>=0;a--)
            for(int b=r;b>=0;b--)
                for(int c=r;c>=0;c--)
                    f[i][a][b][c]=-INF;
    for(int i=1;i<=k;i++)
    {
        for(int a=0;a<=x;a++)
            for(int b=0;b<=y;b++)
                for(int c=0;c<=z;c++)
                    chk(f[i][a][b][c],f[i-1][a][b][c]+w(i+a,i+k+x+b,i+2*k+x+y+c));
        for(int a=0;a<=x;a++)
        {
            for(int b=0;b<=y;b++)
            {
                for(int c=0;c<=z;c++)
                {
                    if(a)chk(f[i][a][b][c],f[i][a-1][b][c]);
                    if(b)chk(f[i][a][b][c],f[i][a][b-1][c]);
                    if(c)chk(f[i][a][b][c],f[i][a][b][c-1]);
                    if(i==k)chk(ans,f[i][a][b][c]);
                }
            }
        }
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>p[i].x>>p[i].y;
        if(p[i].x<p[1].x||(p[i].x==p[1].x&&p[i].y<p[1].y))
            swap(p[i],p[1]);
    }
    sort(p+2,p+1+n,cmp);
    k=n/3,r=n%3;
    for(int x=0;x<=r;x++)
    {
        for(int y=0;x+y<=r;y++)
        {
            int z=min(r,r-x-y);
            solve(x,y,z);
        }
    }
    printf("%.16f",ans);
    return 0;
}
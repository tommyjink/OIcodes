#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=6e5+10;
const double INF=1e18,M=1e9;
const double pi=acos(-1.0);
int n,A,B;
int a[N];
int r[N];
double f[N];
struct node
{
    int l,r;
    vector<int> h;
}t[N*4];
void build(int k,int l,int r)
{
    t[k].l=l,t[k].r=r;
    if(l==r)return;
    int mid=(l+r)>>1;
    build(k*2,l,mid);
    build(k*2+1,mid+1,r);
}
void insert(int k,int l,int r,int id)
{
    if(t[k].l>r||t[k].r<l)return;
    if(l<=t[k].l&&t[k].r<=r)
    {
        t[k].h.push_back(id);
        return;
    }
    insert(k*2,l,r,id);
    insert(k*2+1,l,r,id);
}
double w(int i,int j)
{
    return 2.0*A*sin(pi*abs(a[i]-a[j])/M)+B*1.0;
}
void cal(vector<int> &h,int l,int r,int optl,int optr)
{
    if(l>r)return;
    int mid=(l+r)>>1,p=optl;
    double mn=INF;
    for(int i=optl;i<=optr;i++)
    {
        int j=h[i];
        if(f[j]+w(j,mid)<mn)
        {
            mn=f[j]+w(j,mid);
            p=i;
        }
    }
    f[mid]=min(f[mid],mn);
    cal(h,l,mid-1,p,optr);
    cal(h,mid+1,r,optl,p);
}
void sol(int k)
{
    if(t[k].h.size())cal(t[k].h,t[k].l,t[k].r,0,t[k].h.size()-1);
    if(t[k].l==t[k].r)return;
    sol(k*2),sol(k*2+1);
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>A>>B;
    build(1,1,n);
    for(int i=1;i<=n;i++)
        cin>>a[i],f[i]=INF;
    f[1]=0;
    for(int i=1;i<=n-1;i++)
    {
        cin>>r[i];
        insert(1,i+1,r[i],i);
    }
    sol(1);
    for(int i=2;i<=n;i++)
        printf("%.10f\n",f[i]);
    return 0;
}
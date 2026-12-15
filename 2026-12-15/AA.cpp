#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=6e5+10;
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
void sol(int k)
{
    if(t[k].l!=t[k].r)
        sol(k*2);
    
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>A>>B;
    build(1,1,n);
    for(int i=1;i<=n;i++)
        cin>>a[i];
    for(int i=1;i<=n-1;i++)
    {
        cin>>r[i];
        insert(1,i+1,r[i],i);
    }

    return 0;
}
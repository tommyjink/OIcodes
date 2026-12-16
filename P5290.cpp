#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=2e5+10;
int n,a[N],l[N],r[N],now;
int id[N],h[N],ans=0;
int lazy[N*4];
vector<int> g[N];
struct node
{
    int l,r,mx;
}t[N*4];
bool cmp(int x,int y)
{
    return a[x]>a[y];
}
void pushup(int k)
{
    t[k].mx=max(t[k*2].mx,t[k*2+1].mx);
}
void pushdown(int k)
{
    if(lazy[k])
    {
        t[k*2].mx+=lazy[k];
        t[k*2+1].mx+=lazy[k];
        lazy[k*2]+=lazy[k];
        lazy[k*2+1]+=lazy[k];
        lazy[k]=0;
    }
}
void dfs(int x)
{
    l[x]=++now;
    for(int v:g[x])
        dfs(v);
    r[x]=now;
}
void build(int k,int l,int r)
{
    t[k].l=l,t[k].r=r;
    if(l==r)return;
    int mid=(l+r)>>1;
    build(k*2,l,mid);
    build(k*2+1,mid+1,r);
}
void add(int k,int l,int r,int v)
{
    if(t[k].l>r||t[k].r<l)return;
    if(t[k].l>=l&&t[k].r<=r)
    {
        t[k].mx+=v;
        lazy[k]+=v;
        return;
    }
    pushdown(k);
    add(k*2,l,r,v);
    add(k*2+1,l,r,v);
    pushup(k);
}
int query(int k,int l,int r)
{
    if(t[k].l>r||t[k].r<l)return 0;
    if(t[k].l>=l&&t[k].r<=r)return t[k].mx;
    pushdown(k);
    return max(query(k*2,l,r),query(k*2+1,l,r));
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    for(int i=1;i<=n;i++)
        cin>>a[i];
    for(int i=1;i<=n-1;i++)
    {
        int fa;cin>>fa;
        g[fa].push_back(i+1);
    }
    dfs(1);
    build(1,1,n);
    for(int i=1;i<=n;i++)
        id[i]=i;
    sort(id+1,id+n+1,cmp);
    for(int i=1;i<=n;i++)
    {
        int x=id[i];
        int mx=query(1,l[x],r[x]);
        h[i]=max(h[i-1],mx+1);
        // cout<<x<<","<<h[i]<<"!!"<<endl;
        ans+=(h[i]-h[i-1])*a[x];
        add(1,l[x],r[x],1);
    }
    cout<<ans<<endl;
    return 0;
}
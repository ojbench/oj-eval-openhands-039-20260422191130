#include <bits/stdc++.h>
#include "csr_matrix.hpp"

using namespace std;
using namespace sjtu;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input format is not explicitly specified; we design a simple protocol:
    // We'll read commands:
    // First line: n m q
    // Then q lines of operations:
    // type ...
    // Types:
    // set i j val
    // get i j
    // mul k followed by vector of size m
    // slice l r -> outputs dense matrix rows [l,r)
    // dump -> outputs dense matrix
    // This is primarily for local testing; OJ will include its own tests via include.

    size_t n, m; 
    if(!(cin>>n>>m)){
        return 0;
    }
    CSRMatrix<long long> mat(n,m);
    size_t q; if(!(cin>>q)) q=0;
    cout.setf(std::ios::fixed); cout<<setprecision(0);
    while(q--){
        string op; cin>>op;
        if(op=="set"){
            size_t i,j; long long v; cin>>i>>j>>v; mat.set(i,j,v); cout<<"ok\n";
        }else if(op=="get"){
            size_t i,j; cin>>i>>j; try{ cout<<mat.get(i,j)<<"\n"; }catch(const invalid_index&){ cout<<"err\n"; }
        }else if(op=="mul"){
            vector<long long> vec(m); for(size_t j=0;j<m;++j)cin>>vec[j];
            try{
                auto res = mat*vec; for(size_t i=0;i<res.size();++i){ if(i) cout<<' '; cout<<res[i]; } cout<<"\n";
            }catch(const size_mismatch&){ cout<<"err\n"; }
        }else if(op=="dump"){
            auto dense = mat.getMatrix();
            for(size_t i=0;i<dense.size();++i){
                for(size_t j=0;j<dense[i].size();++j){ if(j) cout<<' '; cout<<dense[i][j]; }
                cout<<"\n";
            }
        }else if(op=="slice"){
            size_t l,r; cin>>l>>r; try{
                auto sub = mat.getRowSlice(l,r);
                auto dense = sub.getMatrix();
                for(size_t i=0;i<dense.size();++i){
                    for(size_t j=0;j<dense[i].size();++j){ if(j) cout<<' '; cout<<dense[i][j]; }
                    cout<<"\n";
                }
            }catch(const invalid_index&){ cout<<"err\n"; }
        }else{
            // ignore unknown
        }
    }
    return 0;
}

#include"lib.h"
std::ifstream fin;
std::string path="date.in";
std::vector<std::string>input;
void lvl1(void);
void lvl2(void);
signed main(int argc,char**argv){
    if(argc>1){
        path=argv[1];
    }
    fin.open(path);
    std::string s,x;
    getline(fin,s);
    std::stringstream sin(s);
    while(sin>>x){
        input.push_back(x);
    }
    fin.close();
    for(auto&it:input){
        auto modif=it;
        for(int i=1;i<modif.size()-1;++i){
            modif[i-1]=modif[i];
        }
        modif.pop_back();
        modif.pop_back();
        // std::cerr<<modif<<std::endl;;
        it=modif;
    }
    std::cout<<"Level 1: ";lvl1();
    std::cout<<"Level 2: ";lvl2();
    return 0;
}
int oct(int x){
    if(!x)return 0;
    std::vector<int>ans;
    // std::cerr<<x<<std::endl;
    while(x){
        ans.push_back(x%8);
        x/=8;
    }
    // for(auto it:ans)std::cerr<<it;
    // std::cerr<<std::endl;
    int o=0;
    while(ans.size()){
        o*=10;
        o+=ans.back();
        ans.pop_back();
    }
    // std::cerr<<o<<std::endl;
    return o;
}
int calc(const int&x,const std::string&op){
    int ret=0;
    if(op=="oct"){
        ret=oct(x);
    }else if(op=="bksp"){
        if(x<10){
            ret=0;
        }else{
            auto sx=std::to_string(x);
            sx.pop_back();
            ret=stoi(sx);
        }
    }else if(op[0]=='/'){
        ret=x/stoi(std::string(op.begin()+1,op.begin()+op.size()));
    }else if(op[0]=='*'){
        ret=x*stoi(std::string(op.begin()+1,op.begin()+op.size()));
    }else if(op[1]=='-'&&op[2]=='>'){
        auto sx=std::to_string(x);
        for(auto&it:sx){
            if(it==op[0])it=op[3];
        }
        ret=stoi(sx);
    }else ret=stoi(std::to_string(x)+op);
    // std::cerr<<"x: "<<x<<" op: "<<op<<" ret: "<<ret<<std::endl;
    return ret;
}
void lvl1(void){
    std::set<int>st;
    for(const auto&d1:input){
        auto c1=calc(0,d1);
        // std::cerr<<c1<<std::endl;
        if(!st.count(c1)){
            st.insert(c1);
            // std::cerr<<c1<<": ["<<d1<<"]\n";
        }
        for(const auto&d2:input){
            auto c2=calc(c1,d2);
            if(!st.count(c2)){
                st.insert(c2);
                // std::cerr<<c2<<": ["<<d1<<"]["<<d2<<"]\n";
            }
            // std::cerr<<c2<<std::endl;
            for(const auto&d3:input){
                auto c3=calc(c2,d3);
                // std::cerr<<c3<<std::endl;
                if(!st.count(c3)){
                    st.insert(c3);
                    // std::cerr<<c3<<": ["<<d1<<"]["<<d2<<"]["<<d3<<"]\n";
                }
            }
        }
    }
    int sum=0;
    for(const auto&x:st){
        sum+=x;
    }
    std::cout<<sum<<"\n";
}
void lvl2(void){
    std::set<int>seen,st;
    seen.insert(0);
    st.insert(0);
    std::stack<int>sk;
    sk.push(0);
    while(!sk.empty()){
        int num=sk.top();
        sk.pop();
        for(const auto&d:input){
            int c=calc(num,d);
            if(c>=10000||seen.count(c))continue;
            seen.insert(c);
            st.insert(c);
            sk.push(c);
        }
    }
    int sum=0;
    for(const auto&x:st){
        sum+=x;
    }
    std::cout<<sum<<"\n";
}
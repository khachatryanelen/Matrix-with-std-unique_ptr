#include <iostream>
#include "matrix.h"

int main(int argc,const char* argv[]){
    matrix<int> m(3,4);
    m.init();
    std::cout<<m(2,2)<<std::endl;
    m.print();


    return 0;
}
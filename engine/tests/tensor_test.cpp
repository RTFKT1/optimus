#include <array>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include <optimus/tensor.hpp>

#define CHECK(condition)                                      \
    do{                                                       \
        if(!(condition)){                                     \
            std::cerr<<"failed: "<<#condition<<"\n";          \
            return EXIT_FAILURE;                              \
        }                                                     \
    }while(false)


int main(){
    optimus::Tensor t({2,3,4});\
    CHECK(t.size() == 24);

    CHECK(t.strides()[0] == 12 && t.strides()[1] == 4 && t.strides()[2] == 1);
    const std::array<std::size_t,3> index{1,2,3};
    t.at(index) = 5.0F;
    CHECK(t.at(index) == 5.0F);

    bool rejected = false;
    try{
        const std::array<std::size_t, 3> bad{0, 3, 0};
        t.at(bad) = 1.0F;
    }catch (const std::out_of_range&) {
        rejected = true;
    }
    CHECK(rejected);

    return EXIT_SUCCESS;
}
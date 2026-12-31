#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include "optimus/matmul.hpp"


int main(){
    optimus::Tensor a({2,3});
    optimus::Tensor b({3,2});

    std::ranges::copy(std::array<float, 6>{1, 2, 3, 4, 5, 6}, a.data().begin());
    std::ranges::copy(std::array<float, 6>{7, 8, 9, 10, 11, 12}, b.data().begin());

    const optimus::Tensor c = optimus::matmul(a,b);
    const std::array<float,4> expected{58, 64, 139, 154};

    if (c.shape()[0] != 2 || c.shape()[1] != 2 || !std::ranges::equal(c.data(), expected)) {
        std::cerr << "wrong product\n";
        return EXIT_FAILURE;
    }
    try {
        optimus::matmul(a, a);
    } catch (const std::invalid_argument&) {
        return EXIT_SUCCESS;
    }
    std::cerr << "mismatched shapes were accepted\n";
    return EXIT_FAILURE;
}

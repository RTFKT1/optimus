#pragma once
#include <cstddef>
#include <stdexcept>

#include "optimus/tensor.hpp"

namespace optimus{
    inline Tensor matmul(const Tensor &a, const Tensor &b){
        if(a.shape().size() != 2 || b.shape().size() != 2) throw std::invalid_argument("matmul need 2d tensors");

        const std::size_t m = a.shape()[0];
        const std::size_t k = a.shape()[1];
        const std::size_t n = b.shape()[1];

        if(b.shape()[0] != k) throw std::invalid_argument("internal dimensions differ");

        Tensor out({m,n});
        const float* pa = a.data().data();
        const float* pb = b.data().data();
        float* po = out.data().data();

        for(std::size_t i = 0;i < m;i++){
            for(std::size_t p = 0;p <k;p++){
                const float scale = pa[i*k+p];
                for(std::size_t j =0;j<n;j++){
                    po[i*n+j] += scale * pb[p*n+j];
                }
            }
        }
        return out;
    }
    
}
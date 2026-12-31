#pragma once
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>
#include <utility>


namespace optimus{
    class Tensor{
        public:
        explicit Tensor(std::vector<std::size_t> shape) : shape_(std::move(shape)),strides_(shape_.size()){
            std::size_t count = 1;

            for(std::size_t i = shape_.size(); i-- > 0;){
                strides_[i] = count;
                if(shape_[i] == 0) throw std::invalid_argument("zero dimension");
                if(count > std::numeric_limits<std::size_t>::max() / shape_[i]) throw std::length_error("Tensor too large");

                count *= shape_[i];
            }
            data_.resize(count);
        }

        float &at(std::span<const std::size_t> index){return data_[offset(index)];}
        float at(std::span<const std::size_t> index) const {return data_[offset(index)];}

        std::span<const std::size_t> shape() const {return shape_;}
        std::span<const std::size_t> strides() const {return strides_;}
        std::size_t size() const {return data_.size();} 

        std::span<float> data() { return data_; }
        std::span<const float> data() const { return data_; }   

        private:
        std::size_t offset(std::span<const std::size_t> index) const{
            if(index.size() != shape_.size()) throw std::invalid_argument("wrong rank");
            std::size_t result  = 0;

            for(std::size_t i = 0;i < index.size();++i){
                if(index[i] >= shape_[i]) throw std::out_of_range("index out of range");
                result += index[i] * strides_[i];
            }
            return result;
        }
        std::vector<std::size_t> shape_;
        std::vector<std::size_t> strides_;
        std::vector<float> data_;
        
    };

} //namespace optimus
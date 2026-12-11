/// @file unique_ptr.h
/// @author Reda KEROUCIHA <kerouicha_reda@outlook.com>
/// @section LICENSE
/// MIT License
///
/// Copyright (c) 2026 Reda Kerouicha <kerouicha_reda@outlook.com>
///
/// Permission is hereby granted, free of charge, to any person obtaining a copy
/// of this software and associated documentation files (the "Software"), to
/// deal
/// in the Software without restriction, including without limitation the rights
/// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
/// copies of the Software, and to permit persons to whom the Software is
/// furnished to do so, subject to the following conditions:
///
/// The above copyright notice and this permission notice shall be included in
/// all copies or substantial portions of the Software.
///
/// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
/// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
/// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
/// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
/// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
/// FROM,
/// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
/// THE
/// SOFTWARE.
///
/// https://medium.com/@karankakwani/c-smart-pointers-and-how-to-write-your-own-c0adcbdce04f
/// https://archive.is/20211025041014/https://medium.com/swlh/c-smart-pointers-and-how-to-write-your-own-c0adcbdce04f
/// https://eel.is/c++draft/unique.ptr

#ifndef KER_MEMORY_UNIQUE_PTR_H
#define KER_MEMORY_UNIQUE_PTR_H

#include <cstddef>

#include "default_delete.h"
namespace ker {
namespace memory {

template <class T, class D = ker::memory::default_delete<T>>
class unique_ptr {
public:
    using pointer = T*;
    using reference = T&;
    using element_type = T;
    using delete_type = D;
    unique_ptr() : ptr_(nullptr) {
    }
    unique_ptr(pointer ptr) : ptr_(ptr) {
    }
    unique_ptr(const unique_ptr&) = delete;
    unique_ptr& operator=(const unique_ptr&) = delete;
    unique_ptr(unique_ptr&& other) {
        this->ptr_ = other.ptr_;
        this->deleter_ = other.deleter_;
        other.ptr_ = nullptr;
    }

    unique_ptr& operator=(unique_ptr&& other) {
        clear();
        this->ptr_ = other.ptr_;
        this->deleter_ = other.deleter_;
        other.ptr_ = nullptr;
    }

    pointer operator->() {
        return this->ptr_;
    }
    reference operator*() {
        return *(this->ptr_);
    }
    ~unique_ptr() {
        clear();
    }

private:
    void clear() {
        if (ptr_ != nullptr) {
            deleter_(ptr_);
        }
    }
    pointer ptr_ = nullptr;
    delete_type deleter_{};
};

template <class T, class D>
class unique_ptr<T[], D> {
public:
    using pointer = T*;
    using reference = T&;
    using element_type = T;
    using delete_type = D;
    unique_ptr() : ptr_(nullptr) {
    }
    unique_ptr(pointer ptr) : ptr_(ptr) {
    }
    unique_ptr(const unique_ptr&) = delete;
    unique_ptr& operator=(const unique_ptr&) = delete;
    unique_ptr(unique_ptr&& other) {
        this->ptr_ = other.ptr_;
        this->deleter_ = other.deleter_;
        dyingObj.ptr_ = nullptr;
    }

    unique_ptr& operator=(unique_ptr&& other) {
        clear();
        this->ptr_ = other.ptr_;
        this->deleter_ = other.deleter_;
        other.ptr_ = nullptr;
    }

    pointer operator->() {
        return this->ptr_;
    }
    reference operator*() {
        return *(this->ptr_);
    }
    reference operator[](std::size_t index) {
        return this->ptr_[index];
    }
    ~unique_ptr() {
        clear();
    }

private:
    void clear() {
        if (ptr_ != nullptr) {
            deleter_(ptr_);
        }
    }
    pointer ptr_ = nullptr;
    delete_type deleter_{};
};
}  // namespace memory
}  // namespace ker

#endif  // KER_MEMORY_UNIQUE_PTR_H
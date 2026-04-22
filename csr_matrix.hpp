#ifndef CSR_MATRIX_HPP
#define CSR_MATRIX_HPP

#include <vector>
#include <exception>

namespace sjtu {

class size_mismatch : public std::exception {
public:
    const char *what() const noexcept override {
        return "Size mismatch";
    }
};

class invalid_index : public std::exception {
public:
    const char *what() const noexcept override {
        return "Index out of range";
    }
};

// TODO: Implement a CSR matrix class
// You only need to implement the TODOs in this file
// DO NOT modify other parts of this file
// DO NOT include any additional headers
// DO NOT use STL other than std::vector

template <typename T>
class CSRMatrix {

private:
    size_t rows_;
    size_t cols_;
    std::vector<size_t> indptr_;
    std::vector<size_t> indices_;
    std::vector<T> data_;

public:
    // Assignment operators are deleted
    CSRMatrix &operator=(const CSRMatrix &other) = delete;
    CSRMatrix &operator=(CSRMatrix &&other) = delete;

    // Constructor for empty matrix with dimensions
    // TODO: Initialize an empty CSR matrix with n rows and m columns
    CSRMatrix(size_t n, size_t m)
        : rows_(n), cols_(m), indptr_(n + 1, 0), indices_(), data_() {}

    // Constructor with pre-built CSR components
    // TODO: Initialize CSR matrix from existing CSR format data, validate sizes
    CSRMatrix(size_t n, size_t m, size_t count,
        const std::vector<size_t> &indptr,
        const std::vector<size_t> &indices,
        const std::vector<T> &data)
        : rows_(n), cols_(m), indptr_(indptr), indices_(indices), data_(data) {
        if (indptr_.size() != rows_ + 1) throw size_mismatch();
        if (indices_.size() != count || data_.size() != count) throw size_mismatch();
        if (indptr_.empty() || indptr_.back() != count) throw size_mismatch();
        // Validate non-decreasing indptr and index bounds
        for (size_t i = 0; i + 1 < indptr_.size(); ++i) {
            if (indptr_[i] > indptr_[i + 1]) throw size_mismatch();
        }
        for (size_t k = 0; k < indices_.size(); ++k) {
            if (indices_[k] >= cols_) throw invalid_index();
        }
        // Ensure each row has indices sorted ascending; perform insertion sort per row
        for (size_t i = 0; i < rows_; ++i) {
            size_t s = indptr_[i], e = indptr_[i + 1];
            for (size_t x = s + 1; x < e; ++x) {
                size_t key = indices_[x];
                T val = data_[x];
                size_t pos = x;
                while (pos > s && indices_[pos - 1] > key) {
                    indices_[pos] = indices_[pos - 1];
                    data_[pos] = data_[pos - 1];
                    --pos;
                }
                indices_[pos] = key;
                data_[pos] = val;
            }
        }
    }

    // Copy constructor
    CSRMatrix(const CSRMatrix &other) = default;

    // Move constructor
    CSRMatrix(CSRMatrix &&other) = default;

    // Constructor from dense matrix format (given as vector of vectors)
    // TODO: Convert dense matrix representation to CSR format
    CSRMatrix(size_t n, size_t m, const std::vector<std::vector<T>> &data)
        : rows_(n), cols_(m), indptr_(n + 1, 0) {
        if (data.size() != n) throw size_mismatch();
        indices_.clear();
        this->data_.clear();
        size_t nnz = 0;
        for (size_t i = 0; i < n; ++i) {
            if (data[i].size() != m) throw size_mismatch();
            for (size_t j = 0; j < m; ++j) {
                if (!(data[i][j] == T())) { // treat default value as zero
                    indices_.push_back(j);
                    this->data_.push_back(data[i][j]);
                    ++nnz;
                }
            }
            indptr_[i + 1] = nnz;
        }
    }

    // Destructor
    ~CSRMatrix() = default;

    // Get dimensions and non-zero count
    // TODO: Return the number of rows
    size_t getRowSize() const { return rows_; }

    // TODO: Return the number of columns
    size_t getColSize() const { return cols_; }

    // TODO: Return the count of non-zero elements
    size_t getNonZeroCount() const { return data_.size(); }

    // Element access
    // TODO: Retrieve element at position (i,j)
    T get(size_t i, size_t j) const {
        if (i >= rows_ || j >= cols_) throw invalid_index();
        size_t start = indptr_[i];
        size_t end = indptr_[i + 1];
        size_t l = start, r = end;
        while (l < r) {
            size_t mid = l + ((r - l) >> 1);
            size_t col = indices_[mid];
            if (col < j) l = mid + 1;
            else r = mid;
        }
        if (l < end && indices_[l] == j) return data_[l];
        return T();
    }

    // TODO: Set element at position (i,j), updating CSR structure as needed
    void set(size_t i, size_t j, const T &value) {
        if (i >= rows_ || j >= cols_) throw invalid_index();
        size_t start = indptr_[i];
        size_t end = indptr_[i + 1];
        size_t l = start, r = end;
        while (l < r) {
            size_t mid = l + ((r - l) >> 1);
            size_t col = indices_[mid];
            if (col < j) l = mid + 1;
            else r = mid;
        }
        if (l < end && indices_[l] == j) {
            data_[l] = value;
            return;
        }
        indices_.insert(indices_.begin() + l, j);
        data_.insert(data_.begin() + l, value);
        for (size_t rpos = i + 1; rpos < indptr_.size(); ++rpos) ++indptr_[rpos];
    }

    // Access CSR components
    // TODO: Return the row pointer array
    const std::vector<size_t> &getIndptr() const { return indptr_; }

    // TODO: Return the column indices array
    const std::vector<size_t> &getIndices() const { return indices_; }

    // TODO: Return the data values array
    const std::vector<T> &getData() const { return data_; }

    // Convert to dense matrix format
    // TODO: Convert CSR format to dense matrix representation
    std::vector<std::vector<T>> getMatrix() const {
        std::vector<std::vector<T>> mat(rows_, std::vector<T>(cols_, T()));
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t k = indptr_[i]; k < indptr_[i + 1]; ++k) {
                mat[i][indices_[k]] = data_[k];
            }
        }
        return mat;
    }

    // Matrix-vector multiplication
    // TODO: Implement multiplication of this matrix with vector vec
    std::vector<T> operator*(const std::vector<T> &vec) const {
        if (vec.size() != cols_) throw size_mismatch();
        std::vector<T> res(rows_, T());
        for (size_t i = 0; i < rows_; ++i) {
            T sum = T();
            for (size_t k = indptr_[i]; k < indptr_[i + 1]; ++k) {
                size_t j = indices_[k];
                sum = sum + data_[k] * vec[j];
            }
            res[i] = sum;
        }
        return res;
    }

    // Row slicing
    // TODO: Extract submatrix containing rows [l,r)
    CSRMatrix getRowSlice(size_t l, size_t r) const {
        if (l > r || r > rows_) throw invalid_index();
        size_t new_rows = r - l;
        CSRMatrix<T> sub(new_rows, cols_);
        sub.indptr_.assign(new_rows + 1, 0);
        size_t nnz = 0;
        for (size_t i = 0; i < new_rows; ++i) {
            size_t row = l + i;
            for (size_t k = indptr_[row]; k < indptr_[row + 1]; ++k) {
                sub.indices_.push_back(indices_[k]);
                sub.data_.push_back(data_[k]);
                ++nnz;
            }
            sub.indptr_[i + 1] = nnz;
        }
        return sub;
    }
};

}

#endif // CSR_MATRIX_HPP

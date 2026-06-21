//
// Created by cartercpp on 6/21/26.
//

#ifndef LAZYMATRIXOPERATIONS_MATRIX_H
#define LAZYMATRIXOPERATIONS_MATRIX_H

#include <stdexcept>
#include <initializer_list>
#include <array>
#include <type_traits>
#include <concepts>
#include <cstddef>

template <typename ValueType, std::size_t Rows, std::size_t Columns>
    requires ((std::integral<ValueType> || std::floating_point<ValueType>) && (Rows > 0) && (Columns > 0))
class matrix
{
public:

    using value_type = ValueType;

    // CONSTRUCTORS & STUFF

    constexpr matrix() = default;

    constexpr matrix(std::initializer_list<ValueType> values)
    {
        if (values.size() != s_size)
            throw std::invalid_argument{"Insufficient # of arguments given"};

        for (std::size_t i = 0; i < values.size(); ++i)
            m_data[i] = *(values.begin() + i);
    }

    // METHODS

    static constexpr std::size_t rows() noexcept
    {
        return Rows;
    }

    static constexpr std::size_t columns() noexcept
    {
        return Columns;
    }

    constexpr ValueType& operator[](std::size_t row, std::size_t column)
    {
        return m_data[row * Columns + column];
    }

    constexpr const ValueType& operator[](std::size_t row, std::size_t column) const
    {
        return m_data[row * Columns + column];
    }

private:

    static constexpr std::size_t s_size = Rows * Columns;
    std::array<ValueType, s_size> m_data;
};

template <typename Left, typename Right>
class lazy_add;

template <typename Left, typename Right>
class lazy_subtract;

template <typename Left, typename Right>
class lazy_multiply;

template <typename T>
constexpr bool is_matrix_v = false;

template <typename ValueType, std::size_t Rows, std::size_t Columns>
constexpr bool is_matrix_v<matrix<ValueType, Rows, Columns>> = true;

template <typename Left, typename Right> requires (is_matrix_v<Left> && is_matrix_v<Right>)
constexpr bool is_matrix_v<lazy_add<Left, Right>> = true;

template <typename Left, typename Right> requires (is_matrix_v<Left> && is_matrix_v<Right>)
constexpr bool is_matrix_v<lazy_subtract<Left, Right>> = true;

template <typename Left, typename Right> requires (is_matrix_v<Left> && is_matrix_v<Right>)
constexpr bool is_matrix_v<lazy_multiply<Left, Right>> = true;

template <typename Left, typename Right> requires (is_matrix_v<Left> && is_matrix_v<Right>
                                                    && (Left::rows() == Right::rows()) && (Left::columns() == Right::columns()))
class lazy_add<Left, Right>
{
public:

    using value_type = std::common_type_t<typename Left::value_type, typename Right::value_type>;

    // CONSTRUCTORS & STUFF

    constexpr lazy_add(const Left& left, const Right& right) noexcept
    : m_left{left}, m_right{right}
    {}

    // METHODS

    static constexpr std::size_t rows() noexcept
    {
        return Left::rows();
    }

    static constexpr std::size_t columns() noexcept
    {
        return Left::columns();
    }

    constexpr auto operator[](std::size_t row, std::size_t column) const
    {
        return m_left[row, column] + m_right[row, column];
    }

private:

    Left m_left;
    Right m_right;
};

template <typename Left, typename Right> requires (is_matrix_v<Left> && is_matrix_v<Right>
                                                    && (Left::rows() == Right::rows()) && (Left::columns() == Right::columns()))
class lazy_subtract<Left, Right>
{
public:

    using value_type = std::common_type_t<typename Left::value_type, typename Right::value_type>;

    // CONSTRUCTORS & STUFF

    constexpr lazy_subtract(const Left& left, const Right& right) noexcept
    : m_left{left}, m_right{right}
    {}

    // METHODS

    static constexpr std::size_t rows() noexcept
    {
        return Left::rows();
    }

    static constexpr std::size_t columns() noexcept
    {
        return Left::columns();
    }

    constexpr auto operator[](std::size_t row, std::size_t column) const
    {
        return m_left[row, column] - m_right[row, column];
    }

private:

    Left m_left;
    Right m_right;
};

template <typename Left, typename Right> requires (is_matrix_v<Left> && is_matrix_v<Right> && (Left::columns() == Right::rows()))
class lazy_multiply<Left, Right>
{
public:

    using value_type = std::common_type_t<typename Left::value_type, typename Right::value_type>;

    // CONSTRUCTORS & STUFF

    constexpr lazy_multiply(const Left& left, const Right& right) noexcept
    : m_left{left}, m_right{right}
    {}

    // METHODS & STUFF

    static constexpr std::size_t rows() noexcept
    {
        return Left::rows();
    }

    static constexpr std::size_t columns() noexcept
    {
        return Right::columns();
    }

    constexpr value_type operator[](std::size_t row, std::size_t column) const
    {
        value_type output = 0;

        for (std::size_t i = 0; i < s_iterCount; ++i)
            output += m_left[row, i] * m_right[i, column];

        return output;
    }

private:

    static constexpr std::size_t s_iterCount = Left::columns();

    Left m_left;
    Right m_right;
};

template <typename Left, typename Right>
constexpr lazy_add<Left, Right> operator+(const Left& left, const Right& right)
{
    return lazy_add<Left, Right>{left, right};
}

template <typename Left, typename Right>
constexpr lazy_subtract<Left, Right> operator-(const Left& left, const Right& right)
{
    return lazy_subtract<Left, Right>{left, right};
}

template <typename Left, typename Right>
constexpr lazy_multiply<Left, Right> operator*(const Left& left, const Right& right)
{
    return lazy_multiply<Left, Right>{left, right};
}

template <typename Left, typename Right> requires (is_matrix_v<Left> && is_matrix_v<Right>)
constexpr bool operator==(const Left& left, const Right& right) noexcept
{
    if ((left.rows() != right.rows()) || (left.columns() != right.columns()))
        return false;

    for (std::size_t row = 0; row < left.rows(); ++row)
        for (std::size_t column = 0; column < right.columns(); ++column)
            if (left[row, column] != right[row, column])
                return false;

    return true;
}

template <typename Left, typename Right> requires (is_matrix_v<Left> && is_matrix_v<Right>)
constexpr bool operator!=(const Left& left, const Right& right) noexcept
{
    return !(left == right);
}

#endif //LAZYMATRIXOPERATIONS_MATRIX_H
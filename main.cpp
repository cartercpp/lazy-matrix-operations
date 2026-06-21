#include "matrix.h"

int main()
{
    constexpr matrix<int, 3, 3> left{
        1, 2, 3,
        4, 5, 6,
        7, 8, 9
    };

    constexpr matrix<int, 3, 3> right{
        9, 8, 7,
        6, 5, 4,
        3, 2, 1
    };

    constexpr matrix<int, 3, 3> temp{
        -30, -24, -18,
        -84, -69, -54,
        -138, -114, -90
    };

    constexpr matrix<int, 3, 3> output{
        0, 0, 0,
        0, 0, 0,
        0, 0, 0
    };

    static_assert(left * right + temp == output);

    return 0;
}

#include <cstdlib>
#include <iostream>

#include "matrix.h"

void clearScreen()
{
#if defined(__unix__) || (defined(__APPLE__) && defined(__MACH__))
    system("clear");
#else
    system("cls");
#endif
}

void printMatrix(const Matrix<int>& matrix)
{
    std::cout << std::endl;

    if (!matrix.isEmpty())
    {
        const matrix_size_t c_LastRowNumber{matrix.getNrOfRows() - 1};

        for (matrix_size_t rowNumber{0}; rowNumber < c_LastRowNumber; ++rowNumber)
        {
            for (Matrix<int>::ConstZIterator it{matrix.getConstZIterator(rowNumber, 0)};
                 it != matrix.getConstZIterator(rowNumber + 1, 0); ++it)
            {
                std::cout << *it << " ";
            }

            std::cout << std::endl;
        }

        for (Matrix<int>::ConstZIterator it{matrix.getConstZIterator(c_LastRowNumber, 0)}; it != matrix.constZEnd();
             ++it)
        {
            std::cout << *it << " ";
        }

        std::cout << std::endl;
    }

    std::cout << std::endl;
}

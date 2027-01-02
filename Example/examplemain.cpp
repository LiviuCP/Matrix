// clang-format off
/* Small example project illustrating the usage of the Matrix library */

#include <iostream>
#include <algorithm>

#include "matrix.h"

using IntMatrix = Matrix<int>;

extern void clearScreen();
extern void printMatrix(const IntMatrix& matrix);

int main()
{
    clearScreen();

    std::cout << "This is a small usage example of the Matrix library" << std::endl << std::endl;
    std::cout << "We will take a Matrix and perform following operations:" << std::endl;
    std::cout << "- calculate column subtotals" << std::endl;
    std::cout << "- perform a per-column sorting in decreasing order" << std::endl;
    std::cout << "- replace the origin diagonal values with a new value" << std::endl;
    std::cout << "- insert a row with the calculated subtotals within matrix" << std::endl << std::endl;

    IntMatrix matrix{4, 5, {
            -1,  6,  8, 2,  4,
             5,  7,  1, 1, -1,
             5, -5,  4, 1,  2,
             0,  1, -1, 0,  6
    }};

    IntMatrix matrixCopy{matrix}; // matrix copy not really needed, it's just for demonstrating the usage of the copy constructor
    IntMatrix columnSubtotalsMatrix{{1, matrix.getNrOfColumns()}, 0};

    {
        const matrix_size_t c_LastRowNumber{matrix.getNrOfRows() - 1};
        const matrix_size_t c_LastColumnNumber{matrix.getNrOfColumns() - 1};

        for (matrix_size_t columnNumber{0}; columnNumber < c_LastColumnNumber; ++columnNumber)
        {
            int currentSubtotal{0};

            for (IntMatrix::ConstNIterator it{matrix.getConstNIterator(0, columnNumber)}; it != matrix.getConstNIterator(0, columnNumber + 1); ++it)
            {
                currentSubtotal += *it;
            }

            columnSubtotalsMatrix.at(0, columnNumber) = currentSubtotal;
        }

        int lastSubtotal{0};

        for (IntMatrix::ConstNIterator it{matrix.getConstNIterator(0, c_LastColumnNumber)}; it != matrix.constNEnd(); ++it)
        {
            lastSubtotal += *it;
        }

        columnSubtotalsMatrix.at(0, c_LastColumnNumber) = lastSubtotal;

        for (matrix_size_t columnNumber{c_LastColumnNumber}; columnNumber > 0; --columnNumber)
        {
            std::sort(matrixCopy.getReverseNIterator(c_LastRowNumber, columnNumber), matrixCopy.getReverseNIterator(c_LastRowNumber, columnNumber - 1));
        }

        std::sort(matrixCopy.getReverseNIterator(c_LastRowNumber, 0), matrixCopy.reverseNEnd());
    }

    std::cout << "The original matrix is: " << std::endl;

    printMatrix(matrix);

    std::cout << "The column subtotals are: " << std::endl;

    printMatrix(columnSubtotalsMatrix);

    std::cout << "The per column decreasingly sorted matrix is: " << std::endl;

    printMatrix(matrixCopy);

    const int diagonalValue{-9};

    matrix = std::move(matrixCopy); // just for demonstrating the usage of the move assignment operator

    for (IntMatrix::DIterator it{matrix.dBegin(0)}; it != matrix.dEnd(0); ++it)
    {
        *it = diagonalValue;
    }

    std::cout << "After replacing the origin diagonal values of the sorted matrix with value " << diagonalValue << " the updated matrix is: " << std::endl;

    printMatrix(matrix);

    const matrix_size_t rowPositionToInsert{1};
    matrix.insertRow(rowPositionToInsert);

    for (IntMatrix::ZIterator it{matrix.getZIterator(rowPositionToInsert, 0)}; it != matrix.getZIterator(rowPositionToInsert + 1, 0); ++it)
    {
        const std::optional<matrix_size_t> c_ColumnNr{it.getCoordinates().second};

        if (c_ColumnNr.has_value())
        {
            *it = columnSubtotalsMatrix.at(0, *c_ColumnNr);
        }
        else
        {
            assert(false);
            break;
        }
    }

    std::cout << "After inserting the subtotals on row " << rowPositionToInsert + 1 << " the final matrix is: " << std::endl;

    printMatrix(matrix);

    std::cout << "Goodbye!" << std::endl << std::endl;

    return 0;
}
// clang-format on

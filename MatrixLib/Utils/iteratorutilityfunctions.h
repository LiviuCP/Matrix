#pragma once

#include <algorithm>
#include <cassert>
#include <cmath>
#include <optional>

#include "../Matrix/matrixdimensions.h"

/* These functions should solely be used by iterator classes.

   They rely on correct data provided from Matrix class when iterators get constructed
   or from iterator classes when row/column numbers are being retrieved.
*/

using matrix_size_t = Matr::size_t;
using matrix_diff_t = Matr::diff_t;

using MatrixPoint = std::pair<std::optional<matrix_size_t>, std::optional<matrix_size_t>>;

/* For non-diagonal iterators the end iterator index can also be calculated using the compute functions. */

static std::optional<matrix_diff_t> computeForwardNonDiagIteratorIndex(
    matrix_size_t matrixPrimaryDimension, matrix_size_t matrixSecondaryDimension,
    std::optional<matrix_size_t> matrixPrimaryCoordinate, std::optional<matrix_size_t> matrixSecondaryCoordinate)
{
    return matrixPrimaryCoordinate.has_value() && matrixSecondaryCoordinate.has_value()
               ? matrixPrimaryCoordinate < matrixPrimaryDimension && matrixSecondaryDimension > matrix_size_t{0} &&
                         matrixSecondaryCoordinate <= matrixSecondaryDimension
                     ? static_cast<matrix_diff_t>(*matrixPrimaryCoordinate) *
                               static_cast<matrix_diff_t>(matrixSecondaryDimension) +
                           static_cast<matrix_diff_t>(*matrixSecondaryCoordinate)
                 : matrixPrimaryDimension > matrix_size_t{0} && matrixSecondaryDimension > matrix_size_t{0} &&
                         matrixPrimaryCoordinate == matrixPrimaryDimension &&
                         matrixSecondaryCoordinate == matrixSecondaryDimension
                     ? static_cast<matrix_diff_t>(matrixPrimaryDimension) *
                           static_cast<matrix_diff_t>(matrixSecondaryDimension)
                     : std::optional<matrix_diff_t>{}
               : std::optional<matrix_diff_t>{};
}

static std::optional<matrix_diff_t> computeReverseNonDiagIteratorIndex(
    matrix_size_t matrixPrimaryDimension, matrix_size_t matrixSecondaryDimension,
    std::optional<matrix_size_t> matrixPrimaryCoordinate, std::optional<matrix_size_t> matrixSecondaryCoordinate)
{
    return matrixPrimaryCoordinate.has_value() && matrixSecondaryCoordinate.has_value() &&
                   matrixPrimaryCoordinate < matrixPrimaryDimension &&
                   matrixSecondaryCoordinate < matrixSecondaryDimension
               ? (static_cast<matrix_diff_t>(matrixPrimaryDimension) -
                  static_cast<matrix_diff_t>(*matrixPrimaryCoordinate)) *
                         static_cast<matrix_diff_t>(matrixSecondaryDimension) -
                     static_cast<matrix_diff_t>(*matrixSecondaryCoordinate) - matrix_diff_t{1}
           : matrixPrimaryDimension > matrix_size_t{0} && matrixSecondaryDimension > matrix_size_t{0} &&
                   !matrixPrimaryCoordinate.has_value() &&
                   matrixSecondaryCoordinate == matrixSecondaryDimension - matrix_size_t{1}
               ? static_cast<matrix_diff_t>(matrixPrimaryDimension) *
                     static_cast<matrix_diff_t>(matrixSecondaryDimension)
               : std::optional<matrix_diff_t>{};
}

/* For diagonal iterators computing the end iterator diagonal number and index using the compute functions is not
   supported. These should be correctly provided by Matrix when calling the iterator constructors.
*/

static std::pair<matrix_diff_t, std::optional<matrix_size_t>> computeForwardDIteratorDiagNrAndIndex(
    matrix_size_t nrOfMatrixRows, matrix_size_t nrOfMatrixColumns, std::optional<matrix_size_t> rowNr,
    std::optional<matrix_size_t> columnNr)
{
    matrix_diff_t diagonalNr{0};
    std::optional<matrix_size_t> diagonalIndex;

    if (nrOfMatrixRows > matrix_size_t{0} && nrOfMatrixColumns > matrix_size_t{0} && rowNr.has_value() &&
        columnNr.has_value() && rowNr < nrOfMatrixRows && columnNr < nrOfMatrixColumns)
    {
        diagonalNr = static_cast<matrix_diff_t>(*columnNr) - static_cast<matrix_diff_t>(*rowNr);
        diagonalIndex = std::min(*rowNr, *columnNr);
    }

    return {diagonalNr, diagonalIndex};
}

static std::pair<matrix_diff_t, std::optional<matrix_size_t>> computeReverseDIteratorDiagNrAndIndex(
    matrix_size_t nrOfMatrixRows, matrix_size_t nrOfMatrixColumns, std::optional<matrix_size_t> rowNr,
    std::optional<matrix_size_t> columnNr)
{
    matrix_diff_t diagonalNr{0};
    std::optional<matrix_size_t> diagonalIndex;

    if (nrOfMatrixRows > matrix_size_t{0} && nrOfMatrixColumns > matrix_size_t{0} && rowNr.has_value() &&
        columnNr.has_value() && rowNr < nrOfMatrixRows && columnNr < nrOfMatrixColumns)
    {

        diagonalNr = static_cast<matrix_diff_t>(*columnNr) - static_cast<matrix_diff_t>(*rowNr);

        const matrix_size_t c_DiagonalSize =
            nrOfMatrixRows >= nrOfMatrixColumns
                ? (diagonalNr < matrix_diff_t{0} ? nrOfMatrixRows + diagonalNr : nrOfMatrixColumns - diagonalNr)
                : (diagonalNr <= matrix_diff_t{0} ? nrOfMatrixRows + diagonalNr : nrOfMatrixColumns - diagonalNr);

        diagonalIndex = diagonalNr < matrix_diff_t{0} ? c_DiagonalSize - matrix_size_t{1} - *columnNr
                                                      : c_DiagonalSize - matrix_size_t{1} - *rowNr;
    }

    return {diagonalNr, diagonalIndex};
}

static std::pair<matrix_diff_t, std::optional<matrix_size_t>> computeForwardMIteratorDiagNrAndIndex(
    matrix_size_t nrOfMatrixRows, matrix_size_t nrOfMatrixColumns, std::optional<matrix_size_t> rowNr,
    std::optional<matrix_size_t> columnNr)
{
    matrix_diff_t diagonalNr{0};
    std::optional<matrix_size_t> diagonalIndex;

    if (nrOfMatrixRows > matrix_size_t{0} && nrOfMatrixColumns > matrix_size_t{0} && rowNr.has_value() &&
        columnNr.has_value() && rowNr < nrOfMatrixRows && columnNr < nrOfMatrixColumns)
    {
        diagonalNr = static_cast<matrix_diff_t>(nrOfMatrixColumns) - static_cast<matrix_diff_t>(*columnNr) -
                     static_cast<matrix_diff_t>(*rowNr) - matrix_diff_t{1};
        diagonalIndex = std::min<matrix_size_t>(*rowNr, nrOfMatrixColumns - *columnNr - matrix_size_t{1});
    }

    return {diagonalNr, diagonalIndex};
}

static std::pair<matrix_diff_t, std::optional<matrix_size_t>> computeReverseMIteratorDiagNrAndIndex(
    matrix_size_t nrOfMatrixRows, matrix_size_t nrOfMatrixColumns, std::optional<matrix_size_t> rowNr,
    std::optional<matrix_size_t> columnNr)
{
    matrix_diff_t diagonalNr{0};
    std::optional<matrix_size_t> diagonalIndex;

    if (nrOfMatrixRows > matrix_size_t{0} && nrOfMatrixColumns > matrix_size_t{0} && rowNr.has_value() &&
        columnNr.has_value() && rowNr < nrOfMatrixRows && columnNr < nrOfMatrixColumns)
    {
        diagonalNr = static_cast<matrix_diff_t>(nrOfMatrixColumns) - static_cast<matrix_diff_t>(*columnNr) -
                     static_cast<matrix_diff_t>(*rowNr) - matrix_diff_t{1};

        /* There should be no overflow risk (the absolute value of the diagonal number is lower than number of
         * rows (negative) / columns (positive) */
        const matrix_size_t c_DiagonalSize =
            nrOfMatrixRows >= nrOfMatrixColumns
                ? (diagonalNr < matrix_diff_t{0} ? nrOfMatrixRows - static_cast<matrix_size_t>(-diagonalNr)
                                                 : nrOfMatrixColumns + static_cast<matrix_size_t>(-diagonalNr))
                : (diagonalNr <= matrix_diff_t{0} ? nrOfMatrixRows - static_cast<matrix_size_t>(-diagonalNr)
                                                  : nrOfMatrixColumns - static_cast<matrix_size_t>(diagonalNr));

        diagonalIndex = diagonalNr < matrix_diff_t{0} ? c_DiagonalSize - nrOfMatrixColumns + *columnNr
                                                      : c_DiagonalSize - matrix_size_t{1} - *rowNr;
    }

    return {diagonalNr, diagonalIndex};
}

/* Helper functions for iterator row/column number getters:
   - end iterator row/column numbers supported
   - when diagonal index equals the diagonal size we are talking about an end iterator
*/

static std::optional<matrix_size_t> computeForwardZIteratorRowNr(std::optional<matrix_diff_t> index,
                                                                 matrix_size_t nrOfMatrixColumns)
{
    return index.has_value() && nrOfMatrixColumns > matrix_size_t{0}
               ? static_cast<matrix_size_t>(*index / static_cast<matrix_diff_t>(nrOfMatrixColumns))
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeForwardZIteratorColumnNr(std::optional<matrix_diff_t> index,
                                                                    matrix_size_t nrOfMatrixColumns)
{
    return index.has_value() && nrOfMatrixColumns > matrix_size_t{0}
               ? static_cast<matrix_size_t>(*index % static_cast<matrix_diff_t>(nrOfMatrixColumns))
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeReverseZIteratorRowNr(std::optional<matrix_diff_t> index,
                                                                 matrix_size_t nrOfMatrixRows,
                                                                 matrix_size_t nrOfMatrixColumns)
{
    return index.has_value() && nrOfMatrixRows > matrix_size_t{0} && nrOfMatrixColumns > matrix_size_t{0} &&
                   index < static_cast<matrix_diff_t>(nrOfMatrixRows) * static_cast<matrix_diff_t>(nrOfMatrixColumns)
               ? static_cast<matrix_size_t>(nrOfMatrixRows) -
                     static_cast<matrix_size_t>(*index / static_cast<matrix_diff_t>(nrOfMatrixColumns)) -
                     matrix_size_t{1}
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeReverseZIteratorColumnNr(std::optional<matrix_diff_t> index,
                                                                    matrix_size_t nrOfMatrixRows,
                                                                    matrix_size_t nrOfMatrixColumns)
{
    return index.has_value() && nrOfMatrixRows > matrix_size_t{0} && nrOfMatrixColumns > matrix_size_t{0}
               ? index < static_cast<matrix_diff_t>(nrOfMatrixRows) * static_cast<matrix_diff_t>(nrOfMatrixColumns)
                     ? static_cast<matrix_size_t>(nrOfMatrixColumns) -
                           static_cast<matrix_size_t>(*index % static_cast<matrix_diff_t>(nrOfMatrixColumns)) -
                           matrix_size_t{1}
                 : index == static_cast<matrix_diff_t>(nrOfMatrixRows) * static_cast<matrix_diff_t>(nrOfMatrixColumns)
                     ? static_cast<matrix_size_t>(nrOfMatrixColumns) - matrix_size_t{1}
                     : std::optional<matrix_size_t>{}
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeForwardNIteratorRowNr(std::optional<matrix_diff_t> index,
                                                                 matrix_size_t nrOfMatrixRows)
{
    return index.has_value() && nrOfMatrixRows > matrix_size_t{0}
               ? static_cast<matrix_size_t>(*index % static_cast<matrix_diff_t>(nrOfMatrixRows))
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeForwardNIteratorColumnNr(std::optional<matrix_diff_t> index,
                                                                    matrix_size_t nrOfMatrixRows)
{
    return index.has_value() && nrOfMatrixRows > matrix_size_t{0}
               ? static_cast<matrix_size_t>(*index / static_cast<matrix_diff_t>(nrOfMatrixRows))
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeReverseNIteratorRowNr(std::optional<matrix_diff_t> index,
                                                                 matrix_size_t nrOfMatrixRows,
                                                                 matrix_size_t nrOfMatrixColumns)
{
    return index.has_value() && nrOfMatrixRows > matrix_size_t{0} && nrOfMatrixColumns > matrix_size_t{0}
               ? index < static_cast<matrix_diff_t>(nrOfMatrixRows) * static_cast<matrix_diff_t>(nrOfMatrixColumns)
                     ? static_cast<matrix_size_t>(nrOfMatrixRows) -
                           static_cast<matrix_size_t>(*index % static_cast<matrix_diff_t>(nrOfMatrixRows)) -
                           matrix_size_t{1}
                 : index == static_cast<matrix_diff_t>(nrOfMatrixColumns) * static_cast<matrix_diff_t>(nrOfMatrixRows)
                     ? static_cast<matrix_size_t>(nrOfMatrixRows) - matrix_size_t{1}
                     : std::optional<matrix_size_t>{}
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeReverseNIteratorColumnNr(std::optional<matrix_diff_t> index,
                                                                    matrix_size_t nrOfMatrixRows,
                                                                    matrix_size_t nrOfMatrixColumns)
{
    return index.has_value() && nrOfMatrixRows > matrix_size_t{0} && nrOfMatrixColumns > matrix_size_t{0} &&
                   index < static_cast<matrix_diff_t>(nrOfMatrixRows) * static_cast<matrix_diff_t>(nrOfMatrixColumns)
               ? static_cast<matrix_size_t>(nrOfMatrixColumns) -
                     static_cast<matrix_size_t>(*index / static_cast<matrix_diff_t>(nrOfMatrixRows)) - matrix_size_t{1}
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeForwardDIteratorRowNr(matrix_diff_t diagonalNr,
                                                                 std::optional<matrix_size_t> diagonalIndex)
{
    return diagonalIndex.has_value() ? diagonalNr < matrix_diff_t{0}
                                           ? *diagonalIndex + static_cast<matrix_size_t>(-diagonalNr)
                                           : *diagonalIndex
                                     : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeForwardDIteratorColumnNr(matrix_diff_t diagonalNr,
                                                                    std::optional<matrix_size_t> diagonalIndex)
{
    return diagonalIndex.has_value() ? diagonalNr < matrix_diff_t{0}
                                           ? *diagonalIndex
                                           : *diagonalIndex + static_cast<matrix_size_t>(diagonalNr)
                                     : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeReverseDIteratorRowNr(matrix_diff_t diagonalNr,
                                                                 std::optional<matrix_size_t> diagonalIndex,
                                                                 matrix_size_t diagonalSize)
{
    return diagonalIndex.has_value() && diagonalSize > matrix_size_t{0} && diagonalIndex <= diagonalSize
               ? diagonalNr < matrix_diff_t{0}
                     ? diagonalSize - *diagonalIndex + static_cast<matrix_size_t>(-diagonalNr) - matrix_size_t{1}
                 : diagonalIndex < diagonalSize ? diagonalSize - *diagonalIndex - matrix_size_t{1}
                                                : std::optional<matrix_size_t>{}
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeReverseDIteratorColumnNr(matrix_diff_t diagonalNr,
                                                                    std::optional<matrix_size_t> diagonalIndex,
                                                                    matrix_size_t diagonalSize)
{
    return diagonalIndex.has_value() && diagonalSize > matrix_size_t{0} && diagonalIndex <= diagonalSize
               ? diagonalNr > matrix_diff_t{0}
                     ? diagonalSize - *diagonalIndex + static_cast<matrix_size_t>(diagonalNr) - matrix_size_t{1}
                 : diagonalIndex < diagonalSize ? diagonalSize - *diagonalIndex - matrix_size_t{1}
                                                : std::optional<matrix_size_t>{}
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeForwardMIteratorRowNr(matrix_diff_t diagonalNr,
                                                                 std::optional<matrix_size_t> diagonalIndex)
{
    return diagonalIndex.has_value() ? diagonalNr < matrix_diff_t{0}
                                           ? *diagonalIndex + static_cast<matrix_size_t>(-diagonalNr)
                                           : *diagonalIndex
                                     : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeForwardMIteratorColumnNr(matrix_diff_t diagonalNr,
                                                                    std::optional<matrix_size_t> diagonalIndex,
                                                                    matrix_size_t nrOfMatrixColumns)
{
    /* no overflow as for positive diagonals the diagonal number should be strictly smaller */
    /* than the number of matrix columns if the matrix is not empty */
    return diagonalIndex.has_value() && nrOfMatrixColumns > matrix_size_t{0} && diagonalIndex < nrOfMatrixColumns
               ? diagonalNr < matrix_diff_t{0} ? nrOfMatrixColumns - *diagonalIndex - matrix_size_t{1}
                 : diagonalIndex < nrOfMatrixColumns - static_cast<matrix_size_t>(diagonalNr)
                     ? nrOfMatrixColumns - static_cast<matrix_size_t>(diagonalNr) - *diagonalIndex - matrix_size_t{1}
                     : std::optional<matrix_size_t>{}
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeReverseMIteratorRowNr(matrix_diff_t diagonalNr,
                                                                 std::optional<matrix_size_t> diagonalIndex,
                                                                 matrix_size_t diagonalSize)
{
    return diagonalIndex.has_value() && diagonalSize > matrix_size_t{0} && diagonalIndex <= diagonalSize
               ? diagonalNr < matrix_diff_t{0}
                     ? diagonalSize - *diagonalIndex + static_cast<matrix_size_t>(-diagonalNr) - matrix_size_t{1}
                 : diagonalIndex < diagonalSize ? diagonalSize - *diagonalIndex - matrix_size_t{1}
                                                : std::optional<matrix_size_t>{}
               : std::optional<matrix_size_t>{};
}

static std::optional<matrix_size_t> computeReverseMIteratorColumnNr(matrix_diff_t diagonalNr,
                                                                    std::optional<matrix_size_t> diagonalIndex,
                                                                    matrix_size_t diagonalSize,
                                                                    matrix_size_t nrOfMatrixColumns)
{
    /* no overflow risk for positive diagonals: diagonal size added to diagonal number equals the number of columns */
    return diagonalIndex.has_value() && diagonalSize > matrix_size_t{0} && nrOfMatrixColumns > matrix_size_t{0} &&
                   diagonalIndex <= diagonalSize && diagonalSize <= nrOfMatrixColumns
               ? diagonalNr < matrix_diff_t{0}
                     ? nrOfMatrixColumns - diagonalSize + *diagonalIndex
                     : nrOfMatrixColumns - diagonalSize + *diagonalIndex - static_cast<matrix_size_t>(diagonalNr)
               : std::optional<matrix_size_t>{};
}

/* Retrieves the row and column number of the matrix based on given diagonal index:
   - the diagonal index is included in the result as it might be clamped in case it exceeds the given bounds (0 and
   maximum number of elements)
   - the mapping is matrix element type independent, instead of a matrix only its dimensions are required
   - null result for "empty matrix" (at least one provided matrix dimension is 0), no exceptions triggered

   Diagonal indexes are counted starting with the top left corner (element (0, 0)) and ending with bottom right corner
   (e.g. (4, 5) for a 5 x 6 matrix) as given in the example:

    0  2  5  9 14 19
    1  4  8 13 18 23
    3  7 12 17 22 26
    6 11 16 21 25 28
   10 15 20 24 27 29

   Diagonal numbers are counted starting with the top-left corner (diagonal 0) and ending with the bottom-right corner
   (diagonal nr_of_rows + nr_of_columns - 2). For the above example:
    - diagonal 0: index 0
    - diagonal 1: indexes 1, 2
    ...
    - diagonal 4: indexes 10-14 (max size diagonal)
    - diagonal 5: indexes 15-19 (max size diagonal)
    ...
    - diagonal 8: indexes 27-28
    - diagonal 9: index 29

   There are three scenarios/cases that would be taken into account:
    - case 1: the diagonal index is on a diagonal that precedes the first maximum size diagonal (top-left area)
      - a second order equation is being used for retrieving the diagonal number: diag_nr^2 + diag_nr - 2 * diag_index =
   0
      - the higher root is extracted as decimal value (the lower root would be negative and thus meaningless): diag_nr =
   (-1 + sqrt(1 + 8 * diag_index)) / 2
      - the equation result is (usually) decimal so it should be approximated with an integer that would either be the
   floor or the ceiling of the equation root (usually the floor)
        - if the int ceiling value solved the equation precisely and was different from the floor then this would be the
   required result
        - otherwise the floor yields the requested diagonal number
      - the equation has been elaborated based on the fact that the starting index of a diagonal from the top-left part
   equals the total number of elements located on the previous diagonals
        - the total number of elements preceding the diagonal number diag_nr is diag_nr * (diag_nr + 1) / 2, e.g. for
   diagonal number 3 (indexes 6, 7, 8, 9): 3 * 4 / 2 = 6 preceding elements
        - the index number of the first diagonal element equals the total number of elements from previous diagonals:
   first index on diagonal 3 is 6
        - this results in the above mentioned equation
        - the equation can be generalized and used for the other indexes of the diagonal too, but in that case a decimal
   number is obtained (which by using the above mentioned floor/ceiling approximations yields the required diagonal
   number)
    - case 2: the diagonal index is on a maximum size diagonal (center area)
        - use the fact that the maximum size diagonals have equal size
          - there can be one or more maximum diagonals
          - there can be only maximum diagonals for line, column or element matrixes
        - also use the total elements count of the preceding top-left diagonals
    - case 3: the diagonal index is on a diagonal following the maximum size diagonals (bottom-right area)
        - use symmetry to the top-left part, namely determine which is the symmetric top-left diagonal index
        - obtain the symmetric top-left coordinates and then by applying symmetry again (this time on coordinates) the
   required bottom-right row and column number would be obtained
*/
static std::pair<MatrixPoint, std::optional<matrix_diff_t>> mapForwardWrappingDiagonalIndexToCoordinates(
    matrix_size_t nrOfMatrixRows, matrix_size_t nrOfMatrixColumns, std::optional<matrix_diff_t> diagonalIndex)
{
    std::pair<MatrixPoint, std::optional<matrix_diff_t>> result;

    if (nrOfMatrixRows > 0 && nrOfMatrixColumns > 0 && diagonalIndex.has_value())
    {
        auto& [coordinates, diagonalIndexToConvert]{result};
        auto& [rowNr, columnNr]{coordinates};

        const matrix_size_t c_NrOfRows{nrOfMatrixRows};
        const matrix_size_t c_NrOfColumns{nrOfMatrixColumns};
        const matrix_diff_t c_TotalElementsCount{static_cast<matrix_diff_t>(static_cast<matrix_diff_t>(c_NrOfRows) *
                                                                            static_cast<matrix_diff_t>(c_NrOfColumns))};
        const matrix_size_t c_MaxDiagonalSize{std::min(c_NrOfRows, c_NrOfColumns)};

        const matrix_diff_t c_FirstMaxDiagonalNr{static_cast<matrix_diff_t>(c_MaxDiagonalSize - 1)};
        const matrix_diff_t c_ElementsCountBeforeFirstMaxDiagonal{
            static_cast<matrix_diff_t>(c_FirstMaxDiagonalNr * (c_FirstMaxDiagonalNr + 1) / 2)};

        // for this calculation symmetry is used: diagonals following max size diagonals are symmetric to diagonals
        // before max size diagonals
        const matrix_diff_t c_ElementsCountIncludingMaxDiagonals{
            static_cast<matrix_diff_t>(c_TotalElementsCount - c_ElementsCountBeforeFirstMaxDiagonal)};

        diagonalIndexToConvert = std::clamp<matrix_diff_t>(*diagonalIndex, 0, c_TotalElementsCount - 1);

        if (diagonalIndexToConvert < c_ElementsCountBeforeFirstMaxDiagonal)
        {
            // case 1: index is in the top-left diagonals (before max diagonals)
            const double c_DecimalDiagonalNr{
                (std::sqrt(1.0 + 8.0 * static_cast<double>(*diagonalIndexToConvert)) - 1.0) / 2.0};
            const matrix_diff_t c_DiagonalNumberFloor{static_cast<matrix_diff_t>(std::floor(c_DecimalDiagonalNr))};
            const matrix_diff_t c_DiagonalNumberCeiling{static_cast<matrix_diff_t>(std::ceil(c_DecimalDiagonalNr))};

            /* Proving of the above mentioned equation for integer roots:
               - this verification is required in order to account for any rounding errors resulting in the calculation
               of c_DecimalDiagonalNr
               - more specifically a correction is required for the case when c_DecimalDiagonalNr should be precisely an
               integer according to the equation (e.g. 3), however due to a rounding error a decimal number slightly
               less then the required one (e.g. 2.999998) is obtained (which would yield 2 when using floor)
            */
            const matrix_diff_t c_DoubledCeilingIncremented{
                static_cast<matrix_diff_t>(2 * c_DiagonalNumberCeiling + 1)};
            const bool c_ShouldUseCeiling{c_DoubledCeilingIncremented * c_DoubledCeilingIncremented ==
                                          (8 * *diagonalIndexToConvert + 1)};

            const matrix_diff_t c_DiagonalNr{c_ShouldUseCeiling ? c_DiagonalNumberCeiling : c_DiagonalNumberFloor};
            const matrix_size_t c_DiagonalSize{static_cast<matrix_size_t>(c_DiagonalNr + 1)};
            const matrix_diff_t c_ElementsCountBeforeDiagonal{
                static_cast<matrix_diff_t>(c_DiagonalNr > 0 ? (c_DiagonalNr * (c_DiagonalNr + 1) / 2) : 0)};
            const matrix_size_t c_RelativeDiagonalIndex{
                static_cast<matrix_size_t>(*diagonalIndexToConvert - c_ElementsCountBeforeDiagonal)};
            rowNr = c_DiagonalSize - 1 - c_RelativeDiagonalIndex; // relative index should be between 0 and diagonal
                                                                  // size - 1, so no overflow risk
            columnNr = c_RelativeDiagonalIndex;
        }
        else if (diagonalIndexToConvert < c_ElementsCountIncludingMaxDiagonals)
        {
            // case 2: index is in the max size diagonals
            const matrix_diff_t c_DiagonalNr{static_cast<matrix_diff_t>(
                c_FirstMaxDiagonalNr + (*diagonalIndexToConvert - c_ElementsCountBeforeFirstMaxDiagonal) /
                                           static_cast<matrix_diff_t>(c_MaxDiagonalSize))};
            const matrix_size_t c_RelativeDiagonalIndex{static_cast<matrix_size_t>(
                static_cast<matrix_size_t>(*diagonalIndexToConvert - c_ElementsCountBeforeFirstMaxDiagonal) %
                c_MaxDiagonalSize)}; // index relative to containing diagonal
            const matrix_size_t c_RelativeMaxDiagonalNr{static_cast<matrix_size_t>(
                c_DiagonalNr - c_FirstMaxDiagonalNr)}; // max diagonal number relative to the number of max diagonals
            rowNr = c_NrOfRows <= c_NrOfColumns ? c_NrOfRows - 1 - c_RelativeDiagonalIndex
                                                : c_NrOfColumns + c_RelativeMaxDiagonalNr - 1 - c_RelativeDiagonalIndex;
            columnNr = c_NrOfRows <= c_NrOfColumns ? c_RelativeMaxDiagonalNr + c_RelativeDiagonalIndex
                                                   : c_RelativeDiagonalIndex;
        }
        else
        {
            // case 3: index is in the bottom-right diagonals (after the max diagonals)
            const matrix_diff_t c_SymmetricalDiagonalIndex{
                static_cast<matrix_diff_t>(c_TotalElementsCount - 1 - *diagonalIndexToConvert)};
            const auto c_SymmetricalResult{mapForwardWrappingDiagonalIndexToCoordinates(
                nrOfMatrixRows, nrOfMatrixColumns, c_SymmetricalDiagonalIndex)};
            const auto& [symmetricalCoordinates, _]{c_SymmetricalResult};
            const auto& [symmetricalRowNr, symmetricalColumnNr]{symmetricalCoordinates};
            rowNr = c_NrOfRows - 1 - *symmetricalRowNr;
            columnNr = c_NrOfColumns - 1 - *symmetricalColumnNr;
        }
    }

    return result;
}

/* Same as above but used for reverse wrapping diagonal iterators.

   The calculation is performed using the above function by keeping track of the symmetry properties of
   coordinates and indexes.
*/
static std::pair<MatrixPoint, std::optional<matrix_diff_t>> mapReverseWrappingDiagonalIndexToCoordinates(
    matrix_size_t nrOfMatrixRows, matrix_size_t nrOfMatrixColumns, std::optional<matrix_diff_t> diagonalIndex)
{
    std::pair<MatrixPoint, std::optional<matrix_diff_t>> result;

    if (nrOfMatrixRows > 0 && nrOfMatrixColumns > 0 && diagonalIndex.has_value())
    {
        auto& [coordinates, diagonalIndexToConvert]{result};
        auto& [rowNr, columnNr]{coordinates};

        const std::pair<MatrixPoint, std::optional<matrix_diff_t>> c_ForwardResult{
            mapForwardWrappingDiagonalIndexToCoordinates(nrOfMatrixRows, nrOfMatrixColumns, diagonalIndex)};

        // compute the row/column nr for a forward WDIterator using the given index; the resulting
        // symmetric coordinates are the ones of the reverse diagonal iterator (for the same index)
        rowNr = nrOfMatrixRows - 1 - *c_ForwardResult.first.first;
        columnNr = nrOfMatrixColumns - 1 - *c_ForwardResult.first.second;

        // index should stay the same when returned by the forward mapping function
        diagonalIndexToConvert = c_ForwardResult.second;
        assert(diagonalIndex == c_ForwardResult.second);
    }

    return result;
}

/* This function retrieves the diagonal index based on the provided coordinates (row and column number)
   - same considerations as for previous function regarding type-independent relationship between
   diagonal index and coordinates
   - similar to the previous function, for "empty matrixes" a null value is returned
*/
static std::pair<std::optional<matrix_diff_t>, MatrixPoint> mapCoordinatesToForwardWrappingDiagonalIndex(
    matrix_size_t nrOfMatrixRows, matrix_size_t nrOfMatrixColumns, MatrixPoint rowAndColumnNr)
{
    std::pair<std::optional<matrix_diff_t>, MatrixPoint> result;

    if (nrOfMatrixRows > 0 && nrOfMatrixColumns > 0 && rowAndColumnNr.first.has_value() &&
        rowAndColumnNr.second.has_value())
    {
        auto& [diagonalIndex, rowAndColumnNrToConvert]{result};
        auto& [rowNr, columnNr]{rowAndColumnNrToConvert};

        const matrix_size_t c_NrOfRows{nrOfMatrixRows};
        const matrix_size_t c_NrOfColumns{nrOfMatrixColumns};
        const matrix_diff_t c_TotalElementsCount{static_cast<matrix_diff_t>(static_cast<matrix_diff_t>(c_NrOfRows) *
                                                                            static_cast<matrix_diff_t>(c_NrOfColumns))};
        const matrix_diff_t c_NrOfDiagonals{static_cast<matrix_diff_t>(static_cast<matrix_diff_t>(c_NrOfRows) +
                                                                       static_cast<matrix_diff_t>(c_NrOfColumns) - 1)};
        const matrix_size_t c_MaxDiagonalSize{std::min(c_NrOfRows, c_NrOfColumns)};

        rowNr = std::clamp<matrix_size_t>(*rowAndColumnNr.first, 0, c_NrOfRows - 1);
        columnNr = std::clamp<matrix_size_t>(*rowAndColumnNr.second, 0, c_NrOfColumns - 1);

        const matrix_diff_t c_DiagonalNr{
            static_cast<matrix_diff_t>(static_cast<matrix_diff_t>(*rowNr) + static_cast<matrix_diff_t>(*columnNr))};
        const matrix_size_t c_RelativeDiagonalIndex{std::min<matrix_size_t>(c_NrOfRows - 1 - *rowNr, *columnNr)};
        const matrix_diff_t c_FirstMaxDiagonalNr{static_cast<matrix_diff_t>(c_MaxDiagonalSize - 1)};
        const matrix_diff_t c_NrOfMaxSizeDiagonals{
            static_cast<matrix_diff_t>(c_NrOfDiagonals - 2 * c_FirstMaxDiagonalNr)};
        const matrix_diff_t c_LastMaxDiagonalNr{
            static_cast<matrix_diff_t>(c_FirstMaxDiagonalNr + c_NrOfMaxSizeDiagonals - 1)};

        if (c_DiagonalNr < c_FirstMaxDiagonalNr)
        {
            const matrix_diff_t c_ElementsCountBeforeDiagonal{
                static_cast<matrix_diff_t>(c_DiagonalNr * (c_DiagonalNr + 1) / 2)};
            diagonalIndex = c_ElementsCountBeforeDiagonal + static_cast<matrix_diff_t>(c_RelativeDiagonalIndex);
        }
        else if (c_DiagonalNr <= c_LastMaxDiagonalNr)
        {
            const matrix_diff_t c_ElementsCountBeforeFirstMaxDiagonal{
                static_cast<matrix_diff_t>(c_FirstMaxDiagonalNr * (c_FirstMaxDiagonalNr + 1) / 2)};
            const matrix_diff_t c_ElementsCountOnPrecedingMaxDiagonals{static_cast<matrix_diff_t>(
                (c_DiagonalNr - c_FirstMaxDiagonalNr) * static_cast<matrix_diff_t>(c_MaxDiagonalSize))};
            diagonalIndex = c_ElementsCountBeforeFirstMaxDiagonal + c_ElementsCountOnPrecedingMaxDiagonals +
                            static_cast<matrix_diff_t>(c_RelativeDiagonalIndex);
        }
        else
        {
            const matrix_size_t c_SymmetricalRowNr{static_cast<matrix_size_t>(c_NrOfRows - 1 - *rowNr)};
            const matrix_size_t c_SymmetricalColumnNr{static_cast<matrix_size_t>(c_NrOfColumns - 1 - *columnNr)};
            const auto c_SymmetricalResult{mapCoordinatesToForwardWrappingDiagonalIndex(
                nrOfMatrixRows, nrOfMatrixColumns, {c_SymmetricalRowNr, c_SymmetricalColumnNr})};
            const auto& [symmetricalDiagonalIndex, _]{c_SymmetricalResult};
            diagonalIndex = c_TotalElementsCount - 1 - *symmetricalDiagonalIndex;
        }
    }

    return result;
}

/* Same as above but used for reverse wrapping diagonal iterators.

   The calculation is performed using the above function by keeping track of the symmetry properties of
   coordinates and indexes.
*/
static std::pair<std::optional<matrix_diff_t>, MatrixPoint> mapCoordinatesToReverseWrappingDiagonalIndex(
    matrix_size_t nrOfMatrixRows, matrix_size_t nrOfMatrixColumns, MatrixPoint rowAndColumnNr)
{
    std::pair<std::optional<matrix_diff_t>, MatrixPoint> result;

    if (nrOfMatrixRows > 0 && nrOfMatrixColumns > 0 && rowAndColumnNr.first.has_value() &&
        rowAndColumnNr.second.has_value())
    {
        const std::pair<std::optional<matrix_diff_t>, MatrixPoint> c_ForwardResult{
            mapCoordinatesToForwardWrappingDiagonalIndex(nrOfMatrixRows, nrOfMatrixColumns, rowAndColumnNr)};

        auto& [diagonalIndex, rowAndColumnNrToConvert]{result};
        auto& [rowNr, columnNr]{rowAndColumnNrToConvert};

        // compute the index for a forward WDIterator based on the given coordinates; the resulting
        // symmetric index is the one of the reverse diagonal iterator (for the same coordinates)
        diagonalIndex = static_cast<matrix_diff_t>(nrOfMatrixRows * nrOfMatrixColumns) - 1 - *c_ForwardResult.first;

        // coordinates should stay the same when returned by the forward mapping function
        rowNr = c_ForwardResult.second.first;
        columnNr = c_ForwardResult.second.second;
        assert(rowNr == rowAndColumnNr.first);
        assert(columnNr == rowAndColumnNr.second);
    }

    return result;
}

// clang-format off
#include <QTest>

#include "matrix.h"

using matrix_opt_size_t = std::optional<matrix_size_t>;
using Coordinates = std::optional<std::pair<matrix_size_t, matrix_size_t>>;

using CoordinatesMatrix = Matrix<Coordinates>;

using CoordinatesWDIter = CoordinatesMatrix::WDIterator;
using CoordinatesConstWDIter = CoordinatesMatrix::ConstWDIterator;
using CoordinatesReverseWDIter = CoordinatesMatrix::ReverseWDIterator;
using CoordinatesConstReverseWDIter = CoordinatesMatrix::ConstReverseWDIterator;

Q_DECLARE_METATYPE(CoordinatesWDIter)
Q_DECLARE_METATYPE(CoordinatesConstWDIter)
Q_DECLARE_METATYPE(CoordinatesReverseWDIter)
Q_DECLARE_METATYPE(CoordinatesConstReverseWDIter)
Q_DECLARE_METATYPE(matrix_opt_size_t)
Q_DECLARE_METATYPE(Coordinates)

/* Traversal tests are required for WDIterator classes only due to the
   more complex index <-> coordinates (row/column) mapping mechanism.

   They are slow running tests for which reason they had to be put in a separate class.
*/

class WDIteratorTraversalTests : public QObject
{
    Q_OBJECT

private slots:
    // test functions
    void testWDIteratorTraversal();
    void testConstWDIteratorTraversal();
    void testReverseWDIteratorTraversal();
    void testConstReverseWDIteratorTraversal();

    // test data
    void testWDIteratorTraversal_data();
    void testConstWDIteratorTraversal_data();
    void testReverseWDIteratorTraversal_data();
    void testConstReverseWDIteratorTraversal_data();

private:
    void _buildWDIteratorTraversalData();
};

void WDIteratorTraversalTests::testWDIteratorTraversal()
{
    QFETCH(matrix_size_t, nrOfRows);
    QFETCH(matrix_size_t, nrOfColumns);

    QVERIFY(nrOfRows > 0 && nrOfColumns > 0);

    CoordinatesMatrix coordinatesMatrix{{nrOfRows, nrOfColumns}, std::nullopt};
    matrix_diff_t traversedElementsCount{0};

    for (CoordinatesWDIter it{coordinatesMatrix.wdBegin()}; it != coordinatesMatrix.wdEnd(); ++it)
    {
        const std::optional<matrix_size_t> c_RowNr{it.getRowNr()};
        const std::optional<matrix_size_t> c_ColumnNr{it.getColumnNr()};

        QVERIFY(c_RowNr.has_value() && c_ColumnNr.has_value());

        *it = Coordinates{{*c_RowNr, *c_ColumnNr}};
        ++traversedElementsCount;
    }

    const matrix_diff_t c_MatrixElementsCount{static_cast<matrix_diff_t>(static_cast<matrix_diff_t>(nrOfRows) *
                                                                         static_cast<matrix_diff_t>(nrOfColumns))};
    QVERIFY(traversedElementsCount == c_MatrixElementsCount);

    for (matrix_size_t rowNr{0}; rowNr < nrOfRows; ++rowNr)
    {
        for (matrix_size_t columnNr{0}; columnNr < nrOfColumns; ++columnNr)
        {
            const Coordinates& c_Element{coordinatesMatrix.at(rowNr, columnNr)};

            QVERIFY(c_Element.has_value());
            QVERIFY(c_Element->first == rowNr);
            QVERIFY(c_Element->second == columnNr);
        }
    }
}

void WDIteratorTraversalTests::testConstWDIteratorTraversal()
{
    QFETCH(matrix_size_t, nrOfRows);
    QFETCH(matrix_size_t, nrOfColumns);

    QVERIFY(nrOfRows > 0 && nrOfColumns > 0);

    CoordinatesMatrix coordinatesMatrix{{nrOfRows, nrOfColumns}, std::nullopt};

    for (matrix_size_t rowNr{0}; rowNr < nrOfRows; ++rowNr)
    {
        for (matrix_size_t columnNr{0}; columnNr < nrOfColumns; ++columnNr)
        {
            coordinatesMatrix.at(rowNr, columnNr) = Coordinates{{rowNr, columnNr}};
        }
    }

    matrix_diff_t traversedElementsCount{0};

    for (CoordinatesConstWDIter it{coordinatesMatrix.constWdBegin()}; it != coordinatesMatrix.constWdEnd(); ++it)
    {
        const std::optional<matrix_size_t> c_RowNr{it.getRowNr()};
        const std::optional<matrix_size_t> c_ColumnNr{it.getColumnNr()};

        QVERIFY(c_RowNr.has_value() && c_ColumnNr.has_value());

        const Coordinates c_Element{*it};

        QVERIFY(c_Element.has_value());
        QVERIFY(c_Element->first == *c_RowNr && c_Element->second == *c_ColumnNr);

        ++traversedElementsCount;
    }

    const matrix_diff_t c_MatrixElementsCount{static_cast<matrix_diff_t>(static_cast<matrix_diff_t>(nrOfRows) *
                                                                         static_cast<matrix_diff_t>(nrOfColumns))};
    QVERIFY(traversedElementsCount == c_MatrixElementsCount);
}

void WDIteratorTraversalTests::testReverseWDIteratorTraversal()
{
    QFETCH(matrix_size_t, nrOfRows);
    QFETCH(matrix_size_t, nrOfColumns);

    QVERIFY(nrOfRows > 0 && nrOfColumns > 0);

    CoordinatesMatrix coordinatesMatrix{{nrOfRows, nrOfColumns}, std::nullopt};
    matrix_diff_t traversedElementsCount{0};

    for (CoordinatesReverseWDIter it{coordinatesMatrix.reverseWdBegin()}; it != coordinatesMatrix.reverseWdEnd(); ++it)
    {
        const std::optional<matrix_size_t> c_RowNr{it.getRowNr()};
        const std::optional<matrix_size_t> c_ColumnNr{it.getColumnNr()};

        QVERIFY(c_RowNr.has_value() && c_ColumnNr.has_value());

        *it = Coordinates{{*c_RowNr, *c_ColumnNr}};
        ++traversedElementsCount;
    }

    const matrix_diff_t c_MatrixElementsCount{static_cast<matrix_diff_t>(static_cast<matrix_diff_t>(nrOfRows) *
                                                                         static_cast<matrix_diff_t>(nrOfColumns))};
    QVERIFY(traversedElementsCount == c_MatrixElementsCount);

    for (matrix_size_t rowNr{0}; rowNr < nrOfRows; ++rowNr)
    {
        for (matrix_size_t columnNr{0}; columnNr < nrOfColumns; ++columnNr)
        {
            const Coordinates& c_Element{coordinatesMatrix.at(rowNr, columnNr)};

            QVERIFY(c_Element.has_value());
            QVERIFY(c_Element->first == rowNr);
            QVERIFY(c_Element->second == columnNr);
        }
    }
}

void WDIteratorTraversalTests::testConstReverseWDIteratorTraversal()
{
    QFETCH(matrix_size_t, nrOfRows);
    QFETCH(matrix_size_t, nrOfColumns);

    QVERIFY(nrOfRows > 0 && nrOfColumns > 0);

    CoordinatesMatrix coordinatesMatrix{{nrOfRows, nrOfColumns}, std::nullopt};

    for (matrix_size_t rowNr{0}; rowNr < nrOfRows; ++rowNr)
    {
        for (matrix_size_t columnNr{0}; columnNr < nrOfColumns; ++columnNr)
        {
            coordinatesMatrix.at(rowNr, columnNr) = Coordinates{{rowNr, columnNr}};
        }
    }

    matrix_diff_t traversedElementsCount{0};

    for (CoordinatesConstReverseWDIter it{coordinatesMatrix.constReverseWdBegin()}; it != coordinatesMatrix.constReverseWdEnd(); ++it)
    {
        const std::optional<matrix_size_t> c_RowNr{it.getRowNr()};
        const std::optional<matrix_size_t> c_ColumnNr{it.getColumnNr()};

        QVERIFY(c_RowNr.has_value() && c_ColumnNr.has_value());

        const Coordinates c_Element{*it};

        QVERIFY(c_Element.has_value());
        QVERIFY(c_Element->first == *c_RowNr && c_Element->second == *c_ColumnNr);

        ++traversedElementsCount;
    }

    const matrix_diff_t c_MatrixElementsCount{static_cast<matrix_diff_t>(static_cast<matrix_diff_t>(nrOfRows) *
                                                                         static_cast<matrix_diff_t>(nrOfColumns))};
    QVERIFY(traversedElementsCount == c_MatrixElementsCount);
}

void WDIteratorTraversalTests::testWDIteratorTraversal_data()
{
    _buildWDIteratorTraversalData();
}

void WDIteratorTraversalTests::testConstWDIteratorTraversal_data()
{
    _buildWDIteratorTraversalData();
}

void WDIteratorTraversalTests::testReverseWDIteratorTraversal_data()
{
    _buildWDIteratorTraversalData();
}

void WDIteratorTraversalTests::testConstReverseWDIteratorTraversal_data()
{
    _buildWDIteratorTraversalData();
}

void WDIteratorTraversalTests::_buildWDIteratorTraversalData()
{
    QTest::addColumn<matrix_size_t>("nrOfRows");
    QTest::addColumn<matrix_size_t>("nrOfColumns");

    QTest::newRow("1: large matrix") << matrix_size_t{100} << matrix_size_t{100};
    QTest::newRow("2: large matrix") << matrix_size_t{100} << matrix_size_t{101};
    QTest::newRow("3: large matrix") << matrix_size_t{101} << matrix_size_t{100};
    QTest::newRow("4: large matrix") << matrix_size_t{101} << matrix_size_t{101};
    QTest::newRow("5: large matrix") << matrix_size_t{150} << matrix_size_t{50};
    QTest::newRow("6: large matrix") << matrix_size_t{50} << matrix_size_t{150};
    QTest::newRow("7: large matrix") << matrix_size_t{1000} << matrix_size_t{10};
    QTest::newRow("8: large matrix") << matrix_size_t{10} << matrix_size_t{1000};
    QTest::newRow("9: large matrix") << matrix_size_t{5000} << matrix_size_t{2};
    QTest::newRow("10: large matrix") << matrix_size_t{2} << matrix_size_t{5000};
    QTest::newRow("11: large matrix") << matrix_size_t{10000} << matrix_size_t{1};
    QTest::newRow("12: large matrix") << matrix_size_t{1} << matrix_size_t{10000};
    QTest::newRow("13: extra-large matrix") << matrix_size_t{1000} << matrix_size_t{1000};
    QTest::newRow("14: extra-large matrix") << matrix_size_t{1000} << matrix_size_t{1001};
    QTest::newRow("15: extra-large matrix") << matrix_size_t{1001} << matrix_size_t{1000};
    QTest::newRow("16: extra-large matrix") << matrix_size_t{1001} << matrix_size_t{1001};
    QTest::newRow("17: extra-large matrix") << matrix_size_t{1500} << matrix_size_t{500};
    QTest::newRow("18: extra-large matrix") << matrix_size_t{500} << matrix_size_t{1500};
    QTest::newRow("19: extra-large matrix") << matrix_size_t{10000} << matrix_size_t{100};
    QTest::newRow("20: extra-large matrix") << matrix_size_t{100} << matrix_size_t{10000};
    QTest::newRow("21: extra-large matrix") << matrix_size_t{25000} << matrix_size_t{40};
    QTest::newRow("22: extra-large matrix") << matrix_size_t{40} << matrix_size_t{25000};
    QTest::newRow("23: extra-large matrix") << matrix_size_t{500000} << matrix_size_t{2};
    QTest::newRow("24: extra-large matrix") << matrix_size_t{2} << matrix_size_t{500000};
    QTest::newRow("25: extra-large matrix") << matrix_size_t{1000000} << matrix_size_t{1};
    QTest::newRow("26: extra-large matrix") << matrix_size_t{1} << matrix_size_t{1000000};
}

QTEST_APPLESS_MAIN(WDIteratorTraversalTests)

#include "tst_wditeratortraversaltests.moc"
// clang-format on

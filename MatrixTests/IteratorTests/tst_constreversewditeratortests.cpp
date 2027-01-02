// clang-format off
#include <QTest>

#include <string>

#include "matrix.h"

using matrix_opt_size_t = std::optional<matrix_size_t>;

using IntMatrix = Matrix<int>;
using StringMatrix = Matrix<std::string>;

using IntConstReverseWDIter = IntMatrix::ConstReverseWDIterator;
using StringConstReverseWDIter = StringMatrix::ConstReverseWDIterator;
using IntReverseWDIter = IntMatrix::ReverseWDIterator;

Q_DECLARE_METATYPE(IntConstReverseWDIter)
Q_DECLARE_METATYPE(StringConstReverseWDIter)
Q_DECLARE_METATYPE(IntReverseWDIter)
Q_DECLARE_METATYPE(matrix_opt_size_t)

/*
ConstReverseWDIterator vs. ConstReverseZIterator indexes for:
- 2x3 matrix:

    5 3 1                               5 4 3
    4 2 0                               2 1 0

- 4x3 matrix:

    11 9 6                              11 10 9
    10 7 3                               8 7  6
     8 4 1                               5 4  3
     5 2 0                               2 1  0

- 4x5 matrix:

    19 17 14 10 6                       19 18 17 16 15
    18 15 11  7 3                       14 13 12 11 10
    16 12  8  4 1                        9  8  7  6  5
    13  9  5  2 0                        4  3  2  1  0

- 9x8 matrix:

    71 69 66 62 57 51 44 36             71 70 69 68 67 66 65 64
    70 67 63 58 52 45 37 28             63 62 61 60 59 58 57 56
    68 64 59 53 46 38 29 21             55 54 53 52 51 50 49 48
    65 60 54 47 39 30 22 15             47 46 45 44 43 42 41 40
    61 55 48 40 31 23 16 10             39 38 37 36 35 34 33 32
    56 49 41 32 24 17 11  6             31 30 29 28 27 26 25 24
    50 42 33 25 18 12  7  3             23 22 21 20 19 18 17 16
    43 34 26 19 13  8  4  1             15 14 13 12 11 10  9  8
    35 27 20 14  9  5  2  0              7  6  5  4  3  2  1  0
*/

class ConstReverseWDIteratorTests : public QObject
{
    Q_OBJECT

private slots:
    // test functions
    void testIteratorCreation();
    void testIteratorCreationFromNonConstIterator();
    void testEmptyIterator();
    void testIteratorsAreEqual();
    void testIteratorEqualToItself();
    void testIteratorsAreNotEqual();
    void testLessThanOperator();
    void testLessThanOrEqualToOperator();
    void testGreaterThanOperator();
    void testGreaterThanOrEqualToOperator();
    void testPreIncrementOperator();
    void testPostIncrementOperator();
    void testCombinedIncrementOperators();
    void testPreDecrementOperator();
    void testPostDecrementOperator();
    void testCombinedDecrementOperators();
    void testOperatorPlus();
    void testOperatorMinus();
    void testOperatorPlusEqual();
    void testOperatorMinusEqual();
    void testDifferenceOperator();
    void testAsteriskOperator();
    void testAsteriskOperatorPlusEqual();
    void testArrowOperator();
    void testArrowOperatorPlusEqual();
    void testSquareBracketsOperator();
    void testStdCount();
    void testStdFind();
    void testStdFindWithIncrement();

    // test data
    void testIteratorCreation_data();
    void testIteratorCreationFromNonConstIterator_data();
    void testIteratorsAreEqual_data();
    void testIteratorEqualToItself_data();
    void testIteratorsAreNotEqual_data();
    void testLessThanOperator_data();
    void testLessThanOrEqualToOperator_data();
    void testGreaterThanOperator_data();
    void testGreaterThanOrEqualToOperator_data();
    void testPreIncrementOperator_data();
    void testPostIncrementOperator_data();
    void testPreDecrementOperator_data();
    void testPostDecrementOperator_data();
    void testOperatorPlus_data();
    void testOperatorMinus_data();
    void testOperatorPlusEqual_data();
    void testOperatorMinusEqual_data();
    void testDifferenceOperator_data();
    void testAsteriskOperator_data();
    void testArrowOperator_data();
    void testSquareBracketsOperator_data();
    void testStdCount_data();
    void testStdFind_data();

private:
    // test data helper methods
    void _buildLessThanOperatorTestingTable();
    void _buildLessThanOrEqualOperatorTestingTable();
    void _buildIncrementOperatorTestingTable();
    void _buildDecrementOperatorTestingTable();
    void _buildOperatorPlusTestingTable();

    IntMatrix m_PrimaryIntMatrix;
    IntMatrix m_SecondaryIntMatrix;
    StringMatrix m_PrimaryStringMatrix;
    StringMatrix m_SecondaryStringMatrix;

    IntConstReverseWDIter m_PrimaryIntIterator;
    IntConstReverseWDIter m_SecondaryIntIterator;
    StringConstReverseWDIter m_StringIterator;
};

void ConstReverseWDIteratorTests::testIteratorCreation()
{
    QFETCH(IntConstReverseWDIter, iterator);
    QFETCH(IntConstReverseWDIter, beginIterator);
    QFETCH(matrix_opt_size_t, expectedRowNr);
    QFETCH(matrix_opt_size_t, expectedColumnNr);
    QFETCH(matrix_diff_t, expectedDistance);

    const auto&[c_RowNr, c_ColumnNr]{iterator.getCoordinates()};

    QVERIFY2(c_RowNr == expectedRowNr &&
             c_ColumnNr == expectedColumnNr,
             "The iterator has not been correctly created!");

    QVERIFY(std::distance(beginIterator, iterator) == expectedDistance);
}

void ConstReverseWDIteratorTests::testIteratorCreationFromNonConstIterator()
{
    QFETCH(IntReverseWDIter, iterator);
    QFETCH(IntConstReverseWDIter, beginConstIterator);
    QFETCH(matrix_opt_size_t, expectedRowNr);
    QFETCH(matrix_opt_size_t, expectedColumnNr);
    QFETCH(matrix_diff_t, expectedDistance);

    IntConstReverseWDIter constIterator{iterator};
    const auto&[c_RowNr, c_ColumnNr]{constIterator.getCoordinates()};

    QVERIFY2(c_RowNr == expectedRowNr &&
             c_ColumnNr == expectedColumnNr,
             "The iterator has not been correctly created!");

    QVERIFY(std::distance(beginConstIterator, constIterator) == expectedDistance);
}

void ConstReverseWDIteratorTests::testEmptyIterator()
{
    IntConstReverseWDIter emptyIt;
    const auto&[c_RowNr, c_ColumnNr]{emptyIt.getCoordinates()};

    QVERIFY2(!c_RowNr.has_value() &&
             !c_ColumnNr.has_value(),
             "The iterator has not been correctly created!");

    QVERIFY(std::distance(emptyIt, emptyIt) == 0);

    IntConstReverseWDIter anotherEmptyIt;

    QVERIFY(std::distance(emptyIt, anotherEmptyIt) == 0);
}

void ConstReverseWDIteratorTests::testIteratorsAreEqual()
{
    QFETCH(IntConstReverseWDIter, firstIterator);
    QFETCH(IntConstReverseWDIter, secondIterator);

    QVERIFY2(firstIterator == secondIterator && !(firstIterator != secondIterator), "The iterators should be equal!");
}

void ConstReverseWDIteratorTests::testIteratorEqualToItself()
{
    QFETCH(IntConstReverseWDIter, iterator);

    m_PrimaryIntIterator = iterator;

    QVERIFY2(m_PrimaryIntIterator == m_PrimaryIntIterator &&
             !(m_PrimaryIntIterator != m_PrimaryIntIterator) &&
             m_PrimaryIntIterator <= m_PrimaryIntIterator &&
             !(m_PrimaryIntIterator > m_PrimaryIntIterator) &&
             m_PrimaryIntIterator >= m_PrimaryIntIterator &&
             !(m_PrimaryIntIterator < m_PrimaryIntIterator),
             "The iterator should be equal to itself!");
}

void ConstReverseWDIteratorTests::testIteratorsAreNotEqual()
{
    QFETCH(IntConstReverseWDIter, firstIterator);
    QFETCH(IntConstReverseWDIter, secondIterator);

    QVERIFY2(firstIterator != secondIterator && !(firstIterator == secondIterator), "The iterators should not be equal!");
}

void ConstReverseWDIteratorTests::testLessThanOperator()
{
    QFETCH(IntConstReverseWDIter, firstIterator);
    QFETCH(IntConstReverseWDIter, secondIterator);

    QVERIFY2(firstIterator < secondIterator && !(firstIterator >= secondIterator), "The first iterator should be less than the second one!");
}

void ConstReverseWDIteratorTests::testLessThanOrEqualToOperator()
{
    QFETCH(IntConstReverseWDIter, firstIterator);
    QFETCH(IntConstReverseWDIter, secondIterator);

    QVERIFY2(firstIterator <= secondIterator && !(firstIterator > secondIterator), "The first iterator should be less than or equal to the second one!");
}

void ConstReverseWDIteratorTests::testGreaterThanOperator()
{
    QFETCH(IntConstReverseWDIter, firstIterator);
    QFETCH(IntConstReverseWDIter, secondIterator);

    QVERIFY2(secondIterator > firstIterator && !(secondIterator <= firstIterator), "The second iterator should be greater than the first one!");
}

void ConstReverseWDIteratorTests::testGreaterThanOrEqualToOperator()
{
    QFETCH(IntConstReverseWDIter, firstIterator);
    QFETCH(IntConstReverseWDIter, secondIterator);

    QVERIFY2(secondIterator >= firstIterator && !(secondIterator < firstIterator), "The second iterator should be greater than or equal to the first one!");
}

void ConstReverseWDIteratorTests::testPreIncrementOperator()
{
    QFETCH(IntConstReverseWDIter, inputIterator);
    QFETCH(IntConstReverseWDIter, expectedIterator);

    m_PrimaryIntIterator = inputIterator;
    ++m_PrimaryIntIterator;

    QVERIFY2(m_PrimaryIntIterator == expectedIterator,
             "The pre-increment operator does not work correctly, the resulting iterator doesn't point to the right element!");
}

void ConstReverseWDIteratorTests::testPostIncrementOperator()
{
    QFETCH(IntConstReverseWDIter, inputIterator);
    QFETCH(IntConstReverseWDIter, expectedIterator);

    m_PrimaryIntIterator = inputIterator;
    m_PrimaryIntIterator++;

    QVERIFY2(m_PrimaryIntIterator == expectedIterator,
             "The post-increment operator does not work correctly, the resulting iterator doesn't point to the right element!");
}

void ConstReverseWDIteratorTests::testCombinedIncrementOperators()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};

    m_PrimaryIntIterator = m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3);
    m_SecondaryIntIterator = ++(++m_PrimaryIntIterator);
    QVERIFY2(m_PrimaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) && m_SecondaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1),
             "The pre-increment operator does not work correctly, the resulting iterator doesn't point to the right element!");

    m_PrimaryIntIterator = m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3);
    m_SecondaryIntIterator = (m_PrimaryIntIterator++)++;
    QVERIFY2(m_PrimaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(7, 2) && m_SecondaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3),
             "The post-increment operator does not work correctly, the resulting iterator doesn't point to the right element!");

    m_PrimaryIntIterator = m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3);
    m_SecondaryIntIterator = (++m_PrimaryIntIterator)++;
    QVERIFY2(m_PrimaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) && m_SecondaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(7, 2),
             "The pre- and post-increment operators do not work correctly, the resulting iterator doesn't point to the right element!");

    m_PrimaryIntIterator = m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3);
    m_SecondaryIntIterator = ++(m_PrimaryIntIterator++);
    QVERIFY2(m_PrimaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(7, 2) && m_SecondaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(7, 2),
             "The pre- and post-increment operators do not work correctly, the resulting iterator doesn't point to the right element!");
}

void ConstReverseWDIteratorTests::testPreDecrementOperator()
{
    QFETCH(IntConstReverseWDIter, inputIterator);
    QFETCH(IntConstReverseWDIter, expectedIterator);

    m_PrimaryIntIterator = inputIterator;
    --m_PrimaryIntIterator;

    QVERIFY2(m_PrimaryIntIterator == expectedIterator,
             "The pre-decrement operator does not work correctly, the resulting iterator doesn't point to the right element!");
}

void ConstReverseWDIteratorTests::testPostDecrementOperator()
{
    QFETCH(IntConstReverseWDIter, inputIterator);
    QFETCH(IntConstReverseWDIter, expectedIterator);

    m_PrimaryIntIterator = inputIterator;
    m_PrimaryIntIterator--;

    QVERIFY2(m_PrimaryIntIterator == expectedIterator,
             "The post-decrement operator does not work correctly, the resulting iterator doesn't point to the right element!");
}

void ConstReverseWDIteratorTests::testCombinedDecrementOperators()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};

    m_PrimaryIntIterator = m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1);
    m_SecondaryIntIterator = --(--m_PrimaryIntIterator);
    QVERIFY2(m_PrimaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3) && m_SecondaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3),
             "The pre-decrement operator does not work correctly, the resulting iterator doesn't point to the right element!");

    m_PrimaryIntIterator = m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1);
    m_SecondaryIntIterator = (m_PrimaryIntIterator--)--;
    QVERIFY2(m_PrimaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(7, 2) && m_SecondaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1),
             "The post-decrement operator does not work correctly, the resulting iterator doesn't point to the right element!");

    m_PrimaryIntIterator = m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1);
    m_SecondaryIntIterator = (--m_PrimaryIntIterator)--;
    QVERIFY2(m_PrimaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3) && m_SecondaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(7, 2),
             "The pre- and post-decrement operators do not work correctly, the resulting iterator doesn't point to the right element!");

    m_PrimaryIntIterator = m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1);
    m_SecondaryIntIterator = --(m_PrimaryIntIterator--);
    QVERIFY2(m_PrimaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(7, 2) && m_SecondaryIntIterator == m_PrimaryIntMatrix.getConstReverseWDIterator(7, 2),
             "The pre- and post-decrement operators do not work correctly, the resulting iterator doesn't point to the right element!");
}

void ConstReverseWDIteratorTests::testOperatorPlus()
{
    QFETCH(IntConstReverseWDIter, iterator);
    QFETCH(matrix_diff_t, scalarValue);
    QFETCH(IntConstReverseWDIter, expectedIterator);

    QVERIFY2(iterator + scalarValue == expectedIterator, "Operator + does not work correctly, the resulting iterator does not point to the right element!");
}

void ConstReverseWDIteratorTests::testOperatorMinus()
{
    QFETCH(IntConstReverseWDIter, iterator);
    QFETCH(matrix_diff_t, scalarValue);
    QFETCH(IntConstReverseWDIter, expectedIterator);

    scalarValue = -scalarValue;

    QVERIFY2(iterator - scalarValue == expectedIterator, "Operator - does not work correctly, the resulting iterator does not point to the right element!");
}

void ConstReverseWDIteratorTests::testOperatorPlusEqual()
{
    QFETCH(IntConstReverseWDIter, iterator);
    QFETCH(matrix_diff_t, scalarValue);
    QFETCH(IntConstReverseWDIter, expectedIterator);

    iterator += scalarValue;

    QVERIFY2(iterator == expectedIterator, "Operator += does not work correctly, the resulting iterator does not point to the right element!");
}

void ConstReverseWDIteratorTests::testOperatorMinusEqual()
{
    QFETCH(IntConstReverseWDIter, iterator);
    QFETCH(matrix_diff_t, scalarValue);
    QFETCH(IntConstReverseWDIter, expectedIterator);

    scalarValue = -scalarValue;
    iterator -= scalarValue;

    QVERIFY2(iterator == expectedIterator, "Operator -= does not work correctly, the resulting iterator does not point to the right element!");
}

void ConstReverseWDIteratorTests::testDifferenceOperator()
{
    QFETCH(IntConstReverseWDIter, firstIterator);
    QFETCH(IntConstReverseWDIter, secondIterator);
    QFETCH(matrix_diff_t, expectedDifference);

    QVERIFY2(secondIterator - firstIterator == expectedDifference,
             "The difference operator does not work correctly, difference between iterators is not the expected one!");
}

void ConstReverseWDIteratorTests::testAsteriskOperator()
{
    QFETCH(IntConstReverseWDIter, iterator);
    QFETCH(int, expectedValue);

    QVERIFY2(*iterator == expectedValue, "The asterisk operator does not work correctly when reading the value!");
}

void ConstReverseWDIteratorTests::testAsteriskOperatorPlusEqual()
{
    m_PrimaryIntMatrix = {2, 3, {1, 2, -3, 4, -5, 6}};
    m_PrimaryIntIterator = m_PrimaryIntMatrix.constReverseWdBegin();
    m_PrimaryIntMatrix.at(1, 1) = 10;
    m_PrimaryIntIterator += 2;

    QVERIFY(*m_PrimaryIntIterator == 10);

    // test with row/column capacity offset
    m_PrimaryIntMatrix = {2, 3, {1, 2, -3, 4, -5, 6}};
    m_PrimaryIntMatrix.reserve(4, 5);
    m_PrimaryIntIterator = m_PrimaryIntMatrix.constReverseWdBegin();
    m_PrimaryIntMatrix.at(1, 1) = 10;
    m_PrimaryIntIterator += 2;

    QVERIFY(*m_PrimaryIntIterator == 10);

    // test with row capacity offset
    m_PrimaryIntMatrix = {2, 3, {1, 2, -3, 4, -5, 6}};
    m_PrimaryIntMatrix.reserve(4, 3);
    m_PrimaryIntIterator = m_PrimaryIntMatrix.constReverseWdBegin();
    m_PrimaryIntMatrix.at(1, 1) = 10;
    m_PrimaryIntIterator += 2;

    QVERIFY(*m_PrimaryIntIterator == 10);

    // test with column capacity offset
    m_PrimaryIntMatrix = {2, 3, {1, 2, -3, 4, -5, 6}};
    m_PrimaryIntMatrix.reserve(2, 5);
    m_PrimaryIntIterator = m_PrimaryIntMatrix.constReverseWdBegin();
    m_PrimaryIntMatrix.at(1, 1) = 10;
    m_PrimaryIntIterator += 2;

    QVERIFY(*m_PrimaryIntIterator == 10);
}

void ConstReverseWDIteratorTests::testArrowOperator()
{
    QFETCH(StringConstReverseWDIter, iterator);
    QFETCH(int, expectedValue);

    QVERIFY2(iterator->size() == static_cast<size_t>(expectedValue), "The arrow operator does not work correctly when reading the value!");
}

void ConstReverseWDIteratorTests::testArrowOperatorPlusEqual()
{
    m_PrimaryStringMatrix = {2, 3, {"abc", "defed", "ghi", "jkl", "mnop", "qr"}};
    m_StringIterator = m_PrimaryStringMatrix.constReverseWdBegin();
    m_PrimaryStringMatrix.at(1, 1) = "abcdefghi";
    m_StringIterator += 2;

    QVERIFY(m_StringIterator->size() == 9);

    // test with row/column capacity offset
    m_PrimaryStringMatrix = {2, 3, {"abc", "defed", "ghi", "jkl", "mnop", "qr"}};
    m_PrimaryStringMatrix.reserve(4, 5);
    m_StringIterator = m_PrimaryStringMatrix.constReverseWdBegin();
    m_PrimaryStringMatrix.at(1, 1) = "abcdefghi";
    m_StringIterator += 2;

    QVERIFY(m_StringIterator->size() == 9);

    // test with row capacity offset
    m_PrimaryStringMatrix = {2, 3, {"abc", "defed", "ghi", "jkl", "mnop", "qr"}};
    m_PrimaryStringMatrix.reserve(4, 3);
    m_StringIterator = m_PrimaryStringMatrix.constReverseWdBegin();
    m_PrimaryStringMatrix.at(1, 1) = "abcdefghi";
    m_StringIterator += 2;

    QVERIFY(m_StringIterator->size() == 9);

    // test with column capacity offset
    m_PrimaryStringMatrix = {2, 3, {"abc", "defed", "ghi", "jkl", "mnop", "qr"}};
    m_PrimaryStringMatrix.reserve(2, 5);
    m_StringIterator = m_PrimaryStringMatrix.constReverseWdBegin();
    m_PrimaryStringMatrix.at(1, 1) = "abcdefghi";
    m_StringIterator += 2;

    QVERIFY(m_StringIterator->size() == 9);
}

void ConstReverseWDIteratorTests::testSquareBracketsOperator()
{
    QFETCH(IntConstReverseWDIter, iterator);
    QFETCH(matrix_diff_t, index);
    QFETCH(int, expectedValue);

    QVERIFY2(iterator[index] == expectedValue,
             "The dereference square brackets operator doesn't work correctly when reading the value from the given index!");
}

void ConstReverseWDIteratorTests::testStdCount()
{
    QFETCH(IntConstReverseWDIter, leftIterator);
    QFETCH(IntConstReverseWDIter, rightIterator);
    QFETCH(int, countedValue);
    QFETCH(matrix_diff_t, expectedCount);

    QVERIFY2(std::count(leftIterator, rightIterator, countedValue) == expectedCount, "The std::count algorithm does not return the expected value!");
}

void ConstReverseWDIteratorTests::testStdFind()
{
    QFETCH(IntConstReverseWDIter, leftIterator);
    QFETCH(IntConstReverseWDIter, rightIterator);
    QFETCH(int, searchedValue);
    QFETCH(IntConstReverseWDIter, expectedIterator);

    m_PrimaryIntIterator = std::find(leftIterator, rightIterator, searchedValue);
    QVERIFY2(m_PrimaryIntIterator == expectedIterator, "The std::find algorithm does not return the expected iterator!");
}

void ConstReverseWDIteratorTests::testStdFindWithIncrement()
{
    m_PrimaryIntMatrix = {4, 5, {
                              -1, 3,  5,  1, 8,
                               1, 4,  0,  2, 7,
                               1, 8, -2, -7, 9,
                               9, 2,  9,  2, 8
                          }};

    m_PrimaryIntIterator = std::find(m_PrimaryIntMatrix.constReverseWdBegin(), m_PrimaryIntMatrix.constReverseWdEnd(), 4);

    ++m_PrimaryIntIterator;

    QVERIFY2(*m_PrimaryIntIterator == 1, "The iterator doesn't work correctly with std::find, incorrect next element returned!");
    QVERIFY2(std::find(m_PrimaryIntMatrix.constReverseWdBegin(), m_PrimaryIntMatrix.constReverseWdEnd(), 10) == m_PrimaryIntMatrix.constReverseWdEnd(),
             "The iterator doesn't work correctly with std::find, a non existing value has been found in the matrix!");
}

void ConstReverseWDIteratorTests::testIteratorCreation_data()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};
    m_SecondaryIntMatrix.clear();

    QTest::addColumn<IntConstReverseWDIter>("iterator");
    QTest::addColumn<IntConstReverseWDIter>("beginIterator");
    QTest::addColumn<matrix_opt_size_t>("expectedRowNr");
    QTest::addColumn<matrix_opt_size_t>("expectedColumnNr");
    QTest::addColumn<matrix_diff_t>("expectedDistance");

    QTest::newRow("1: begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{8u} << matrix_opt_size_t{7u} << matrix_diff_t{0};
    QTest::newRow("2: end iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{} << matrix_opt_size_t{} << matrix_diff_t{72};
    QTest::newRow("3: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{0u} << matrix_opt_size_t{0u} << matrix_diff_t{71};
    QTest::newRow("4: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{1u} << matrix_opt_size_t{0u} << matrix_diff_t{70};
    QTest::newRow("5: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 1) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{2u} << matrix_opt_size_t{1u} << matrix_diff_t{64};
    QTest::newRow("6: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(5, 0) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{5u} << matrix_opt_size_t{0u} << matrix_diff_t{56};
    QTest::newRow("7: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 3) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{4u} << matrix_opt_size_t{3u} << matrix_diff_t{40};
    QTest::newRow("8: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(5, 3) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{5u} << matrix_opt_size_t{3u} << matrix_diff_t{32};
    QTest::newRow("9: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{8u} << matrix_opt_size_t{1u} << matrix_diff_t{27};
    QTest::newRow("10: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 6) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{4u} << matrix_opt_size_t{6u} << matrix_diff_t{16};
    QTest::newRow("11: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 5) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{7u} << matrix_opt_size_t{5u} << matrix_diff_t{8};
    QTest::newRow("12: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{7u} << matrix_opt_size_t{7u} << matrix_diff_t{1};
    QTest::newRow("13: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 7) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{8u} << matrix_opt_size_t{7u} << matrix_diff_t{0};
    QTest::newRow("14: begin iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{} << matrix_opt_size_t{} << matrix_diff_t{0};
    QTest::newRow("15: end iterator") << m_SecondaryIntMatrix.constReverseWdEnd() << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{} << matrix_opt_size_t{} << matrix_diff_t{0};
}

void ConstReverseWDIteratorTests::testIteratorCreationFromNonConstIterator_data()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};
    m_SecondaryIntMatrix.clear();

    QTest::addColumn<IntReverseWDIter>("iterator");
    QTest::addColumn<IntConstReverseWDIter>("beginConstIterator");
    QTest::addColumn<matrix_opt_size_t>("expectedRowNr");
    QTest::addColumn<matrix_opt_size_t>("expectedColumnNr");
    QTest::addColumn<matrix_diff_t>("expectedDistance");

    QTest::newRow("1: begin iterator") << m_PrimaryIntMatrix.reverseWdBegin() << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{8u} << matrix_opt_size_t{7u} << matrix_diff_t{0};
    QTest::newRow("2: end iterator") << m_PrimaryIntMatrix.reverseWdEnd() << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{} << matrix_opt_size_t{} << matrix_diff_t{72};
    QTest::newRow("3: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(0, 0) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{0u} << matrix_opt_size_t{0u} << matrix_diff_t{71};
    QTest::newRow("4: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(1, 0) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{1u} << matrix_opt_size_t{0u} << matrix_diff_t{70};
    QTest::newRow("5: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(2, 1) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{2u} << matrix_opt_size_t{1u} << matrix_diff_t{64};
    QTest::newRow("6: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(5, 0) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{5u} << matrix_opt_size_t{0u} << matrix_diff_t{56};
    QTest::newRow("7: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(4, 3) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{4u} << matrix_opt_size_t{3u} << matrix_diff_t{40};
    QTest::newRow("8: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(5, 3) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{5u} << matrix_opt_size_t{3u} << matrix_diff_t{32};
    QTest::newRow("9: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(8, 1) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{8u} << matrix_opt_size_t{1u} << matrix_diff_t{27};
    QTest::newRow("10: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(4, 6) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{4u} << matrix_opt_size_t{6u} << matrix_diff_t{16};
    QTest::newRow("11: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(7, 5) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{7u} << matrix_opt_size_t{5u} << matrix_diff_t{8};
    QTest::newRow("12: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(7, 7) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{7u} << matrix_opt_size_t{7u} << matrix_diff_t{1};
    QTest::newRow("13: random iterator") << m_PrimaryIntMatrix.getReverseWDIterator(8, 7) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{8u} << matrix_opt_size_t{7u} << matrix_diff_t{0};
    QTest::newRow("14: begin iterator") << m_SecondaryIntMatrix.reverseWdBegin() << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{} << matrix_opt_size_t{} << matrix_diff_t{0};
    QTest::newRow("15: end iterator") << m_SecondaryIntMatrix.reverseWdEnd() << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_opt_size_t{} << matrix_opt_size_t{} << matrix_diff_t{0};
}

void ConstReverseWDIteratorTests::testIteratorsAreEqual_data()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};
    m_SecondaryIntMatrix.clear();

    QTest::addColumn<IntConstReverseWDIter>("firstIterator");
    QTest::addColumn<IntConstReverseWDIter>("secondIterator");

    QTest::newRow("1: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("2: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("3: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2);
    QTest::newRow("4: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 1);
    QTest::newRow("5: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 4) << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 4);
    QTest::newRow("6: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1);
    QTest::newRow("7: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 5) << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 5);
    QTest::newRow("8: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 7);
    QTest::newRow("9: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(6, 6) << m_PrimaryIntMatrix.getConstReverseWDIterator(6, 6);
    QTest::newRow("10: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("11: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 7);
    QTest::newRow("12: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 7);
    QTest::newRow("13: end iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("14: begin iterator, end iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << m_SecondaryIntMatrix.constReverseWdEnd();
}

void ConstReverseWDIteratorTests::testIteratorEqualToItself_data()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};

    QTest::addColumn<IntConstReverseWDIter>("iterator");

    QTest::newRow("1: end iterator")  << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("2: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("3: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("4: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1);
    QTest::newRow("5: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("6: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 7);
    QTest::newRow("7: begin iterator")  << m_PrimaryIntMatrix.constReverseWdBegin();
}

void ConstReverseWDIteratorTests::testIteratorsAreNotEqual_data()
{
    _buildLessThanOperatorTestingTable();
}

void ConstReverseWDIteratorTests::testLessThanOperator_data()
{
    _buildLessThanOperatorTestingTable();
}

void ConstReverseWDIteratorTests::testLessThanOrEqualToOperator_data()
{
    _buildLessThanOrEqualOperatorTestingTable();
}

void ConstReverseWDIteratorTests::testGreaterThanOperator_data()
{
    _buildLessThanOperatorTestingTable();
}

void ConstReverseWDIteratorTests::testGreaterThanOrEqualToOperator_data()
{
    _buildLessThanOrEqualOperatorTestingTable();
}

void ConstReverseWDIteratorTests::testPreIncrementOperator_data()
{
    _buildIncrementOperatorTestingTable();
}

void ConstReverseWDIteratorTests::testPostIncrementOperator_data()
{
    _buildIncrementOperatorTestingTable();
}

void ConstReverseWDIteratorTests::testPreDecrementOperator_data()
{
    _buildDecrementOperatorTestingTable();
}

void ConstReverseWDIteratorTests::testPostDecrementOperator_data()
{
    _buildDecrementOperatorTestingTable();
}

void ConstReverseWDIteratorTests::testOperatorPlus_data()
{
    _buildOperatorPlusTestingTable();
}

void ConstReverseWDIteratorTests::testOperatorMinus_data()
{
    _buildOperatorPlusTestingTable();
}

void ConstReverseWDIteratorTests::testOperatorPlusEqual_data()
{
    _buildOperatorPlusTestingTable();
}

void ConstReverseWDIteratorTests::testOperatorMinusEqual_data()
{
    _buildOperatorPlusTestingTable();
}

void ConstReverseWDIteratorTests::testDifferenceOperator_data()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};
    m_SecondaryIntMatrix.clear();

    QTest::addColumn<IntConstReverseWDIter>("firstIterator");
    QTest::addColumn<IntConstReverseWDIter>("secondIterator");
    QTest::addColumn<matrix_diff_t>("expectedDifference");

    QTest::newRow("1: begin iterator, begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{0};
    QTest::newRow("2: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{-1};
    QTest::newRow("3: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{-27};
    QTest::newRow("4: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{-70};
    QTest::newRow("5: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{-71};
    QTest::newRow("6: end iterator, begin iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{-72};
    QTest::newRow("7: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{1};
    QTest::newRow("8: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{0};
    QTest::newRow("9: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{-26};
    QTest::newRow("10: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{-69};
    QTest::newRow("11: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{-70};
    QTest::newRow("12: end iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{-71};
    QTest::newRow("13: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{27};
    QTest::newRow("14: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{26};
    QTest::newRow("15: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{0};
    QTest::newRow("16: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{-43};
    QTest::newRow("17: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{-44};
    QTest::newRow("18: end iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{-45};
    QTest::newRow("19: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{70};
    QTest::newRow("20: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{69};
    QTest::newRow("21: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{43};
    QTest::newRow("22: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{0};
    QTest::newRow("23: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-1};
    QTest::newRow("24: end iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-2};
    QTest::newRow("25: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{71};
    QTest::newRow("26: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{70};
    QTest::newRow("27: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{44};
    QTest::newRow("28: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{1};
    QTest::newRow("29: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{0};
    QTest::newRow("30: end iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-1};
    QTest::newRow("31: begin iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{72};
    QTest::newRow("32: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{71};
    QTest::newRow("33: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{45};
    QTest::newRow("34: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{2};
    QTest::newRow("35: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{1};
    QTest::newRow("36: end iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{0};
    QTest::newRow("37: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 4) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{14};
    QTest::newRow("38: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 4) << matrix_diff_t{-14};
    QTest::newRow("39: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 6) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{-2};
    QTest::newRow("40: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 6) << matrix_diff_t{2};
    QTest::newRow("41: begin iterator, end iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << m_SecondaryIntMatrix.constReverseWdEnd() << matrix_diff_t{0};
    QTest::newRow("42: end iterator, begin iterator") << m_SecondaryIntMatrix.constReverseWdEnd() << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_diff_t{0};
    QTest::newRow("43: begin iterator, begin iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_diff_t{0};
    QTest::newRow("44: end iterator, end iterator") << m_SecondaryIntMatrix.constReverseWdEnd() << m_SecondaryIntMatrix.constReverseWdEnd() << matrix_diff_t{0};
    QTest::newRow("45: empty iterator, empty iterator") << IntConstReverseWDIter{} << IntConstReverseWDIter{} << matrix_diff_t{0};
}

void ConstReverseWDIteratorTests::testAsteriskOperator_data()
{
    m_PrimaryIntMatrix = {4, 3, {1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12}};

    QTest::addColumn<IntConstReverseWDIter>("iterator");
    QTest::addColumn<int>("expectedValue");

    QTest::newRow("1: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << 1;
    QTest::newRow("2: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << -4;
    QTest::newRow("3: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 2) << 3;
    QTest::newRow("4: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 2) << 9;
    QTest::newRow("5: begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << -12;

    // test with row/column capacity offset
    m_SecondaryIntMatrix = m_PrimaryIntMatrix;
    m_SecondaryIntMatrix.reserve(6, 5);

    QTest::newRow("6: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 0) << 1;
    QTest::newRow("7: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(1, 0) << -4;
    QTest::newRow("8: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 2) << 3;
    QTest::newRow("9: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(2, 2) << 9;
    QTest::newRow("10: begin iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << -12;
}

void ConstReverseWDIteratorTests::testArrowOperator_data()
{
    m_PrimaryStringMatrix = {4, 3, {"abc", "ba", "abcd", "jihgfedcba", "a", "gfedcba", "abcde", "ihgfedcba", "abcdefgh", "", "abcdefghijk", "fedcba"}};

    QTest::addColumn<StringConstReverseWDIter>("iterator");
    QTest::addColumn<int>("expectedValue");

    QTest::newRow("1: random iterator") << m_PrimaryStringMatrix.getConstReverseWDIterator(0, 0) << 3;
    QTest::newRow("2: random iterator") << m_PrimaryStringMatrix.getConstReverseWDIterator(1, 0) << 10;
    QTest::newRow("3: random iterator") << m_PrimaryStringMatrix.getConstReverseWDIterator(0, 2) << 4;
    QTest::newRow("4: random iterator") << m_PrimaryStringMatrix.getConstReverseWDIterator(2, 2) << 8;
    QTest::newRow("5: begin iterator") << m_PrimaryStringMatrix.constReverseWdBegin() << 6;

    // test with row capacity offset
    m_SecondaryStringMatrix = m_PrimaryStringMatrix;
    m_SecondaryStringMatrix.reserve(6, 3);

    QTest::newRow("6: random iterator") << m_SecondaryStringMatrix.getConstReverseWDIterator(0, 0) << 3;
    QTest::newRow("7: random iterator") << m_SecondaryStringMatrix.getConstReverseWDIterator(1, 0) << 10;
    QTest::newRow("8: random iterator") << m_SecondaryStringMatrix.getConstReverseWDIterator(0, 2) << 4;
    QTest::newRow("9: random iterator") << m_SecondaryStringMatrix.getConstReverseWDIterator(2, 2) << 8;
    QTest::newRow("10: begin iterator") << m_SecondaryStringMatrix.constReverseWdBegin() << 6;
}

void ConstReverseWDIteratorTests::testSquareBracketsOperator_data()
{
    m_PrimaryIntMatrix = {4, 3, {1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12}};

    QTest::addColumn<IntConstReverseWDIter>("iterator");
    QTest::addColumn<matrix_diff_t>("index");
    QTest::addColumn<int>("expectedValue");

    QTest::newRow("1: begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{11} << 1;
    QTest::newRow("2: begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{10} << -4;
    QTest::newRow("3: begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{6} << 3;
    QTest::newRow("4: begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{1} << 9;
    QTest::newRow("5: begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{0} << -12;
    QTest::newRow("6: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 2) << matrix_diff_t{10} << 1;
    QTest::newRow("7: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 2) << matrix_diff_t{9} << -4;
    QTest::newRow("8: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 2) << matrix_diff_t{5} << 3;
    QTest::newRow("9: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 2) << matrix_diff_t{0} << 9;
    QTest::newRow("10: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 2) << matrix_diff_t{-1} << -12;
    QTest::newRow("11: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 2) << matrix_diff_t{5} << 1;
    QTest::newRow("12: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 2) << matrix_diff_t{4} << -4;
    QTest::newRow("13: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 2) << matrix_diff_t{0} << 3;
    QTest::newRow("14: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 2) << matrix_diff_t{-5} << 9;
    QTest::newRow("15: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 2) << matrix_diff_t{-6} << -12;
    QTest::newRow("16: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{1} << 1;
    QTest::newRow("17: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{0} << -4;
    QTest::newRow("18: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-4} << 3;
    QTest::newRow("19: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-9} << 9;
    QTest::newRow("20: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-10} << -12;
    QTest::newRow("21: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{0} << 1;
    QTest::newRow("22: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-1} << -4;
    QTest::newRow("23: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-5} << 3;
    QTest::newRow("24: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-10} << 9;
    QTest::newRow("25: random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-11} << -12;

    // test with column capacity offset
    m_SecondaryIntMatrix = m_PrimaryIntMatrix;
    m_SecondaryIntMatrix.reserve(4, 5);

    QTest::newRow("26: begin iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_diff_t{11} << 1;
    QTest::newRow("27: begin iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_diff_t{10} << -4;
    QTest::newRow("28: begin iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_diff_t{6} << 3;
    QTest::newRow("29: begin iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_diff_t{1} << 9;
    QTest::newRow("30: begin iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_diff_t{0} << -12;
    QTest::newRow("31: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(2, 2) << matrix_diff_t{10} << 1;
    QTest::newRow("32: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(2, 2) << matrix_diff_t{9} << -4;
    QTest::newRow("33: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(2, 2) << matrix_diff_t{5} << 3;
    QTest::newRow("34: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(2, 2) << matrix_diff_t{0} << 9;
    QTest::newRow("35: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(2, 2) << matrix_diff_t{-1} << -12;
    QTest::newRow("36: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 2) << matrix_diff_t{5} << 1;
    QTest::newRow("37: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 2) << matrix_diff_t{4} << -4;
    QTest::newRow("38: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 2) << matrix_diff_t{0} << 3;
    QTest::newRow("39: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 2) << matrix_diff_t{-5} << 9;
    QTest::newRow("40: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 2) << matrix_diff_t{-6} << -12;
    QTest::newRow("41: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{1} << 1;
    QTest::newRow("42: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{0} << -4;
    QTest::newRow("43: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-4} << 3;
    QTest::newRow("44: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-9} << 9;
    QTest::newRow("45: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-10} << -12;
    QTest::newRow("46: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{0} << 1;
    QTest::newRow("47: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-1} << -4;
    QTest::newRow("48: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-5} << 3;
    QTest::newRow("49: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-10} << 9;
    QTest::newRow("50: random iterator") << m_SecondaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-11} << -12;
}

void ConstReverseWDIteratorTests::testStdCount_data()
{
    m_PrimaryIntMatrix = {4, 5, {
                              -1, 3,  5,  1, 8,
                               1, 4,  0,  2, 7,
                               1, 8, -2, -7, 9,
                               9, 2,  9,  2, 8
                          }};

    QTest::addColumn<IntConstReverseWDIter>("leftIterator");
    QTest::addColumn<IntConstReverseWDIter>("rightIterator");
    QTest::addColumn<int>("countedValue");
    QTest::addColumn<matrix_diff_t>("expectedCount");

    QTest::newRow("1: begin iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.constReverseWdEnd() << 2 << matrix_diff_t{3};
    QTest::newRow("2: begin iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.constReverseWdEnd() << -5 << matrix_diff_t{0};
    QTest::newRow("3: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 0) << 1 << matrix_diff_t{1};
    QTest::newRow("4: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 1) << 1 << matrix_diff_t{2};
    QTest::newRow("5: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 0) << 1 << matrix_diff_t{1};
    QTest::newRow("6: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 1) << 1 << matrix_diff_t{2};
    QTest::newRow("7: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 4) << 2 << matrix_diff_t{1};
    QTest::newRow("8: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 4) << m_PrimaryIntMatrix.constReverseWdEnd() << 2 << matrix_diff_t{2};
    QTest::newRow("9: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 3) << 2 << matrix_diff_t{1};
    QTest::newRow("10: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 3) << m_PrimaryIntMatrix.constReverseWdEnd() << 2 << matrix_diff_t{2};
    QTest::newRow("11: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 5 << matrix_diff_t{1};
    QTest::newRow("12: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 2) << m_PrimaryIntMatrix.constReverseWdEnd() << 8 << matrix_diff_t{2};
    QTest::newRow("13: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 2) << 9 << matrix_diff_t{1};
    QTest::newRow("14: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << 9 << matrix_diff_t{2};
    QTest::newRow("15: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << m_PrimaryIntMatrix.constReverseWdEnd() << 1 << matrix_diff_t{2};
    QTest::newRow("16: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 1 << matrix_diff_t{1};
    QTest::newRow("17: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 2) << m_PrimaryIntMatrix.constReverseWdEnd() << 1 << matrix_diff_t{3};
    QTest::newRow("18: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 2) << 1 << matrix_diff_t{0};
}

void ConstReverseWDIteratorTests::testStdFind_data()
{
    m_PrimaryIntMatrix = {4, 5, {
                              -1, 3,  5,  6, 8,
                               1, 4,  0,  2, 7,
                               1, 8, -2, -7, 9,
                               9, 2,  9,  2, 11
                          }};

    QTest::addColumn<IntConstReverseWDIter>("leftIterator");
    QTest::addColumn<IntConstReverseWDIter>("rightIterator");
    QTest::addColumn<int>("searchedValue");
    QTest::addColumn<IntConstReverseWDIter>("expectedIterator");

    QTest::newRow("1: begin iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.constReverseWdEnd() << 5 << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 2);
    QTest::newRow("2: begin iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.constReverseWdEnd() << 10 << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("3: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 6 << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3);
    QTest::newRow("4: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 5 << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 2);
    QTest::newRow("5: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 8 << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 1);
    QTest::newRow("6: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << -1 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1);
    QTest::newRow("7: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 1 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1);
    QTest::newRow("8: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 10 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1);
    QTest::newRow("9: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.constReverseWdEnd() << 6 << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3);
    QTest::newRow("10: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.constReverseWdEnd() << -1 << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("11: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.constReverseWdEnd() << 3 << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 1);
    QTest::newRow("12: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.constReverseWdEnd() << -2 << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("13: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 3) << m_PrimaryIntMatrix.constReverseWdEnd() << 10 << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("14: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 11 << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("15: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 5 << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 2);
    QTest::newRow("16: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 0 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2);
    QTest::newRow("17: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 1 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1);
    QTest::newRow("18: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1) << 10 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1);
    QTest::newRow("19: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << 7 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4);
    QTest::newRow("20: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << -7 << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 3);
    QTest::newRow("21: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << -2 << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 2);
    QTest::newRow("22: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << -1 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2);
    QTest::newRow("23: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << 11 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2);
    QTest::newRow("24: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << 10 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2);
    QTest::newRow("25: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << m_PrimaryIntMatrix.constReverseWdEnd() << 0 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2);
    QTest::newRow("26: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << m_PrimaryIntMatrix.constReverseWdEnd() << -1 << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("27: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << m_PrimaryIntMatrix.constReverseWdEnd() << 4 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1);
    QTest::newRow("28: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << m_PrimaryIntMatrix.constReverseWdEnd() << 11 << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("29: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 2) << m_PrimaryIntMatrix.constReverseWdEnd() << 10 << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("30: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << 11 << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("31: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << 2 << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 3);
    QTest::newRow("32: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << 9 << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 4);
    QTest::newRow("33: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << 0 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4);
    QTest::newRow("34: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4) << 10 << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 4);
}

void ConstReverseWDIteratorTests::_buildLessThanOperatorTestingTable()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};

    QTest::addColumn<IntConstReverseWDIter>("firstIterator");
    QTest::addColumn<IntConstReverseWDIter>("secondIterator");

    QTest::newRow("1: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("2: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 6);
    QTest::newRow("3: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 6) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 6);
    QTest::newRow("4: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 6) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("5: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("6: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.constReverseWdEnd();
}

void ConstReverseWDIteratorTests::_buildLessThanOrEqualOperatorTestingTable()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};
    m_SecondaryIntMatrix.clear();

    QTest::addColumn<IntConstReverseWDIter>("firstIterator");
    QTest::addColumn<IntConstReverseWDIter>("secondIterator");

    QTest::newRow("1: begin iterator, begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("2: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("3: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("4: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 6);
    QTest::newRow("5: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 6) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 6);
    QTest::newRow("6: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 6) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 6);
    QTest::newRow("7: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 6) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 6);
    QTest::newRow("8: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 6) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("9: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("10: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("11: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("12: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("13: end iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("14: begin iterator, end iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << m_SecondaryIntMatrix.constReverseWdEnd();
    QTest::newRow("15: end iterator, begin iterator") << m_SecondaryIntMatrix.constReverseWdEnd() << m_SecondaryIntMatrix.constReverseWdBegin();
}

void ConstReverseWDIteratorTests::_buildIncrementOperatorTestingTable()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};

    QTest::addColumn<IntConstReverseWDIter>("inputIterator");
    QTest::addColumn<IntConstReverseWDIter>("expectedIterator");

    QTest::newRow("1: begin iterator, random iterator")  << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("2: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 6);
    QTest::newRow("3: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 5) << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 4);
    QTest::newRow("4: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 4) << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 3);
    QTest::newRow("5: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(5, 2);
    QTest::newRow("6: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(5, 2) << m_PrimaryIntMatrix.getConstReverseWDIterator(6, 1);
    QTest::newRow("7: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 6) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 5);
    QTest::newRow("8: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("9: random iterator, end iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("10: end iterator, end iterator")  << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.constReverseWdEnd();
}

void ConstReverseWDIteratorTests::_buildDecrementOperatorTestingTable()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};

    QTest::addColumn<IntConstReverseWDIter>("inputIterator");
    QTest::addColumn<IntConstReverseWDIter>("expectedIterator");

    QTest::newRow("1: end iterator, random iterator")  << m_PrimaryIntMatrix.constReverseWdEnd() << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("2: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("3: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 5) << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 6);
    QTest::newRow("4: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(6, 1) << m_PrimaryIntMatrix.getConstReverseWDIterator(5, 2);
    QTest::newRow("5: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(5, 2) << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 3);
    QTest::newRow("6: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 3) << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 4);
    QTest::newRow("7: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(3, 4) << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 5);
    QTest::newRow("8: random iterator, random iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 6) << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("9: random iterator, begin iterator")  << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("10: begin iterator, begin iterator")  << m_PrimaryIntMatrix.constReverseWdBegin() << m_PrimaryIntMatrix.constReverseWdBegin();
}

void ConstReverseWDIteratorTests::_buildOperatorPlusTestingTable()
{
    m_PrimaryIntMatrix = {{9, 8}, -5};
    m_SecondaryIntMatrix.clear();

    QTest::addColumn<IntConstReverseWDIter>("iterator");
    QTest::addColumn<matrix_diff_t>("scalarValue");
    QTest::addColumn<IntConstReverseWDIter>("expectedIterator");

    QTest::newRow("1: end iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{3} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("2: end iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{1} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("3: end iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{0} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("4: end iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{-1} << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("5: end iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{-2} << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("6: end iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{-5} << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1);
    QTest::newRow("7: end iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{-11} << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 0);
    QTest::newRow("8: end iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{-71} << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("9: end iterator, begin iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{-72} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("10: end iterator, begin iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{-73} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("11: end iterator, begin iterator") << m_PrimaryIntMatrix.constReverseWdEnd() << matrix_diff_t{-75} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("12: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{4} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("13: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{2} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("14: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{1} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("15: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{0} << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("16: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-1} << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("17: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-4} << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1);
    QTest::newRow("18: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-10} << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 0);
    QTest::newRow("19: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-70} << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("20: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-71} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("21: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-72} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("22: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0) << matrix_diff_t{-74} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("23: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{5} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("24: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{3} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("25: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{2} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("26: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{1} << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("27: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{0} << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("28: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-3} << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 1);
    QTest::newRow("29: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-9} << m_PrimaryIntMatrix.getConstReverseWDIterator(4, 0);
    QTest::newRow("30: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-69} << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("31: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-70} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("32: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-71} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("33: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0) << matrix_diff_t{-73} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("34: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{48} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("35: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{46} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("36: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{45} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("37: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{44} << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("38: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{43} << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("39: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{6} << m_PrimaryIntMatrix.getConstReverseWDIterator(6, 2);
    QTest::newRow("40: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{2} << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 6);
    QTest::newRow("41: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{0} << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1);
    QTest::newRow("42: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{-2} << m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3);
    QTest::newRow("43: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{-6} << m_PrimaryIntMatrix.getConstReverseWDIterator(2, 7);
    QTest::newRow("44: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{-26} << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("45: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{-27} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("46: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{-28} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("47: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(8, 1) << matrix_diff_t{-30} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("48: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{74} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("49: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{72} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("50: random iterator, end iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{71} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("51: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{70} << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("52: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{69} << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("53: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{24} << m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3);
    QTest::newRow("54: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{3} << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 6);
    QTest::newRow("55: random iterator, random iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{0} << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("56: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{-1} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("57: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{-2} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("58: random iterator, begin iterator") << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7) << matrix_diff_t{-4} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("59: begin iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{75} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("60: begin iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{73} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("61: begin iterator, end iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{72} << m_PrimaryIntMatrix.constReverseWdEnd();
    QTest::newRow("62: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{71} << m_PrimaryIntMatrix.getConstReverseWDIterator(0, 0);
    QTest::newRow("63: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{70} << m_PrimaryIntMatrix.getConstReverseWDIterator(1, 0);
    QTest::newRow("64: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{25} << m_PrimaryIntMatrix.getConstReverseWDIterator(6, 3);
    QTest::newRow("65: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{4} << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 6);
    QTest::newRow("66: begin iterator, random iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{1} << m_PrimaryIntMatrix.getConstReverseWDIterator(7, 7);
    QTest::newRow("67: begin iterator, begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{0} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("68: begin iterator, begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{-1} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("69: begin iterator, begin iterator") << m_PrimaryIntMatrix.constReverseWdBegin() << matrix_diff_t{-3} << m_PrimaryIntMatrix.constReverseWdBegin();
    QTest::newRow("70: begin iterator, end iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_diff_t{-1} << m_SecondaryIntMatrix.constReverseWdEnd();
    QTest::newRow("71: begin iterator, end iterator") << m_SecondaryIntMatrix.constReverseWdBegin() << matrix_diff_t{1} << m_SecondaryIntMatrix.constReverseWdEnd();
    QTest::newRow("72: end iterator, end iterator") << m_SecondaryIntMatrix.constReverseWdEnd() << matrix_diff_t{0} << m_SecondaryIntMatrix.constReverseWdEnd();
    QTest::newRow("73: end iterator, end iterator") << m_SecondaryIntMatrix.constReverseWdEnd() << matrix_diff_t{1} << m_SecondaryIntMatrix.constReverseWdEnd();
    QTest::newRow("74: end iterator, end iterator") << m_SecondaryIntMatrix.constReverseWdEnd() << matrix_diff_t{-1} << m_SecondaryIntMatrix.constReverseWdEnd();
    QTest::newRow("75: empty iterator, empty iterator") << IntConstReverseWDIter{} << matrix_diff_t{-1} << IntConstReverseWDIter{};
    QTest::newRow("76: empty iterator, empty iterator") << IntConstReverseWDIter{} << matrix_diff_t{1} << IntConstReverseWDIter{};
}

QTEST_APPLESS_MAIN(ConstReverseWDIteratorTests)

#include "tst_constreversewditeratortests.moc"
// clang-format on

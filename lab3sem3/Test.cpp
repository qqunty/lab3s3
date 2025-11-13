#include "Test.h"
#include "TestSortedSequence.h"
#include "TestAlphabeticalIndex.h"

void Test::allTests()
{
	testSortedSequence();
	testAlphabeticalIndex();
}
void Test::testSortedSequence()
{
	TestSortedSequence testSortedSequence;
	testSortedSequence.allTests();
}
void Test::testAlphabeticalIndex()
{
	TestAlphabeticalIndex testAlphabeticalIndex;
	testAlphabeticalIndex.allTests();
}
#include "AlphabeticalIndex.h"
#include "TestAlphabeticalIndex.h"
#include "SortedSequence.h"

#include <cassert>
#include <string>

void TestAlphabeticalIndex::allTests()
{
	simpleTest();
}
void TestAlphabeticalIndex::simpleTest()
{
	std::string testString = "I love you so much when you see in this window at the morning in my heart you fell strong";
	int sizeOfPage = 10;
	SortedSequence<Key_Value> result = AlphabeticalIndex(testString, sizeOfPage);
	assert(result.get(0).getKey() == "I");
	assert(result.get(0).getValue() == 1);
	assert(result.get(1).getKey() == "at");
	assert(result.get(1).getValue() == 7);
	assert(result.get(2).getKey() == "fell");
	assert(result.get(2).getValue() == 12);
	assert(result.get(3).getKey() == "heart");
	assert(result.get(3).getValue() == 11);
	assert(result.get(4).getKey() == "in");
	assert(result.get(4).getValue() == 5);
	assert(result.get(5).getKey() == "in");
	assert(result.get(5).getValue() == 9);
	assert(result.get(6).getKey() == "love");
	assert(result.get(6).getValue() == 2);
	assert(result.get(7).getKey() == "much");
	assert(result.get(7).getValue() == 3);
	assert(result.get(8).getKey() == "morning");
	assert(result.get(8).getValue() == 9);
	assert(result.get(9).getKey() == "my");
	assert(result.get(9).getValue() == 10);
	assert(result.get(10).getKey() == "so");
	assert(result.get(10).getValue() == 3);
	assert(result.get(11).getKey() == "see");
	assert(result.get(11).getValue() == 5);
	assert(result.get(12).getKey() == "strong");
	assert(result.get(12).getValue() == 13);
	assert(result.get(13).getKey() == "this");
	assert(result.get(13).getValue() == 6);
	assert(result.get(14).getKey() == "the");
	assert(result.get(14).getValue() == 8);
	assert(result.get(15).getKey() == "when");
	assert(result.get(15).getValue() == 4);
	assert(result.get(16).getKey() == "window");
	assert(result.get(16).getValue() == 7);
	assert(result.get(17).getKey() == "you");
	assert(result.get(17).getValue() == 2);
	assert(result.get(18).getKey() == "you");
	assert(result.get(18).getValue() == 4);
	assert(result.get(19).getKey() == "you");
	assert(result.get(19).getValue() == 11);
}

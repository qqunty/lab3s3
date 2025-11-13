#include "SortedSequence.h"
#include "DynamicArray.h"

#include <string>
#include <sstream>

int defineLimitOfPage(int numberOfPage, int limitOfFirstPage, int limitOfTenthPage, int sizeOfList)
{
    if (numberOfPage == 1) numberOfPage = limitOfFirstPage;
    else if (numberOfPage % 10 == 0) numberOfPage = limitOfTenthPage;
    else numberOfPage = sizeOfList;
    return numberOfPage;
}
SortedSequence<Key_Value> AlphabeticalIndex(std::string input, int sizeOfList)
{
    int limitOfFirstPage = sizeOfList / 2;
    int limitOfTenthPage = (3 / 4) * sizeOfList;
    DynamicArray<std::string> words;
    std::istringstream iss(input);
    std::string word;
    while (iss >> word)
    {
        words.append(word);
    }
    SortedSequence<Key_Value> alphabeticalIndex;
    int currentPage = 1;
    int limitOfPage = limitOfFirstPage;
    int indexInThisPage = 0;
    std::string result = "";
    for (int i = 0; i < words.getSize(); i++)
    {
        if (indexInThisPage + words.get(i).length() + 1 <= limitOfPage)
        {
            indexInThisPage += words.get(i).length()+ 1;
            alphabeticalIndex.add(words.get(i), currentPage);
        }
        else if (indexInThisPage + words.get(i).length() <= limitOfPage)
        {
            currentPage += 1;
            limitOfPage = defineLimitOfPage(currentPage, limitOfFirstPage, limitOfTenthPage, sizeOfList);
            indexInThisPage = words.get(i).length();
            alphabeticalIndex.add(words.get(i), currentPage);
        }
        else if (indexInThisPage + words.get(i).length() > limitOfPage)
        {
            currentPage += 1;
            indexInThisPage = words.get(i).length();
            limitOfPage = defineLimitOfPage(currentPage, limitOfFirstPage, limitOfTenthPage, sizeOfList);
            alphabeticalIndex.add(words.get(i), currentPage);
        }
    }
    return alphabeticalIndex;}
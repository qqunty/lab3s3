#pragma once
#include "DynamicArray.h"

#include <string>
#include <stdexcept>

struct Key_Value
{
    std::string key;
    int value;
    //std::string key;  // слово
    //int value;        // номер страницы
    int insertionIndex;  // индекс вставки
    Key_Value& operator =(const Key_Value& other)
    {
        if (this != &other)
        {
            this->key = other.key;
            this->value = other.value;
        }
        return *this;
    }
    std::string getKey()
    {
        return key;
    }
    int getValue()
    {
        return value;
    }
};

template <typename T> class SortedSequence
{
private:
    DynamicArray<Key_Value>* sequence;
public:
    SortedSequence()
    {
        this->sequence = new DynamicArray<Key_Value>;
    }

    int getValueByKey(const std::string& key) const {
        for (int i = 0; i < sequence->getSize(); ++i) {
            if (sequence->get(i).key == key) {
                return sequence->get(i).value;
            }
        }
        return -1;
    }

    int getLength() const {
        return sequence->getSize();
    }

    int getIsEmpty() const {
        return sequence->getSize() == 0;
    }

    Key_Value get(int index) const {
        if (index < 0 || index >= sequence->getSize())
            throw std::out_of_range("Index is out of range\n");
        return sequence->get(index);
    }

    T getFirst() const {
        return sequence->get(0);
    }

    T getLast() const {
        return sequence->get(sequence->getSize() - 1);
    }

    int indexOfKey(std::string key) const {
        for (int i = 0; i < sequence->getSize(); i++) {
            if (sequence->get(i).getKey() == key) {
                return i;
            }
        }
        return -1;
    }

    int indexOfValue(int value) const {
        for (int i = 0; i < sequence->getSize(); i++) {
            if (sequence->get(i).getValue() == value) {
                return i;
            }
        }
        return -1;
    }

    SortedSequence<Key_Value> getSubsequence(int startIndex, int endIndex) const {
        SortedSequence<Key_Value> newSequence;
        for (int i = startIndex; i <= endIndex; i++) {
            newSequence.add(this->get(i).getKey(), this->get(i).getValue());
        }
        return newSequence;
    }

    /*void add(const std::string& key, const int& value){
        Key_Value newElement{};
        newElement.key = key;
        newElement.value = value;
        int index = this->getLength();
        for (int i = 0; i < this->getLength(); ++i){
            const std::string& existingKey = this->get(i).key;
            if (key < existingKey){
                index = i;
                break;
            }
        }
        sequence->resize(this->getLength() + 1);
        for (int i = this->getLength() - 1; i > index; --i){
            sequence->set(i, sequence->get(i - 1));
        }
        sequence->set(index, newElement);
    }*/
    void add(const std::string& key, const int& value) {
        Key_Value newElement{};
        newElement.key = key;
        newElement.value = value;

        // Просто добавляем новый элемент в конец
        sequence->resize(this->getLength() + 1);
        sequence->set(this->getLength() - 1, newElement);
    }


    DynamicArray<std::string> getKeys()
    {
        DynamicArray<std::string> result;
        for (int i = 0; i < sequence->getSize(); i++)
        {
            result.append(sequence->get(i).key);
        }
        return result;
    }
    DynamicArray<int> getValues()
    {
        DynamicArray<int> result;
        for (int i = 0; i < sequence->getSize(); i++)
        {
            result.append(sequence->get(i).value);
        }
        return result;
    }
};
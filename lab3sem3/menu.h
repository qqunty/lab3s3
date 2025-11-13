#ifndef SEM3_LAB3_MASTER_MENU_H
#define SEM3_LAB3_MASTER_MENU_H

#include <windows.h>
#include <vector>
#include <string>
#include <sstream>
#include <set>
#include <algorithm>
#include <iostream>
#include "SortedSequence.h"
#include "DynamicArray.h"
#include <commdlg.h>
#include <fstream>

// Глобальные переменные
HWND hInput, hPageSize, hOutput, hSearchInput, hSearchButton, hNextButton, hPrevButton;
SortedSequence<Key_Value> pageIndex; // Переименование переменной
int currentPage = 1;
int pageSize;
bool pageSizeInWords = true;

// Прототипы функций
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void UpdateOutput(HWND hwnd);
SortedSequence<Key_Value> AlphabeticalIndex(const std::string& input, int sizeOfPage, bool pageSizeInWords);

void RunApplication(HINSTANCE hInstance, int nCmdShow) {
    const char CLASS_NAME[] = "WinAPIApp";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
            0,
            CLASS_NAME,
            "Text Pagination",
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
            NULL, NULL, hInstance, NULL);

    if (hwnd == NULL) return;

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            CreateWindow("BUTTON", "Load File", WS_VISIBLE | WS_CHILD, 10, 500, 100, 30, hwnd, (HMENU)7, NULL, NULL);

            CreateWindow("STATIC", "Input Text:", WS_VISIBLE | WS_CHILD, 10, 10, 100, 20, hwnd, NULL, NULL, NULL);
            hInput = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE, 120, 10, 650, 100, hwnd, NULL, NULL, NULL);

            CreateWindow("STATIC", "Page Size:", WS_VISIBLE | WS_CHILD, 10, 120, 100, 20, hwnd, NULL, NULL, NULL);
            hPageSize = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 120, 120, 100, 20, hwnd, NULL, NULL, NULL);

            CreateWindow("BUTTON", "By Words", WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON | WS_GROUP, 240, 120, 100, 20, hwnd, (HMENU)1, NULL, NULL);
            CreateWindow("BUTTON", "By Characters", WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON, 350, 120, 120, 20, hwnd, (HMENU)2, NULL, NULL);

            CreateWindow("BUTTON", "Generate Index", WS_VISIBLE | WS_CHILD, 480, 120, 120, 30, hwnd, (HMENU)3, NULL, NULL);

            hOutput = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL,
                                   10, 160, 760, 300, hwnd, NULL, NULL, NULL);
            //hInput = CreateWindow("EDIT","",WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL,
             //       120,10,650,100,hwnd,NULL,NULL,NULL);


            CreateWindow("STATIC", "Search Word:", WS_VISIBLE | WS_CHILD, 10, 470, 100, 20, hwnd, NULL, NULL, NULL);
            hSearchInput = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 120, 470, 200, 20, hwnd, NULL, NULL, NULL);

            hSearchButton = CreateWindow("BUTTON", "Search", WS_VISIBLE | WS_CHILD, 330, 470, 100, 30, hwnd, (HMENU)4, NULL, NULL);

            hPrevButton = CreateWindow("BUTTON", "Previous Page", WS_VISIBLE | WS_CHILD, 450, 470, 120, 30, hwnd, (HMENU)5, NULL, NULL);
            hNextButton = CreateWindow("BUTTON", "Next Page", WS_VISIBLE | WS_CHILD, 580, 470, 120, 30, hwnd, (HMENU)6, NULL, NULL);

            CheckRadioButton(hwnd, 1, 2, 1); // Default: By Words
            break;
        }

        case WM_COMMAND: {
            switch (LOWORD(wParam)) {
                case 1:
                    pageSizeInWords = true;
                    break;
                case 2:
                    pageSizeInWords = false;
                    break;
                case 3: { // Generate Index
                    char inputText[1024], pageSizeStr[10];
                    GetWindowText(hInput, inputText, 1024);
                    GetWindowText(hPageSize, pageSizeStr, 10);

                    // Проверяем, введён ли размер страницы
                    if (strlen(pageSizeStr) == 0 || atoi(pageSizeStr) <= 0) {
                        // Если нет, выводим сообщение "No content available"
                        SetWindowText(hOutput, "No content available.");
                        return -1;
                    }

                    // Если размер страницы введён, продолжаем обработку
                    std::string input = inputText;
                    pageSize = atoi(pageSizeStr);

                    pageIndex = AlphabeticalIndex(input, pageSize, pageSizeInWords); // Используем обновленное имя
                    currentPage = 1;
                    UpdateOutput(hwnd);
                    break;
                }

                case 4: {
                    char searchWord[100];
                    GetWindowText(hSearchInput, searchWord, 100);

                    std::string wordToFind = searchWord;
                    std::set<int> uniquePages;

                    for (int i = 0; i < pageIndex.getLength(); ++i) {
                        if (pageIndex.get(i).key == wordToFind) {
                            uniquePages.insert(pageIndex.get(i).value);
                        }
                    }

                    std::string result;
                    if (!uniquePages.empty()) {
                        result = "Found on pages: ";
                        for (int page : uniquePages) {
                            result += std::to_string(page) + " ";
                        }
                    } else {
                        result = "Word not found.";
                    }

                    MessageBox(hwnd, result.c_str(), "Search Result", MB_OK);
                    break;
                }
                case 5:
                    if (currentPage > 1) {
                        currentPage--;
                        UpdateOutput(hwnd);
                    }
                    break;
                case 6:
                    currentPage++;
                    UpdateOutput(hwnd);
                    break;

                case 7: { // Load File
                    OPENFILENAME ofn;
                    char fileName[MAX_PATH] = "";

                    ZeroMemory(&ofn, sizeof(ofn));
                    ofn.lStructSize = sizeof(ofn);
                    ofn.hwndOwner = hwnd;
                    ofn.lpstrFilter = "Text Files\0*.TXT\0All Files\0*.*\0";
                    ofn.lpstrFile = fileName;
                    ofn.nMaxFile = MAX_PATH;
                    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
                    ofn.lpstrDefExt = "txt";

                    if (GetOpenFileName(&ofn)) {
                        std::ifstream file(fileName);
                        if (file.is_open()) {
                            std::stringstream buffer;
                            buffer << file.rdbuf(); // Считываем содержимое файла
                            file.close();

                            // Устанавливаем текст из файла в поле hInput
                            SetWindowText(hInput, buffer.str().c_str());
                        } else {
                            MessageBox(hwnd, "Failed to open file.", "Error", MB_OK | MB_ICONERROR);
                        }
                    }
                    break;
                }

            }
            break;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

void UpdateOutput(HWND hwnd) {
    std::string output;
    bool hasContent = false;

    // Проверяем, есть ли содержимое на текущей странице
    for (int i = 0; i < pageIndex.getLength(); ++i) {
        if (pageIndex.get(i).value == currentPage) {
            if (!hasContent) {
                output = "Page " + std::to_string(currentPage) + ":\n";
                hasContent = true;
            }
            output += pageIndex.get(i).key + " ";
        }
    }

    // Если на текущей странице нет содержимого, ищем следующую страницу с контентом
    if (!hasContent) {
        int maxPage = 0;
        for (int i = 0; i < pageIndex.getLength(); ++i) {
            maxPage = std::max(maxPage, pageIndex.get(i).value);
        }

        // Переходим на следующую или предыдущую заполненную страницу
        if (currentPage < maxPage) {
            currentPage++;
            UpdateOutput(hwnd);
            return;
        } else if (currentPage > 1) {
            currentPage--;
            UpdateOutput(hwnd);
            return;
        } else {
            output = "No content available."; // Нет контента на всех страницах
        }
    }

    SetWindowText(hOutput, output.c_str());
}


SortedSequence<Key_Value> AlphabeticalIndex(const std::string& input, int sizeOfPage, bool pageSizeInWords) {
    int limitOfFirstPage = sizeOfPage / 2;
    int limitOfTenthPage = (3 * sizeOfPage) / 4;
    DynamicArray<std::string> words;

    std::istringstream iss(input);
    std::string word;
    while (iss >> word) {
        words.append(word);
    }

    SortedSequence<Key_Value> alphabeticalIndex;
    int currentPage = 1;
    int limitOfPage = limitOfFirstPage;
    int indexInThisPage = 0;

    for (int i = 0; i < words.getSize(); ++i) {
        int wordLength = pageSizeInWords ? 1 : words.get(i).length() + (indexInThisPage > 0 ? 1 : 0);

        if (indexInThisPage + wordLength <= limitOfPage) {
            indexInThisPage += wordLength;
            alphabeticalIndex.add(words.get(i), currentPage);
        } else {
            currentPage++;
            limitOfPage = (currentPage == 10) ? limitOfTenthPage : sizeOfPage;
            indexInThisPage = wordLength;
            alphabeticalIndex.add(words.get(i), currentPage);
        }
    }

    return alphabeticalIndex;
}

#endif // SEM3_LAB3_MASTER_MENU_H
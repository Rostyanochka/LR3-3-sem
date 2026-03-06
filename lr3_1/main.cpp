#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>


#include "DynamicArray.h"
#include "LinkedList.h"
#include "DoubleLinkedList.h"
#include "LifoStack.h"
#include "FifoQueue.h"
#include "BinaryTree.h"
#include "HashSet.h"

using namespace std;

// Глобальные хранилища
map<string, DynamicArray*> arrays;
map<string, LinkedList*> singleLists;
map<string, DoubleLinkedList*> doubleLists;
map<string, LifoStack*> stacks;
map<string, FifoQueue*> queues;
map<string, BinaryTree*> trees;
HashSet myHashSet; 

// Функция разделения строки
vector<string> split(const string& str) {
    vector<string> tokens;
    stringstream ss(str);
    string token;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

void cleanUp() {
    for (auto& pair : arrays) delete pair.second;
    for (auto& pair : singleLists) delete pair.second;
    for (auto& pair : doubleLists) delete pair.second;
    for (auto& pair : stacks) delete pair.second;
    for (auto& pair : queues) delete pair.second;
    for (auto& pair : trees) delete pair.second;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, ""); // Включаем поддержку русского языка (если терминал поддерживает)

    string filename;
    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) filename = argv[++i];
    }

    istream* input = &cin;
    ifstream fileStream;

    if (!filename.empty()) {
        fileStream.open(filename);
        if (fileStream.is_open()) {
            input = &fileStream;
            cout << "Работаем с файлом: " << filename << endl;
        } else {
            cout << "Ошибка: Не удалось открыть файл. Переходим в ручной режим." << endl;
        }
    } else {
        // ПРИВЕТСТВИЕ
        cout << "=== ЛАБОРАТОРНАЯ РАБОТА №3 (ООП) ===" << endl;
        cout << "Программа запущена. Введите команду (например: MPUSH A 10) или 'EXIT'." << endl;
    }

    string line;
    // Показываем приглашение к вводу
    if (filename.empty()) cout << "> ";

    while (getline(*input, line)) {
        if (line.empty()) {
            if (filename.empty()) cout << "> "; 
            continue;
        }

        vector<string> parts = split(line);
        if (parts.empty()) continue;

        string cmd = parts[0];

        if (cmd == "EXIT" || cmd == "quit") break;

        // --- M (Массив) ---
        if (cmd == "MPUSH") { 
            if (parts.size() >= 3) {
                string name = parts[1];
                if (arrays.find(name) == arrays.end()) arrays[name] = new DynamicArray();
                arrays[name]->push(parts[2]);
                // ПОДТВЕРЖДЕНИЕ
                cout << "Массив " << name << ": добавлено " << parts[2] << endl;
            } else cout << "Ошибка: мало аргументов для MPUSH" << endl;
        } 
        else if (cmd == "MGET") {
             if (parts.size() >= 3 && arrays.count(parts[1])) {
                 cout << "Значение: " << arrays[parts[1]]->get(stoi(parts[2])) << endl;
             }
        }
        else if (cmd == "MSHOW") {
             if (parts.size() >= 2 && arrays.count(parts[1])) {
                 arrays[parts[1]]->display();
             } else {
                 cout << "Массив не найден или не указано имя." << endl;
             }
        }

        // --- S (Стек) ---
        else if (cmd == "SPUSH") {
            if (parts.size() >= 3) {
                string name = parts[1];
                if (stacks.find(name) == stacks.end()) stacks[name] = new LifoStack();
                stacks[name]->push(parts[2]);
                cout << "Стек " << name << ": pushed " << parts[2] << endl;
            }
        }
        else if (cmd == "SPOP") {
            if (stacks.count(parts[1])) cout << "Popped: " << stacks[parts[1]]->pop() << endl;
        }
        else if (cmd == "SSHOW") {
            if (stacks.count(parts[1])) stacks[parts[1]]->display();
        }

        // --- Q (Очередь) ---
        else if (cmd == "QPUSH") {
             if (parts.size() >= 3) {
                 string name = parts[1];
                 if (queues.find(name) == queues.end()) queues[name] = new FifoQueue();
                 queues[name]->enqueue(parts[2]);
                 cout << "Очередь " << name << ": enqueued " << parts[2] << endl;
             }
        }
        else if (cmd == "QPOP") {
             if (queues.count(parts[1])) cout << "Dequeued: " << queues[parts[1]]->dequeue() << endl;
        }
        else if (cmd == "QSHOW") {
             if (queues.count(parts[1])) queues[parts[1]]->display();
        }

        // --- T (Дерево) ---
        else if (cmd == "TINSERT") {
             if (parts.size() >= 3) {
                 string name = parts[1];
                 if (trees.find(name) == trees.end()) trees[name] = new BinaryTree();
                 trees[name]->insert(stoi(parts[2]));
                 cout << "Дерево " << name << ": вставлено " << parts[2] << endl;
             }
        }
        else if (cmd == "TPRINT") {
             if (trees.count(parts[1])) trees[parts[1]]->printStructure();
        }
        
        else {
            cout << "Неизвестная команда: " << cmd << endl;
        }

        if (filename.empty()) cout << "> ";
    }

    cleanUp();
    return 0;
}

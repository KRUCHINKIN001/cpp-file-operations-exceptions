#include <iostream>
#include <fstream>
#include <string>
#include <clocale>
#include <stdexcept>
#include <cstdio>

using namespace std;

// Проверка имени файла на пустоту
void validateFileName(const string& filename) {
    if (filename.empty()) {
        throw invalid_argument("Имя файла не может быть пустым!");
    }
}

// Создать файл
void createFile(const string& filename) {
    validateFileName(filename);

    ofstream file(filename);
    if (!file) {
        throw runtime_error("Не удалось создать файл!");
    }

    file.close();
    cout << "Файл '" << filename << "' успешно создан." << endl;
}

// Записать текст в файл (перезапись)
void writeTextToFile(const string& filename) {
    validateFileName(filename);

    ofstream file(filename);
    if (!file) {
        throw runtime_error("Не удалось открыть файл для записи!");
    }

    cout << "Введите текст для записи: ";
    cin.ignore();
    string text;
    getline(cin, text);

    file << text;
    if (!file.good()) {
        throw runtime_error("Не удалось записать информацию в файл!");
    }

    file.close();
    cout << "Текст успешно записан в файл." << endl;
}

// Прочитать файл
void readFile(const string& filename) {
    validateFileName(filename);

    ifstream file(filename);
    if (!file) {
        throw runtime_error("Не удалось открыть файл для чтения (файл не существует или недоступен)!");
    }

    cout << "--- Содержимое файла ---" << endl;
    string line;
    bool isEmpty = true;

    while (getline(file, line)) {
        cout << line << endl;
        isEmpty = false;
    }

    if (isEmpty) {
        cout << "(Файл пуст)" << endl;
    }

    file.close();
}

// Добавить текст в конец файла
void appendTextToFile(const string& filename) {
    validateFileName(filename);

    ofstream file(filename, ios::app);
    if (!file) {
        throw runtime_error("Не удалось открыть файл для добавления!");
    }

    cout << "Введите текст для добавления: ";
    cin.ignore();
    string text;
    getline(cin, text);

    file << endl << text;
    if (!file.good()) {
        throw runtime_error("Не удалось записать информацию в файл!");
    }

    file.close();
    cout << "Текст успешно добавлен в конец файла." << endl;
}

// Удалить файл
void deleteFile(const string& filename) {
    validateFileName(filename);

    ifstream check(filename);
    if (!check) {
        throw runtime_error("Файл не существует, нечего удалять!");
    }
    check.close();

    if (remove(filename.c_str()) != 0) {
        throw runtime_error("Не удалось удалить файл!");
    }

    cout << "Файл '" << filename << "' успешно удален." << endl;
}

// Получить имя файла от пользователя
string getFileName() {
    string filename;
    cout << "Введите имя файла: ";
    cin >> filename;
    return filename;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;

    do {
        cout << "\n=== РАБОТА С ТЕКСТОВЫМИ ФАЙЛАМИ ===" << endl;
        cout << "1. Создать файл" << endl;
        cout << "2. Записать текст в файл" << endl;
        cout << "3. Прочитать файл" << endl;
        cout << "4. Добавить текст в конец файла" << endl;
        cout << "5. Удалить файл" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите операцию: ";

        try {
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(10000, '\n');
                throw runtime_error("Неизвестная операция: введено не число!");
            }

            if (choice == 0) {
                cout << "Выход из программы." << endl;
                break;
            }

            string filename;

            switch (choice) {
                case 1:
                    filename = getFileName();
                    createFile(filename);
                    break;
                case 2:
                    filename = getFileName();
                    writeTextToFile(filename);
                    break;
                case 3:
                    filename = getFileName();
                    readFile(filename);
                    break;
                case 4:
                    filename = getFileName();
                    appendTextToFile(filename);
                    break;
                case 5:
                    filename = getFileName();
                    deleteFile(filename);
                    break;
                default:
                    throw runtime_error("Неизвестная операция: выберите пункт от 0 до 5!");
            }
        } catch (const exception& e) {
            cout << "ОШИБКА: " << e.what() << endl;
        }

    } while (true);

    return 0;
}

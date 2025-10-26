#include <iostream>
#include <vector>
#include <format>

using namespace std;

string alphabet = "abcdefghijklmnopqrstuvwxyz абвгдеёжзийклмнопрстуфхцчшщъыьэюя!.,/@#$:;(){}[]<>%^&*-_=+";

// Нахождение индекса буквы в алфавите
long long index_of(char ch, string alphabet) {
    long long ind = 0;
    for (char sym : alphabet) {
        if (ch == sym) {
            return ind;
        }
        else ind++;
    }
}

// Функция для быстрого возведения числа в степень по модулю
long long power(long long x, unsigned long long y, long long p) {
    long long res = 1;
    x = x % p;
    while (y > 0) {
        if (y % 2 == 1) {
            res = (res * x) % p;
        }
        y = y / 2;
        x = (x * x) % p;
    }
    return res;
}

// Функция для проверки простоты числа с помощью теста Миллера-Рабина
bool test_MR(long long d, long long n) {
    long long a = 2 + rand() % (n - 4); // a от 1 до N - 1
    long long x = power(a, d, n);

    if (x == 1 || x == n - 1) {
        return true;
    }

    while (d != n - 1) {
        x = (x * x) % n;
        d *= 2;

        if (x == 1) {
            return false;
        }
        if (x == n - 1) {
            return true;
        }
    }
    return false;
}

// Функция для проверки простоты числа с определенной вероятностью
bool is_prime_with_prob(long long n, int k) {
    if (n <= 1 || n == 4) return false;
    if (n <= 3) return true;

    long long d = n - 1;
    while (d % 2 == 0) {
        d /= 2;
    }

    for (int i = 0; i < k; i++) {
        if (!test_MR(d, n)) {
            return false;
        }
    }
    return true;
}

// Функция генерации простого числа при помощи функции проверки Миллера-Рабина
long long generate_prime(int bits) {
    bool is_prime;
    vector<short> bin;
    long long num;
    do {
        bin = {};
        num = 0;

        // Генерация бинарного bits-битного числа
        bin.push_back(1);
        for (int i = 1; i < bits - 1; i++) bin.push_back(rand() % 2);
        bin.push_back(1);

        // Перевод бинарного числа в десятичный вид
        for (int i = 0; i < bits; i++) num += bin[i] == 1 ? pow(2, i) : 0;

        // Проверка числа на простоту
        is_prime = is_prime_with_prob(num, 64);
    } while (!is_prime);
    return num;
}

// Функция поиска примитивного элемента по полю Zp
int find_primitive_element(int p) {
    if (!is_prime_with_prob(p, 64)) {
        return -1; // Примитивный элемент не существует
    }
    vector<int> factors;
    int phi = p - 1; // Значение функции Эйлера для p

    for (int i = 2; i <= phi; ++i) {
        if (phi % i == 0) {
            factors.push_back(i);
            while (phi % i == 0) {
                phi /= i;
            }
        }
    }

    if (phi > 1) {
        factors.push_back(phi);
    }

    for (int i = 2; i <= p; ++i) {
        bool is_primitive = true;
        for (int factor : factors) {
            if (power(i, (p - 1) / factor, p) == 1) {
                is_primitive = false;
                break;
            }
        }
        if (is_primitive) {
            return i;
        }
    }

    return -1; // Примитивный элемент не найден
}


int main() {
    // Настройки компилятора
    setlocale(LC_ALL, "RUS");
    srand(time(0));

    // Ход работы
    string message = "Колесников Egor @lеxхeеВiч"; // Сообщение

    cout << format("Введенное сообщение: {}", message) << endl;

    vector<int> mes; // Дискретный вид сообщения 
    vector<int> decrypted; // Дискретный вид расшифрованного сообщения
    string decr = ""; // Буквенный вид расшифрованного сообщения

    cout << "Дискретный вид сообщения:" << endl;
    for (char ch : message) {
        int temp = index_of(tolower(ch), alphabet); // Дискретный вид конкретной буквы
        mes.push_back(temp);
        cout << temp << " ";
    }
    cout << endl;
    cout << endl;

    // Генерация ключей
    int p = generate_prime(16);
    int g = find_primitive_element(p);
    int x = rand() % (p - 3) + 2; // Случайное число 2 <= x <= (p - 2)
    //p = 19;
    //g = 7;
    //x = 8;
    int y = power(g, x, p);

    cout << format("Открытый ключ: p={}, g={}, y={}.\nЗакрытый ключ: x={}", p, g, y, x) << endl;
    cout << endl;
 
    // Шифрование каждого символа
    for (int M : mes) {
        int k = rand() % (p - 3) + 2; // Сессионный ключ 2 <= k <= (p - 2)4
        int a = power(g, k, p);
        int b = power(y, k, p) * M % p;

        cout << format("ШТ: ({}, {})", a, b) << endl;
        
    //Расшифрование каждого символа
        int m = b * power(a, p - 1 - x, p) % p;

        //cout << format("ОТ: {}", m) << endl;

        decrypted.push_back(m);
    }

    cout << "Открытый текст: ";
    for (int ch : decrypted) cout << ch << " ";
    cout << endl;

    for (int idx : decrypted) decr += alphabet[idx];

    cout << endl;
    cout << "Результат: " << decr;

	return 0;
}
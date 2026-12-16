#include "sklad.h"
#include <cstdlib>
static string obrizaty(const string& s) {
    size_t l = s.find_first_not_of(" \t\r\n");
    if (l == string::npos) {
        return "";
    }
    size_t r = s.find_last_not_of(" \t\r\n");
    return s.substr(l, r - l + 1);
}

int chytatyInt(const string& pidkazka, int min, int max) {
    string s;
    while (true) {
        cout << pidkazka << " [" << min << ".." << max << "]: ";

        if (!getline(cin, s)) {
            throw EofExit{};
        }

        s = obrizaty(s);

        bool ok = !s.empty();
        size_t start = 0;
        if (ok && s[0] == '-') {
            start = 1;
            if (s.size() == 1) {
                ok = false;
            }
        }

        for (size_t i = start; i < s.size(); i++) {
            if (s[i] < '0' || s[i] > '9') {
                ok = false;
                break;
            }
        }

        if (ok) {
            try {
                int x = stoi(s);
                if (s[0] == '-' && x == 0) {
                    ok = false;
                }
                if (ok && x >= min && x <= max) {
                    return x;
                }
            } catch (...) {
            }
        }
        cout << "Error: enter an integer from " << min << " to " << max << "\n";
    }
}

double chytatyDouble(const string& pidkazka, double min, double max) {
    string s;
    while (true) {
        int dots = 0;
        int digits = 0;
        int fracDigits = 0;

        cout << pidkazka << " [" << min << ".." << max << "]: ";

        if (!getline(cin, s)) {
            throw EofExit{};
        }

        s = obrizaty(s);

        bool ok = !s.empty();
        size_t start = 0;
        if (ok && s[0] == '-') {
            start = 1;
            if (s.size() == 1) {
                ok = false;
            }
        }

        for (size_t i = start; i < s.size(); i++) {
            if (s[i] >= '0' && s[i] <= '9') {
                digits++;
                if (dots == 1) {
                    fracDigits++;
                    if (fracDigits > 2) {
                        ok = false;
                        break;
                    }
                }
            } else if (s[i] == '.') {
                dots++;
                if (dots > 1) {
                    ok = false;
                    break;
                }
            } else {
                ok = false;
                break;
            }
        }

        if (digits == 0) {
            ok = false;
        }

        if (ok) {
            try {
                double x = stod(s);
                if (s[0] == '-' && x == 0.0) {
                    ok = false;
                }
                if (ok && x >= min && x <= max) {
                    return x;
                }
            } catch (...) {
            }
        }
        cout << "Error: enter a number from " << min << " to " << max << " (at most 2 decimal places)\n";
    }
}

// Назва: латиниця, цифри, пробіли, від 1 до 22 символів (довше не влізе в таблицю)
string chytatyNazvu(const string& pidkazka) {
    string s;
    while (true) {
        cout << pidkazka << ": ";

        if (!getline(cin, s)) {
            throw EofExit{};
        }

        s = obrizaty(s);

        int pogano = 0;
        for (size_t i = 0; i < s.size(); i++) {
            char c = s[i];
            int bukva = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
            int cyfra = (c >= '0' && c <= '9');
            if (!bukva && !cyfra && c != ' ') {
                pogano = 1;
            }
        }

        if (s.empty() || s.size() > 22 || pogano) {
            cout << "Error: 1-22 characters, Latin letters, digits and spaces only\n";
        } else {
            return s;
        }
    }
}

Kategoriya chytatyKat() {
    int k = chytatyInt("Category (1=PAPER 2=WRITING 3=OTHER)", 1, 3);
    if (k == 1) { return PAPER; }
    if (k == 2) { return WRITING; }
    return OTHER;
}

#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <ctime>
using namespace std;

// Function to check password strength
int checkStrength(const string &password) {
    bool hasLower = false, hasUpper = false, hasDigit = false, hasSymbol = false;
    int length = password.length();

    for (char ch : password) {
        if (islower(ch)) hasLower = true;
        else if (isupper(ch)) hasUpper = true;
        else if (isdigit(ch)) hasDigit = true;
        else hasSymbol = true;
    }

    int score = 0;
    if (length >= 8) score++;
    if (hasLower) score++;
    if (hasUpper) score++;
    if (hasDigit) score++;
    if (hasSymbol) score++;

    return score;  // score ranges from 0 to 5
}

// Function to suggest a strong password
string suggestPassword() {
    string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string lower = "abcdefghijklmnopqrstuvwxyz";
    string digits = "0123456789";
    string symbols = "!@#$%^&*()_+-=[]{}|;:,.<>?";
    string all = upper + lower + digits + symbols;

    srand(time(0));
    string suggestion;

    // ensure at least one of each type
    suggestion += upper[rand() % upper.size()];
    suggestion += lower[rand() % lower.size()];
    suggestion += digits[rand() % digits.size()];
    suggestion += symbols[rand() % symbols.size()];

    // fill rest with random chars
    for (int i = 4; i < 12; i++) {
        suggestion += all[rand() % all.size()];
    }

    // shuffle the string
    for (int i = 0; i < 12; i++) {
        swap(suggestion[i], suggestion[rand() % 12]);
    }

    return suggestion;
}

int main() {
    string password;
    cout << "Enter your password: ";
    cin >> password;

    int score = checkStrength(password);

    cout << "\nPassword Analysis:\n";
    cout << "------------------\n";
    if (password.length() < 8)
        cout << "❌ Minimum 8 characters required.\n";
    if (score < 3)
        cout << "❌ Add uppercase, lowercase, digits, and symbols.\n";

    if (score <= 2)
        cout << "\n🔴 Password Strength: WEAK\n";
    else if (score == 3 || score == 4)
        cout << "\n🟠 Password Strength: MODERATE\n";
    else
        cout << "\n🟢 Password Strength: STRONG\n";

    if (score < 5) {
        cout << "\n💡 Suggested Strong Password: " << suggestPassword() << "\n";
    }

    return 0;
}

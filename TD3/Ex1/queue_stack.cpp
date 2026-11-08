#include <iostream>
#include <string>
#include <stack>
#include <cctype>

using namespace std;

bool isPalindrome(const string& input) {
    stack<char> s;

    for (char c : input) { //On empile tous les caractères de la chaîne
        s.push(c);
    }

    for (char c : input) {
        if (c != s.top()) { // On dépile et on compare avec la chaîne originale
            return false;
        }
        s.pop();
    }

    return true;
}

int main() {
    cout << boolalpha;
    cout << "Is 'racecar' a palindrome? " << isPalindrome("racecar") << endl;
    cout << "Is 'hello' a palindrome? " << isPalindrome("hello") << endl;

    return 0;
}

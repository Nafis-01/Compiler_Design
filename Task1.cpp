
#include <iostream>
#include <string>
#include <set>
#include <sstream>
using namespace std;

int main() {

    string source = R"(
        int main() {
            int x;
            x = 0;
            float y = 2.5;
            cout << "Hello World";
            return 0;
        }
    )";

    set<string> printedTokens;
    int i = 0;
    int tokenNo = 1;

    while (i < source.length()) {

        char c = source[i];
        int ascii = (unsigned char)c;

        if (ascii == 32 || (ascii >= 9 && ascii <= 13)) {
            i++;
        }

        else if ((ascii >= 65 && ascii <= 90) ||
                 (ascii >= 97 && ascii <= 122) ||
                 ascii == 95) {

            string word = "";

            while (i < source.length()) {

                int a = (unsigned char)source[i];

                if ((a >= 65 && a <= 90) ||
                    (a >= 97 && a <= 122) ||
                    (a >= 48 && a <= 57) ||
                    a == 95) {

                    word += source[i++];
                }
                else {
                    break;
                }
            }

            string token;

            if (word == "int" || word == "float" ||
                word == "return") {

                token = word + " : Keyword";
            }
            else {
                token = word + " : Identifier";
            }

            if (printedTokens.insert(token).second) {
                cout << tokenNo++ << ". " << token << endl;
            }
        }

        else if (ascii >= 48 && ascii <= 57) {

            string num = "";

            while (i < source.length() &&
                   (unsigned char)source[i] >= 48 &&
                   (unsigned char)source[i] <= 57) {

                num += source[i++];
            }

            if (i < source.length() &&
                (unsigned char)source[i] == 46) {

                num += source[i++];

                while (i < source.length() &&
                       (unsigned char)source[i] >= 48 &&
                       (unsigned char)source[i] <= 57) {

                    num += source[i++];
                }

                string token = num + " : Float Constant";

                if (printedTokens.insert(token).second) {
                    cout << tokenNo++ << ". " << token << endl;
                }
            }
            else {

                string token = num + " : Integer Constant";

                if (printedTokens.insert(token).second) {
                    cout << tokenNo++ << ". " << token << endl;
                }
            }
        }

        else if (ascii == 34) {

            string text = "";

            i++; 

            while (i < source.length() &&
                   (unsigned char)source[i] != 34) {

                text += source[i++];
            }

            if (i < source.length()) {
                i++; 
            }

            istringstream words(text);
            string word;

            while (words >> word) {

                string token = word + " : String Constant";

                if (printedTokens.insert(token).second) {
                    cout << tokenNo++ << ". " << token << endl;
                }
            }
        }

        else if (ascii == 60 &&
                 i + 1 < source.length() &&
                 (unsigned char)source[i + 1] == 60) {

            string token = "<< : Operator";

            if (printedTokens.insert(token).second) {
                cout << tokenNo++ << ". " << token << endl;
            }

            i += 2;
        }

        else if (ascii == 61) {

            string token = "= : Operator";

            if (printedTokens.insert(token).second) {
                cout << tokenNo++ << ". " << token << endl;
            }

            i++;
        }

        else if (ascii == 40 || ascii == 41 ||
                 ascii == 123 || ascii == 125 ||
                 ascii == 59) {

            string token = "";
            token += c;
            token += " : Punctuator";

            if (printedTokens.insert(token).second) {
                cout << tokenNo++ << ". " << token << endl;
            }

            i++;
        }

        else {
            i++;
        }
    }

    return 0;
}

#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
#include <unordered_set>
using namespace std;

class Lexer {
    unordered_set<string> keywords = {"int", "float", "double", "char", "void", "if", "else", 
                                       "while", "for", "return", "class", "public", "private", 
                                       "namespace", "using", "include", "string"};
    
    
    // agr condition tgrue hn tu chala gi                                   bool isNumber(const string& s) {
        int i = 0, len = s.length();
        if (len > 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
            for (i = 2; i < len; i++) if (!isxdigit(s[i])) return false;
            return true;
        }
        bool dot = false;
        for (i = 0; i < len; i++) {
            if (s[i] == '.' && !dot) { dot = true; continue; }
            if (!isdigit(s[i])) return false;
        }
        return len > 0 && (isdigit(s[0]) || s[0] == '.');
    }
    
    bool isIdentifier(const string& s) {
        if (s.empty() || (!isalpha(s[0]) && s[0] != '_')) return false;
        for (char c : s) if (!isalnum(c) && c != '_') return false;
        return true;
    }
    
public:
    void tokenize(const string& filename) {
        ifstream file(filename);
        if (!file) { cout << "File not found!\n"; return; }
        
        string token;
        char ch;
        
        while (file.get(ch)) {
            // Skip whitespace
            if (isspace(ch)) continue;
            
            // Handle preprocessor
            if (ch == '#') {
                token = "#";
                while (file.get(ch) && ch != '\n') token += ch;
                cout << token << " -> PREPROCESSOR\n";
                continue;
            }
            
            // Handle comments
            if (ch == '/' && file.peek() == '/') {
                token = "//";
                while (file.get(ch) && ch != '\n') token += ch;
                cout << token << " -> COMMENT\n";
                continue;
            }
            if (ch == '/' && file.peek() == '*') {
                token = "/*";
                file.get(ch);
                while (file.get(ch)) {
                    token += ch;
                    if (ch == '*' && file.peek() == '/') {
                        file.get(ch);
                        token += ch;
                        break;
                    }
                }
                cout << token << " -> COMMENT\n";
                continue;
            }
            
            // Handle string literals
            if (ch == '"' || ch == '\'') {
                token = ch;
                char quote = ch;
                while (file.get(ch) && ch != quote) token += ch;
                token += ch;
                cout << token << " -> LITERAL\n";
                continue;
            }
            
            // Handle multi-character operators
            string ops[] = {"++", "--", "+=", "-=", "*=", "/=", "==", "!=", "<=", ">=", "&&", "||", "->"};
            bool matched = false;
            for (string op : ops) {
                if (ch == op[0] && file.peek() == op[1]) {
                    cout << op << " -> OPERATOR\n";
                    file.get();
                    matched = true;
                    break;
                }
            }
            if (matched) continue;
            
            // Handle single operators & symbols
            string singleOps = "+-*/%=<>!&|";
            string symbols = "(){}[],;.";
            if (singleOps.find(ch) != string::npos) {
                cout << ch << " -> OPERATOR\n";
                continue;
            }
            if (symbols.find(ch) != string::npos) {
                cout << ch << " -> SYMBOL\n";
                continue;
            }
            
            // Build tokens (identifiers, keywords, numbers)
            if (isalnum(ch) || ch == '_' || ch == '.') {
                token = "";
                while (isalnum(ch) || ch == '_' || ch == '.') {
                    token += ch;
                    if (!file.get(ch)) break;
                }
                file.unget();
                
                if (keywords.count(token)) cout << token << " -> KEYWORD\n";
                else if (isNumber(token)) cout << token << " -> NUMBER\n";
                else if (isIdentifier(token)) cout << token << " -> IDENTIFIER\n";
                
                // else cout << token << " -> UNKNOWN\n";
            }
        }
        file.close();
    }
};

int main() {
    Lexer lexer;
    lexer.tokenize("input.txt");
    return 0;
}
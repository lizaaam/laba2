#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cctype>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <windows.h>
#include <algorithm>
using namespace std;



string delete_spaces (string &str){
    string new_str;
    int i=0;
    while (i <str.length() && str[i]==' '){
        i++;
    }
    for (i; i<str.length()-1; i++){
        if (str[i] == ' ' && (str[i + 1] == ' ' || str[i + 1] == '.')){
            continue;
        }
        else{
            new_str += str[i];
        }}
    new_str += str[str.length() - 1];
    return new_str;
}

bool symbol(char c) {
    return ((c >= '!' && c <= '/') || (c >= ':' && c <= '@') || (c >= '[' && c <= '`') || (c >= '{' && c <= '~'));
}

string delete_symbol(string& str) {
    string new_str;
    int i=0;
    while (i<str.length()){
        if (str[i]=='.') {
            int count=0;
            while (i<str.length() && str[i]=='.'){
                count++;
                i++;}
            if (count>=3) {
                new_str+="...";
            }
            else {
                new_str+='.';
            }}
        else if (symbol(str[i])){
            new_str+=str[i];
            char previous=str[i];
            i++;
            while (i<str.length() && str[i]==previous){
                i++;
            }
        }
        else {
            new_str+=str[i];
            i++;
        }}
    return new_str;
}

string change_register(string str) {
    int i=0;
    while (i<str.length()) {
        if (str[i]== ' ' || symbol(str[i])) {
            i++;
            continue;
        }
        bool first_letter=true;
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])) {
            if (int(str[i])>= 97 && int(str[i])<=122) {
                if (first_letter) {
                    str[i]=int(str[i])-32;
                }
                first_letter = false;
            }
            else if (int(str[i])>=65 && int(str[i])<=90) {
                if (!first_letter) {
                    str[i]=int(str[i]) + 32;
                }
                first_letter=false;
            }
            i++;
        }}
    return str;
}

void reverse(string str) {
    int i=(int)str.length()-1;
    int right;
    int left;
    bool first_word= true;
    while (i>=0) {
        if (!((str[i] >= 'a' && str[i] <= 'z') || (str[i] >= 'A' && str[i] <= 'Z'))){
            i--;
            continue;}
        right= i;
        left= i;
        i--;
        while (i>=0 && ((str[i]>='a' && str[i]<='z') || (str[i]>='A' && str[i] <='Z'))){
            left= i;
            i--;
        }
        if (!first_word) {
            cout << ' ';
        }
        for (int j=left; j<=right; j++){
            cout << str[j];
        }
        first_word = false;}
    cout << endl;
}

void sort_words(string& str){
    vector<string> words;
    int i=0;
    while (i < str.length()){
        while (i<str.length() && !((str[i]>='a' && str[i]<='z') || (str[i]>='A' && str[i]<='Z') || (str[i]>='0' && str[i]<='9'))){
            i++;
        }
        string word;
        while (i<str.length() && ((str[i]>='a' && str[i]<='z') || (str[i]>='A' && str[i]<='Z') || (str[i]>='0' && str[i]<='9'))){
            word += str[i];
            i++;}
        if (word.length()>0) {
            words.push_back(word);
        }}
    int n=words.size();
    for (int i=0; i<n-1; i++){
        for (int j=0; j<n-1-i; j++){
            if (words[j]>words[j+1]) {
                swap(words[j], words[j+1]);
            }}}
    for (int i=0; i<n; i++){
        cout << words[i];
        if (i<n-1) {
            cout << " ";
        }}
    cout << endl;
}

bool digit(char c) {
    return c>='0' && c<='9';
}

void words_without_digits(string& str) {
    int i=0;
    bool has_digit;
    bool first_word=true;
    while (i<str.length()) {
        while (i<str.length() && (str[i]==' ' ||symbol(str[i]))) {
            i++;
        }
        int left = i;
        has_digit = false;
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])) {
            if (digit(str[i])) {
                has_digit = true;
            }
            i++;
        }
        if (left<i && !has_digit) {
            if (!first_word) {
                cout << " ";
            }
            for (int j=left; j<i; j++) {
                cout << str[j];
            }
            first_word = false;
        }
    }
    cout << endl;
}

//повторы
void same_letters(string& str){
    int i=0;
    bool first_word=true;
    while (i < str.length()){
        while (i<str.length() && (str[i]==' ' || symbol(str[i]))){
            i++;}
        int left=i;
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])){
            i++;
        }
        int right=i;
        bool same=false;
        for (int j=left; j<right; j++){
            for (int k=j+1; k<right; k++){
                char a=str[j];
                char b=str[k];
                if (a>='A' && a<='Z') {
                    a=a+32;
                }
                if (b>='A'&& b<='Z') {
                    b=b+32;
                }
                if (a==b && ((a>= 'a' && a<='z'))){
                    same=true;
                    break;}}
            if (same){
                break;
            }}
        if (same){
            if (!first_word){
                cout << " ";}
            for (int j = left; j < right; j++){
                cout << str[j];
            }
            first_word = false;
            }}
    cout << endl;
}


void same_first_letter(string& str) {
    int i=0;
    bool first_word=true;
    while (i<str.length()) {
        while (i<str.length() && (str[i]==' ' || symbol(str[i]))){
            i++;
        }
        int left=i;
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])){
            i++;}
        int right=i;
        bool same=false;
        if (left < right){
            char a=str[left];
            if (a>='A' && a<='Z'){
                a=a+32;
            }
            for (int j=left+1; j<right; j++) {
                char b=str[j];
                if (b>='A' && b<='Z') {
                    b=b+32;
                }
                if (a==b) {
                    same=true;
                    break;
                }}}
        if (same){
            if (!first_word){
                cout << " ";
            }
            for (int j=left; j<right; j++){
                cout << str[j];
            }
            first_word=false;}}
    cout << endl;
}

void words_by_type(string& str){
    bool first_word=true;
    for (int type=0; type<3; type++){
        int i=0;
        while (i<str.length()) {
            while (i<str.length() && (str[i]==' ' || symbol(str[i]))){
                i++; }
            int left=i;
            bool has_letter=false;
            bool has_digit=false;
            while (i<str.length() && str[i]!=' ' && !symbol(str[i])){
                if ((str[i]>='a' && str[i]<='z') || (str[i]>='A' && str[i]<='Z')){
                    has_letter=true;}
                if (str[i]>='0' && str[i]<='9'){
                    has_digit=true;
                }
                i++;}
            int right=i;
            if ((type==0 && has_letter && !has_digit) || (type==1 && has_digit && !has_letter) || (type==2 && has_letter && has_digit)){
                if (!first_word){
                    cout << " ";
                }
                for (int j=left; j<right; j++){
                    cout << str[j];
                }
                first_word=false;}}
    }
    cout << endl;
}

//замена 1-й буквы на прописнуб
string first_upper(string str) {
    int i=0;
    while (i<str.length()){
        if (str[i]==' ' || symbol(str[i])){
            i++;
            continue;}
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])){
            if (str[i]>='a' && str[i]<='z'){
                str[i]=str[i]-32;
                break;
            }
            if (str[i]>='A' && str[i]<='Z'){
                break;
            }
            i++;
        }
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])){
            i++;
        }}
    return str;
}

void count_symbols(string& str){
    int i=0;
    bool first_word=true;
    while (i<str.length()){
        while (i<str.length() && (str[i]==' ' || symbol(str[i]))){
            i++;
        }
        int count=0;
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])){
            count++;
            i++;
        }
        if (count>0){
            if (!first_word){
                cout << " ";
            }
            cout << count;
            first_word=false;
        }}
    cout << endl;
}


string remove_letters(string str, string  letters){
    if (letters.length()==0) {
    return str;
    }
    int i=0;
    while (i<str.length()){
        while (i<str.length() && (str[i]==' ' || symbol(str[i]))){
            i++;}
        int left=i;
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])){
            i++;
        }
        int right=i;
        if (right-left >= letters.length()) {
            for (int j=left; j<=right-letters.length(); j++) {
                bool same=true;
                for (int k=0; k<letters.length(); k++) {
                    char a=str[j+k];
                    char b=letters[k];
                    if (a>='A' && a<='Z'){
                        a=a+32;
                    }
                    if (b>='A' && b<='Z'){
                        b=b+32;
                    }
                    if (a!=b){
                        same=false;
                        break;
                    }
                }
                if (same){
                    str.erase(j,letters.length());
                    i=left;
                    break;
                }}}}
            return str;}


string digits_to_letters(string str){
    for (int i=0; i<str.length(); i++){
        if (str[i]>='1' && str[i]<='9') {
            str[i] ='a'+(str[i]-'1');
        }}
    return str;
    }
//цифры в конец
string move_digits(string str){
    string new_str;
    int i=0;
    while (i<str.length()){
        if (str[i]==' ' || symbol(str[i])){
            new_str+=str[i];
            i++;
            continue;
        }
        int left=i;
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])){
            i++;
        }
        int right=i;
        for (int j=left; j<right; j++){
            if (!(str[j]>='0' && str[j]<='9')){
                new_str+=str[j];
            }}
        for (int j=left; j<right; j++){
            if (str[j]>='0' && str[j]<='9'){
                new_str+=str[j];
            }}}
    return new_str;
}

void vertical_words(string& str){
    int i=0;
    bool first_word=true;
    while (i<str.length()) {
        while (i<str.length() && (str[i]==' ' || symbol(str[i]))){
            i++;
        }
        int left=i;
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])){
            i++;}
        int right=i;
        if (left<right){
            if (!first_word){
                cout << endl;
            }
            for (int j=left; j<right; j++){
                cout << str[j] << endl;
            }
            first_word=false;
        }}
}

void print_columns(string& str){
    vector<string> words;
    int i=0;
    while (i<str.length()) {
        while (i<str.length() && (str[i]==' ' || symbol(str[i]))){
            i++;}
        string word;
        while (i<str.length() && str[i]!=' ' && !symbol(str[i])){
            word+=str[i];
            i++;
        }
        if (word.length()>0) {
            words.push_back(word);
        }}
    int n=words.size();
    if (n==0) {
        return;
    }
    int columns=2;
    if (n>6){
        columns=3;
    }
    int rows=(n+columns-1)/columns;
    vector<int> width(columns,0);
    for (int i=0; i<n; i++) {
        int col=i%columns;
        if (words[i].length()>width[col]) {
            width[col]=words[i].length();
        }}
    for (int i=0; i<rows; i++) {
        int count=n-i*columns;
        if (count>columns) {
            count=columns;}
        for (int j=0; j<count; j++) {
            int index=i*columns+j;
            for (int k=0; k<width[j]-words[index].length(); k++) {
                cout << " ";
            }
            cout << words[index];
            if (j<count-1) {
                cout << "   ";
            }}
        cout << endl;}
}


vector<int> lineal_search(const string &S, const string &P){
    vector <int> result;
    int n = S.length();
    int m = P.length();
    if (m==0) {
    return result;
    }
    for (int i=0; i<=n-m; i++){
        int j;
        for (j=0; j<m; j++){
            if (S[i+j]!=P[j]){
                break;
            }
        }
        if (j==m){
            result.push_back(i);
        }
    }
    return result;
}
vector<int> computeLPSArray(const string& pat) {
    int m=pat.size();
    vector<int> lps(m);
    int len = 0; 
    lps[0] = 0; 
    int i = 1;
    
    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

vector<int> KMPSearch(const string& txt, const string& pat){
    vector<int> result;
    int n=txt.size();
    int m=pat.size();
    if (m==0) {
    return result;
}
    vector<int> lps=computeLPSArray(pat);
    int i=0;
    int j=0;
    while (i<n){
        if (pat[j]==txt[i]){
            i++;
            j++;
        }
        if (j==m) {
            result.push_back(i-j);
            j=lps[j-1];
        } else if (i<n && pat[j]!=txt[i]) {
            if (j!=0) {
                j=lps[j-1];
            }
            else {
                i++;
            }
        }}
    return result;
}

vector<int> buildBadCharTable(const string& pattern){
    vector<int>badChar(256, -1); 
    for (int i=0; i< pattern.size(); i++) {
        badChar[(unsigned char)pattern[i]] = i;
    }
    return badChar;
}

vector<int> boyerMooreSearch(const string& text, const string& pattern){ 
    vector<int> result;
    int n = text.size();
    int m = pattern.size();
    if (m == 0) {
        return result;
    }
    vector<int> badChar = buildBadCharTable(pattern);
    int s = 0;
    while (s <= n - m){
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[s + j]){
            j--;
        }
        if (j < 0) {
            result.push_back(s);
            s += (s + m < n) ? m - badChar[(unsigned char)text[s + m]] : 1;
        }
        else {
            int shift = max(1, j - badChar[(unsigned char)text[s + j]]);
            s += shift;}}
    return result;
}

void print_positions(vector<int>& result){
    for (int i=0; i<result.size(); i++){
        cout << result[i] << " ";
    }
    cout << endl;
}

bool compare_results(const vector<int>& a, const vector<int>& b){
    if (a.size()!=b.size()){
        return false;
    }
    for (int i=0; i<a.size(); i++){
        if (a[i]!=b[i]) {
            return false;
        }}
    return true;
}

void compare_searches() {
    int sizes[3]={1000,10000,100000};
    int pattern_sizes[3]={5,10,20};
    int repetitions[3]={1000,100,10};
    double times[3][3];
    for (int test=0; test<3; test++) {
        string text(sizes[test],'a');
        string pattern;
        for (int j=0; j<pattern_sizes[test]-1; j++) {
            pattern+='a';
        }
        pattern+='b';
        int position=(sizes[test]-pattern_sizes[test])/2;
        for (int j=0; j<pattern_sizes[test]; j++) {
            text[position+j]=pattern[j];
        }
        vector<int> result1=lineal_search(text,pattern);
        vector<int> result2=KMPSearch(text,pattern);
        vector<int> result3=boyerMooreSearch(text,pattern);
        bool same=compare_results(result1,result2) &&
                  compare_results(result1,result3);
        cout << "\nТЕСТ " << test+1 << endl;
        cout << "Размер текста: " << sizes[test] << endl;
        cout << "Размер образца: " << pattern_sizes[test] << endl;
        cout << "Линейный поиск: ";
        print_positions(result1);
        cout << "КМП: ";
        print_positions(result2);
        cout << "Бойер-Мур: ";
        print_positions(result3);
        if (same) {
            cout << "Результаты совпадают." << endl;
        }
        else {
            cout << "Результаты НЕ совпадают!" << endl;
        }
        long long total1=0;
        auto start1=chrono::steady_clock::now();
        for (int i=0; i<repetitions[test]; i++) {
            vector<int> temp=lineal_search(text,pattern);
            total1+=temp.size();
        }
        auto end1=chrono::steady_clock::now();
        times[test][0]=chrono::duration<double,milli>(end1-start1).count()/repetitions[test];
        long long total2=0;
        auto start2=chrono::steady_clock::now();
        for (int i=0; i<repetitions[test]; i++) {
            vector<int> temp=KMPSearch(text,pattern);
            total2+=temp.size();
        }
        auto end2=chrono::steady_clock::now();
        times[test][1]=chrono::duration<double,milli>(end2-start2).count()/repetitions[test];
        long long total3=0;
        auto start3=chrono::steady_clock::now();
        for (int i=0; i<repetitions[test]; i++) {
            vector<int> temp=boyerMooreSearch(text,pattern);
            total3+=temp.size();
        }
        auto end3=chrono::steady_clock::now();
        times[test][2]=chrono::duration<double,milli>(end3-start3).count()/repetitions[test];
        if (total1!=total2 || total1!=total3) {
            cout << "Ошибка при повторных поисках!" << endl;
        }
    }
    cout << "\n========== ИТОГОВАЯ ТАБЛИЦА ==========" << endl;
    cout << fixed << setprecision(6);
    cout << left << setw(12) << "Текст"
         << setw(12) << "Образец"
         << setw(18) << "Линейный (мс)"
         << setw(15) << "КМП (мс)"
         << setw(18) << "Бойер-Мур (мс)" << endl;
    for (int i=0; i<3; i++) {
        cout << left << setw(12) << sizes[i]
             << setw(12) << pattern_sizes[i]
             << setw(18) << times[i][0]
             << setw(15) << times[i][1]
             << setw(18) << times[i][2] << endl;
    }
}

string reverse_words(string& str) {
    string new_str;
    int i=(int)str.length()-1;
    bool first_word=true;
    while (i>=0) {
        while (i>=0 && str[i]==' '){
            i--;
        }
        if (i<0) {
            break; }
        int right=i;
        while (i>=0 && str[i]!=' '){
            i--;
        }
        int left=i+1;
        if (!first_word) {
            new_str+=' ';
        }
        for (int j=left; j<=right; j++){
            new_str+=str[j];
        }
        first_word=false;
        }
    return new_str;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    cout << "Выберите способ ввода текста:" << endl;
    cout << "1 - С клавиатуры" << endl;
    cout << "2 - Из файла" << endl;
    int cin_str;
    cin >> cin_str;
    cin.ignore();

    string new_str;

    if (cin_str==1) {
        cout << "Введите текст, заканчивающийся точкой:" << endl;
        getline(cin, new_str);

        while (new_str.length()==0 || new_str[new_str.length()-1]!='.') {
            cout << "Неправильно введена строка. В конце должна стоять точка." << endl;
            getline(cin, new_str);
        }
    }
    else if (cin_str==2) {
        string path;
        cout << "Введите имя файла: ";
        getline(cin, path);
        ifstream fin(path);
        if (!fin.is_open()) {
            cerr << "Не удалось открыть файл: " << path << endl;
            return 1;
        }
        getline(fin, new_str);
        fin.close();
        if (new_str.length()==0 || new_str[new_str.length()-1]!='.') {
            cout << "Ошибка: текст должен заканчиваться точкой." << endl;
            return 1;
        }
    }
    else {
        cout << "Такой опции нет." << endl;
        return 0;
    }
    new_str=delete_spaces(new_str);
    cout << "\nОбработанный текст:" << endl;
    cout << new_str << endl;

    new_str=delete_symbol(new_str);
    cout << "\nОбработанный текст:" << endl;
    cout << new_str << endl;

    string original_str=change_register(new_str);
    cout << "\nОбработанный текст:" << endl;
    cout << original_str << endl;

    int choice=1;
    while (choice!=0) {
        cout << "\n========== МЕНЮ ==========" << endl;
        cout << "1 - Реверс предложения по словам" << endl;
        cout << "2 - Сортировка слов по алфавиту" << endl;
        cout << "3 - Вывести слова без цифр" << endl;
        cout << "4 - Вывести слова с повторяющимися буквами" << endl;
        cout << "5 - Вывести слова, где первая буква повторяется" << endl;
        cout << "6 - Разделить слова по типам" << endl;
        cout << "7 - Сделать первую букву слова заглавной" << endl;
        cout << "8 - Вывести количество символов в словах" << endl;
        cout << "9 - Удалить заданные символы" << endl;
        cout << "10 - Заменить цифры буквами" << endl;
        cout << "11 - Переместить цифры в конец слов" << endl;
        cout << "12 - Вывести слова вертикально" << endl;
        cout << "13 - Вывести слова в колонки" << endl;
        cout << "14 - Сравнить алгоритмы поиска" << endl;
        cout << "15 - Найти подстроку в тексте" << endl;
        cout << "0 - Выход" << endl;
        cout << "\nВыберите задание: ";
        cin >> choice;
        cin.ignore();
        if (choice==1) {
            cout << reverse_words(new_str) << endl;
        }
        else if (choice==2){
            sort_words(new_str);
        }
        else if (choice==3) {
            words_without_digits(new_str);
        }
        else if (choice==4) {
            same_letters(new_str);
        }
        else if (choice==5) {
            same_first_letter(new_str);
        }
        else if (choice==6){
            words_by_type(new_str);
        }
        else if (choice==7) {
            new_str=first_upper(new_str);
            cout << new_str << endl;
        }
        else if (choice==8) {
            count_symbols(new_str);
        }
        else if (choice==9){
            string letters;
            cout << "Введите набор букв и цифр для удаления: ";
            getline(cin, letters);
            remove_letters(new_str, letters);
            cout << new_str << endl;
        }
        else if (choice==10) {
            new_str=digits_to_letters(new_str);
            cout << new_str << endl;
        }
        else if (choice==11){
            new_str=move_digits(new_str);
            cout << new_str << endl;
        }
        else if (choice==12) {
            vertical_words(new_str);
        }
        else if (choice==13) {
            print_columns(new_str);
        }
        else if (choice==14){
            compare_searches();
        }
        else if (choice==15){
            string pattern;
            cout << "Введите образец для поиска: ";
            getline(cin, pattern);
            vector<int> result1=lineal_search(new_str, pattern);
            vector<int> result2=KMPSearch(new_str, pattern);
            vector<int> result3=boyerMooreSearch(new_str,pattern);
            cout << "\nЛинейный поиск: ";
            print_positions(result1);
            cout << "КМП: ";
            print_positions(result2);
            cout << "Бойер-Мур: ";
            print_positions(result3);
            if (compare_results(result1, result2) && compare_results(result1, result3)){
                cout << "Все три алгоритма нашли одинаковые позиции." << endl;
            }
            else{
                cout << "Результаты алгоритмов различаются!" << endl;
            }
        }
        else if (choice!=0) {
            cout << "Такого задания нет." << endl;
        }
    }
    cout << "Программа завершена." << endl;
    return 0;
}
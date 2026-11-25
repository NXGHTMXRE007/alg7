
#include <iostream>
#include <stack>
#include <queue>
#include <deque>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

bool checkHTML(string s) {
    stack<string> st;

    for (int i = 0; i < s.size(); i++) {
        if (s[i] != '<') continue;

        int j = s.find('>', i);
        if (j == string::npos) return false;

        string tag = s.substr(i + 1, j - i - 1);
        if (tag.empty()) {
            i = j;
            continue;
        }

        bool close = tag[0] == '/';
        bool self = tag.back() == '/';

        if (close) tag.erase(0, 1);
        if (self) tag.pop_back();


        if (tag == "br" || tag == "img" || tag == "hr" ||
            tag == "input" || tag == "meta" || tag == "link")
            self = true;

        if (close) {
            if (st.empty() || st.top() != tag) return false;
            st.pop();
        }
        else if (!self) {
            st.push(tag);
        }

        i = j;
    }

    return st.empty();
}

void removeEven(queue<int>& q) {
    int n = q.size();

    while (n--) {
        int x = q.front();
        q.pop();
        if (x % 2 != 0) q.push(x);
    }
}

bool palindrome(string s) {
    deque<char> d;

    for (unsigned char c : s) {
            d.push_back(tolower(c));
    }

    while (d.size() > 1) {
        if (d.front() != d.back())
            return false;

        d.pop_front();
        d.pop_back();
    }

    return true;
}


int main() {
    cout << "HTML: "
        << (checkHTML("<html><body></body></html>") ? "OK" : "Error")
        << endl;

    queue<int> q;
    for (int x : {1, 2, 3, 4, 5, 6}) q.push(x);

    removeEven(q);
    cout << "Queue: ";
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }

    cout << "\nPalindrome: "
        << (palindrome("ABCDDCBA") ? "Yes" : "No")
        << endl;

    return 0;
}

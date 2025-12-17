#include "xml_validator.h"
#include <stack>
#include <iostream>
using namespace std;

static string strip(const string &x)
{
    string r;
    for (char c : x)
        if (c != ' ' && c != '\n' && c != '\t')
            r += c;
    return r;
}

vector<string> tokenizeXML(const string &in)
{
    string x = strip(in), cur;
    bool tag = false;
    vector<string> t;
    for (char c : x)
    {
        if (c == '<')
        {
            tag = true;
            cur.clear();
        }
        else if (c == '>')
        {
            tag = false;
            t.push_back(cur);
        }
        else if (tag)
            cur.push_back(c);
    }
    return t;
}

bool validateXML(const string &xml, bool dbg)
{
    vector<string> t = tokenizeXML(xml);
    stack<string> st;

    cout << "\nXML Validation (PDA Simulation)\n";

    for (auto &x : t)
    {
        if (!x.empty() && x[0] == '/')
        {
            string tag = x.substr(1);
            if (dbg)
                cout << "Read end-tag </" << tag << ">\n";
            if (st.empty())
            {
                cout << "Error: unexpected </" << tag << ">\n";
                return false;
            }
            if (st.top() != tag)
            {
                cout << "Error: expected </" << st.top() << "> got </" << tag << ">\n";
                return false;
            }
            st.pop();
            if (dbg)
                cout << "Matched </" << tag << ">\n";
        }
        else
        {
            if (dbg)
                cout << "Read start-tag <" << x << ">\n";
            st.push(x);
        }
        if (dbg)
        {
            cout << "Stack: [ ";
            stack<string> tmp = st;
            vector<string> rev;
            while (!tmp.empty())
            {
                rev.push_back(tmp.top());
                tmp.pop();
            }
            for (auto it = rev.rbegin(); it != rev.rend(); ++it)
                cout << *it << " ";
            cout << "]\n\n";
        }
    }

    if (st.empty())
    {
        cout << "XML structure is ACCEPTING.\n";
        return true;
    }
    cout << "Error: unclosed tags: ";
    while (!st.empty())
    {
        cout << st.top() << " ";
        st.pop();
    }
    cout << "\nXML structure is REJECTING.\n";
    return false;
}

bool isMatchingPair(char open, char close) {
    return (open == 'A' && close == 'U') ||
           (open == 'U' && close == 'A') ||
           (open == 'C' && close == 'G') ||
           (open == 'G' && close == 'C') ||
           (open == 'G' && close == 'U') ||
           (open == 'U' && close == 'G');
}

string traceXMLValidation(const string& xml) {
    vector<string> t = tokenizeXML(xml);
    stack<string> st;
    string out = "XML VALIDATION\n\n";
    out += "--- XML Validation (PDA Simulation) ---\n\n";

    for (auto &x : t)
    {
        if (!x.empty() && x[0] == '/')
        {
            string tag = x.substr(1);
            out += "Read end-tag </" + tag + ">\n";
            if (st.empty())
            {
                out += "Error: unexpected </" + tag + ">\n";
                out += "\nXML IS INVALID\n";
                return out;
            }
            if (st.top() != tag)
            {
                out += "Error: expected </" + st.top() + "> got </" + tag + ">\n";
                out += "\nXML IS INVALID\n";
                return out;
            }
            st.pop();
            out += "Matched </" + tag + ">\n";
        }
        else
        {
            out += "Read start-tag <" + x + ">\n";
            st.push(x);
        }
        
        out += "Stack: [ ";
        stack<string> tmp = st;
        vector<string> rev;
        while (!tmp.empty())
        {
            rev.push_back(tmp.top());
            tmp.pop();
        }
        for (auto it = rev.rbegin(); it != rev.rend(); ++it)
            out += *it + " ";
        out += "]\n\n";
    }

    if (st.empty())
    {
        out += "XML structure is ACCEPTING.\n\n";
        out += "XML IS ACCEPTING\n";
    }
    else
    {
        out += "Error: unclosed tags: ";
        while (!st.empty())
        {
            out += st.top() + " ";
            st.pop();
        }
        out += "\n\nXML IS REJECTING\n";
    }
    return out;
}

string traceRNAValidation(const string& s) {
    stack<char> st;
    string out = "RNA TRACE\n";

    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];

        if (c == '.') {
            out += "Position " + to_string(i) + ": '.' ignored, no action\n";
            continue;
        }

        if (!st.empty() && isMatchingPair(st.top(), c)) {
            char top = st.top();
            st.pop();
            out += "Position " + to_string(i) + ": " + top + " --matches--> " + c + ", pop from stack\n";
        } else {
            st.push(c);
            out += "Position " + to_string(i) + ": " + c + " pushed onto stack\n";
        }
    }

    if (st.empty()) {
        out += "Stack empty: RNA sequence is ACCEPTING\n";
        out += "\nFINAL RESULT: ACCEPTED\n";
    } else {
        out += "Stack not empty: RNA sequence is REJECTING\n";
        out += "\nFINAL RESULT: REJECTED\n";
    }

    return out;
}
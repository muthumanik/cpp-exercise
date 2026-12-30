#include <iostream>
#include <stack>
#include <string>

using namespace std;

bool validParentheses( const string& s)
{
    stack<char> st;
    
    for( auto& c : s )
    {
        if( c == '(' || c == '{' || c == '[')
        {
            st.push(c);
        }
        else if( c == ')' || c == '}' || c == ']')
        {
            if( st.empty() )
            {
                return false;
            }
            
            char ch = st.top();
            
            if (  ( c == ')' && ch == '(')  || (c == '}' && ch== '{') || (c == ']' && ch=='['))
            {
                st.pop();
            }
            else
            {
                return false;
            }
        }
 
    }
    
    return st.empty();
}

int main()
{
    bool result = validParentheses("(){}[]");
    if(result)
    cout<<"Valid Parentheses"<<endl;
    else
    cout<<"Not Valid Parentheses"<<endl;
}

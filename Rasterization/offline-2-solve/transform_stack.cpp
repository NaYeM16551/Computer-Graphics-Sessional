// ===============================
// File: transform_stack.cpp
// ===============================
#include <stack>
#include <iostream>
#include "math.cpp"

class TransformationStack
{
    std::stack<Matrix4x4> st;

public:
    TransformationStack() { st.push(Matrix4x4::identity()); }
    void push() { st.push(st.top()); }
    void pop()
    {
        if (st.size() > 1)
            st.pop();
        else
            std::cout << "Error: stack is empty" << std::endl;
    }
    void apply(const Matrix4x4 &m)
    {
        auto top = st.top();
        st.pop();
        st.push(top * m);
    }
    const Matrix4x4 &top() const { return st.top(); }
};
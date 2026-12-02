#include <iostream>
#include <stack>
#include <queue>
#include <string>

constexpr char 	kLeftBracket = '(';
constexpr char kSeparator = ',';
constexpr char kRightBracket = ')';


template <class T>
struct TreeNode
{
    T data{};
    TreeNode<T>* parent = nullptr;
    TreeNode<T>* firstChild = nullptr;
    TreeNode<T>* nextSibling = nullptr;
    TreeNode(const T& Data,TreeNode<T>* Parent):data(Data),parent(Parent){}
};

template <class T>
class Tree
{   
    private:
        TreeNode<T>* root = nullptr;
        void handle_LeftBracket(TreeNode<T>* &parent_node,TreeNode<T>* &cur_node,char item);
        void handle_RightBracket(TreeNode<T>* &parent_node,TreeNode<T>* &cur_node,std::stack<int> &Operator_stack,std::string str);
        void handle_Separator(TreeNode<T>* parent_node,TreeNode<T>* &cur_node,char item);

    public:
    Tree(){}
    ~Tree()
    {
        destory(root);
    }
    void destory(TreeNode<T>* cur);
    void PreOrder();
    void PostOrder();
    void LevelOrder();
    void CreateTreeFromBrackets(const std::string& str);

};

template<class T>
void Tree<T>::destory(TreeNode<T>* cur)
{
    if(cur != nullptr)
    {
        destory(cur->firstChild);
        destory(cur->nextSibling);
        delete cur;
    }
}

template <class T>
void Tree<T>::PreOrder()
{
    struct StackFrame
    {
        TreeNode<T>* node;
        int state;//0,第一次压入;1,左子树;2,右子树;
        StackFrame(TreeNode<T>* Node,int State):node(Node),state(State){}       
    };

    std::stack<StackFrame> stack;
    stack.push(StackFrame(root,0));

    while(!stack.empty())
    {
        StackFrame& cur = stack.top();
        if(cur.node == nullptr)
        {
            stack.pop();
            continue;
        }

        if(cur.state == 0)
        {
            std::cout <<cur.node->data;
            cur.state = 1;
            stack.push(StackFrame(cur.node->firstChild,0));
        }
        else if(cur.state == 1)
        {
            cur.state = 2;
            stack.push(StackFrame(cur.node->nextSibling,0));
        }
        else if(cur.state == 2)
        {
            stack.pop();
        }
        
    }
}

template <class T>
void Tree<T>::PostOrder()
{

    struct StackFrame
    {
        TreeNode<T>* node;
        int state;//0,第一次压入;1,左子树;2,右子树;
        StackFrame(TreeNode<T>* Node,int State):node(Node),state(State){}       
    };

    std::stack<StackFrame> stack;
    stack.push(StackFrame(root,0));

    while(!stack.empty())
    {
        StackFrame &cur = stack.top();
        if(cur.node == nullptr)
        {
            stack.pop();
            continue;
        }

        if(cur.state == 0)
        {
            cur.state = 1;
            stack.push(StackFrame(cur.node->firstChild,0));
        }
        else if(cur.state == 1)
        {
            std::cout <<cur.node->data;
            cur.state = 2;
            stack.push(StackFrame(cur.node->nextSibling,0));
        }
        else if(cur.state == 2)
        {
            stack.pop();
        }
        
    }
}

template <class T>
void Tree<T>::LevelOrder()
{
    std::queue<TreeNode<T>*> q;
    q.push(root);
    while(!q.empty())
    {
        TreeNode<T>* cur = q.front();
        TreeNode<T>* cur_sibling = cur;
        while(cur_sibling != nullptr)
        {
            if(cur_sibling->firstChild!=nullptr)
            {
                q.push(cur_sibling->firstChild);
            }
            std::cout<<cur_sibling->data;
            cur_sibling = cur_sibling->nextSibling;
        }
        q.pop();
        //cur = cur->firstChild;

    }
}

template <class T>
void Tree<T>::CreateTreeFromBrackets(const std::string& str)
{

    std::stack<int> Operator_stack;//把'('; ',' ; ')'看成算子;

    root = new TreeNode<T>(str[1],nullptr);
    if (str[2] == kRightBracket){return;}
    Operator_stack.push(2);
    TreeNode<T>* cur_node = root;
    TreeNode<T>* parent_node = nullptr; 

    while(!Operator_stack.empty())
    {
        int cur_operator = Operator_stack.top();
        switch (str[cur_operator])
        {
        case kLeftBracket:
            handle_LeftBracket(parent_node,cur_node,str[cur_operator+1]);
            Operator_stack.push(cur_operator+2);
            break;

        case kSeparator:
            handle_Separator(parent_node,cur_node,str[cur_operator+1]);
            Operator_stack.push(cur_operator+2);
            break;

        case kRightBracket:
            int tmp_pos = Operator_stack.top();
            handle_RightBracket(parent_node,cur_node,Operator_stack,str);
            if(tmp_pos + 1 < str.size() - 1)
            {
                Operator_stack.push(tmp_pos+1);
            }
            break;
        }
    }

}

template <class T>
void Tree<T>::handle_LeftBracket(TreeNode<T>* &parent_node,TreeNode<T>* &cur_node,char item)
{
    parent_node = cur_node;
    cur_node->firstChild = new TreeNode<T> (item,parent_node);
    cur_node = cur_node->firstChild;

}

template <class T>
void Tree<T>::handle_RightBracket(TreeNode<T>* &parent_node,TreeNode<T>* &cur_node,std::stack<int> &Operator_stack,std::string str)
{
    cur_node = parent_node;
    parent_node = cur_node->parent;

    while(str[Operator_stack.top()] != kLeftBracket)
    {
        Operator_stack.pop();
    }
    Operator_stack.pop();
}

template <class T>
void Tree<T>::handle_Separator(TreeNode<T>* parent_node,TreeNode<T>* &cur_node,char item)
{
    cur_node->nextSibling = new TreeNode<T>(item,parent_node);
    cur_node = cur_node->nextSibling;
}



int main()
{
    std::string string_input;
    std::cin >> string_input;
    Tree<char> A;
    A.CreateTreeFromBrackets(string_input);
    // A.LevelOrder();std::cout<<std::endl;
    // A.PreOrder();
    A.PostOrder();
}